#!/usr/bin/env python3
"""slipnet.py PORT CTL [-c] [-l LOCAL] [-r REMOTE] [-m MTU] [-e N] [-d N] [-w FILE]: the other end of a SLIP line, the TCP/IP of Linux, without root.

MAME connects its null_modem to PORT (-bitb2 socket.127.0.0.1:PORT). The packets of the line go to a TUN interface sl0 in a user and network
namespace of this process, so nothing of the host's network is touched. CTL is a UNIX socket: a line sent to it is run by sh in that
namespace (ping, telnet, ftp, tcpdump), the output comes back; "=stat" gives the counters, "=set e N" changes an option.
-c CSLIP: compression of the TCP/IP heads written here from RFC 1144, not from the source of BSD, so that it checks the one of the kernel.
-e N: one of N characters of the line gets a wrong bit, -d N: one of N is lost, in both directions. -w FILE: every packet in hexadecimal."""
import argparse
import fcntl
import os
import select
import socket
import struct
import subprocess
import threading
import time

END, ESC, ESC_END, ESC_ESC = 0o300, 0o333, 0o334, 0o335
FIN, SYN, RST, PSH, ACK, URG = 1, 2, 4, 8, 16, 32
NEW_C, NEW_I, TCP_PUSH, NEW_S, NEW_A, NEW_W, NEW_U = 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x01
ECHOED = NEW_S | NEW_W | NEW_U			# SPECIAL_I of the RFC: a typed character and its echo, S and A by the last length
ONEWAY = NEW_S | NEW_A | NEW_W | NEW_U		# SPECIAL_D: data in one direction, S by the last length
SPECIAL = ONEWAY


def cksum(b):
    if len(b) & 1:
        b += b'\0'
    s = sum(struct.unpack('>%dH' % (len(b) // 2), b))
    while s >> 16:
        s = (s & 0xffff) + (s >> 16)
    return ~s & 0xffff


class Vj:
    """RFC 1144: states as (IP head, TCP head), each a bytearray"""
    def __init__(self, slots=16):
        self.slots = slots
        self.tx, self.order, self.last = {}, list(range(slots)), None
        self.rx, self.rlast, self.toss = {}, None, True
        self.n = dict(tx_comp=0, tx_unc=0, rx_comp=0, rx_unc=0, rx_err=0)

    def compress(self, p):
        """the packet as it goes over the line"""
        if p[0] >> 4 != 4 or p[9] != 6 or (p[6] << 8 | p[7]) & 0x3fff:
            return p
        hl = (p[0] & 15) * 4
        if len(p) < hl + 20:
            return p
        tl = (p[hl + 12] >> 4) * 4
        ip, th, data = bytearray(p[:hl]), bytearray(p[hl:hl + tl]), p[hl + tl:]
        if len(p) < hl + tl or th[13] & (SYN | FIN | RST) or not th[13] & ACK:
            return p
        key = bytes(ip[12:20]) + bytes(th[:4])
        slot = next((s for s in self.order if s in self.tx and self.tx[s][0] == key), None)
        if slot is None:
            slot = self.order[-1]
            return self.uncompressed(slot, key, ip, th, data)
        _, oi, ot, olen = self.tx[slot]
        self.order.remove(slot)
        self.order.insert(0, slot)
        same = (ip[0:2] == oi[0:2] and ip[6:9] == oi[6:9] and th[12] == ot[12] and ip[20:] == oi[20:] and th[20:] == ot[20:])
        if not same:
            return self.uncompressed(slot, key, ip, th, data)
        ch, out = 0, b''

        def enc(v, zero=False):
            return struct.pack('>BH', 0, v) if v >= 256 or v == 0 else bytes([v])
        be = lambda b, o, n: int.from_bytes(b[o:o + n], 'big')  # noqa: E731
        if th[13] & URG:
            ch |= NEW_U
            out += enc(be(th, 18, 2))
        elif be(th, 18, 2) != be(ot, 18, 2):
            return self.uncompressed(slot, key, ip, th, data)
        d = be(th, 14, 2) - be(ot, 14, 2) & 0xffff
        if d:
            ch |= NEW_W
            out += enc(d)
        da = be(th, 8, 4) - be(ot, 8, 4) & 0xffffffff
        if da:
            if da > 0xffff:
                return self.uncompressed(slot, key, ip, th, data)
            ch |= NEW_A
            out += enc(da)
        ds = be(th, 4, 4) - be(ot, 4, 4) & 0xffffffff
        if ds:
            if ds > 0xffff:
                return self.uncompressed(slot, key, ip, th, data)
            ch |= NEW_S
            out += enc(ds)
        if ch == 0:
            # nothing changed: a sent-again packet or a window probe, unless the last one was an ACK without data and this one has data
            if not (len(data) and olen == 0):
                return self.uncompressed(slot, key, ip, th, data)
        elif ch in (ECHOED, ONEWAY):
            return self.uncompressed(slot, key, ip, th, data)
        elif ch == NEW_S | NEW_A and ds == da == olen:
            ch, out = ECHOED, b''
        elif ch == NEW_S and ds == olen:
            ch, out = ONEWAY, b''
        di = be(ip, 4, 2) - be(oi, 4, 2) & 0xffff
        if di != 1:
            out += enc(di)
            ch |= NEW_I
        if th[13] & PSH:
            ch |= TCP_PUSH
        self.tx[slot] = (key, ip, th, len(data))
        if slot != self.last:
            ch |= NEW_C
            self.last = slot
            head = bytes([ch | 0x80, slot])
        else:
            head = bytes([ch | 0x80])
        self.n['tx_comp'] += 1
        return head + bytes(th[16:18]) + out + bytes(data)

    def uncompressed(self, slot, key, ip, th, data):
        self.order.remove(slot)
        self.order.insert(0, slot)
        self.tx[slot] = (key, bytearray(ip), bytearray(th), len(data))
        self.last = slot
        q = bytearray(ip)
        q[9] = slot
        q[0] = q[0] & 0x0f | 0x70
        self.n['tx_unc'] += 1
        return bytes(q) + bytes(th) + bytes(data)

    def expand(self, p):
        """the packet as it was; None: nothing can be made of it"""
        t = p[0]
        if t >> 4 == 4:
            return p
        if t >> 4 == 7 and not t & 0x80:
            hl = (t & 15) * 4
            q = bytearray(p)
            q[0] = q[0] & 0x0f | 0x40
            slot = q[9]
            q[9] = 6
            if slot >= self.slots or len(q) < hl + 20 or cksum(bytes(q[:hl])):
                self.toss = True
                self.n['rx_err'] += 1
                return None
            tl = (q[hl + 12] >> 4) * 4
            self.rx[slot] = [q[:hl], q[hl:hl + tl]]
            self.rlast, self.toss = slot, False
            self.n['rx_unc'] += 1
            return bytes(q)
        if not t & 0x80 or len(p) < 3:
            self.toss = True
            self.n['rx_err'] += 1
            return None
        i = 1
        if t & NEW_C:
            self.rlast, self.toss, i = p[1], False, 2
        if self.toss or self.rlast not in self.rx:
            self.n['rx_err'] += 1
            return None
        ip, th = self.rx[self.rlast]
        th[16:18] = p[i:i + 2]
        i += 2
        th[13] = th[13] & ~PSH | (PSH if t & TCP_PUSH else 0)
        olen = (ip[2] << 8 | ip[3]) - len(ip) - len(th)

        def dec():
            nonlocal i
            if p[i]:
                i += 1
                return p[i - 1]
            i += 3
            return p[i - 2] << 8 | p[i - 1]

        def add(b, o, n, v):
            b[o:o + n] = (int.from_bytes(b[o:o + n], 'big') + v & (1 << 8 * n) - 1).to_bytes(n, 'big')
        try:
            if t & SPECIAL == ECHOED:
                add(th, 8, 4, olen)
                add(th, 4, 4, olen)
            elif t & SPECIAL == ONEWAY:
                add(th, 4, 4, olen)
            else:
                if t & NEW_U:
                    th[13] |= URG
                    th[18:20] = dec().to_bytes(2, 'big')
                else:
                    th[13] &= ~URG
                if t & NEW_W:
                    add(th, 14, 2, dec())
                if t & NEW_A:
                    add(th, 8, 4, dec())
                if t & NEW_S:
                    add(th, 4, 4, dec())
            add(ip, 4, 2, dec() if t & NEW_I else 1)
        except IndexError:
            self.toss = True
            self.n['rx_err'] += 1
            return None
        data = p[i:]
        ip[2:4] = (len(ip) + len(th) + len(data)).to_bytes(2, 'big')
        ip[10:12] = b'\0\0'
        ip[10:12] = cksum(bytes(ip)).to_bytes(2, 'big')
        self.n['rx_comp'] += 1
        return bytes(ip) + bytes(th) + bytes(data)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('port', type=int)
    ap.add_argument('ctl')
    ap.add_argument('-c', dest='c', action='store_true')
    ap.add_argument('-l', dest='local', default='192.168.8.1')
    ap.add_argument('-r', dest='remote', default='192.168.8.2')
    ap.add_argument('-m', dest='mtu', type=int, default=296)
    ap.add_argument('-e', dest='e', type=int, default=0)
    ap.add_argument('-d', dest='d', type=int, default=0)
    ap.add_argument('-w', dest='w')
    a = ap.parse_args()
    srv = socket.socket()		# before the namespace: this one is the host's
    srv.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    srv.bind(('127.0.0.1', a.port))
    srv.listen(1)
    uid, gid = os.getuid(), os.getgid()
    os.unshare(os.CLONE_NEWUSER | os.CLONE_NEWNET)
    for f, v in (('setgroups', 'deny'), ('uid_map', '0 %d 1' % uid), ('gid_map', '0 %d 1' % gid)):
        with open('/proc/self/' + f, 'w') as o:
            o.write(v)
    tun = os.open('/dev/net/tun', os.O_RDWR)
    fcntl.ioctl(tun, 0x400454ca, struct.pack('16sH', b'sl0', 0x1001) + bytes(22))	# TUNSETIFF, IFF_TUN | IFF_NO_PI
    for c in ('ip link set lo up', 'sysctl -qw net.ipv6.conf.all.disable_ipv6=1', 'ip addr add %s peer %s dev sl0' % (a.local, a.remote),
              'ip link set sl0 up mtu %d' % a.mtu):
        subprocess.run(c.split(), check=True)
    st = dict(out=0, chars_out=0, chars_in=0, bad=0, **{'in': 0})

    def control():
        if os.path.exists(a.ctl):
            os.unlink(a.ctl)
        s = socket.socket(socket.AF_UNIX)
        s.bind(a.ctl)
        s.listen(9)

        def one(c):
            line = c.makefile().readline().rstrip('\n')
            if line == '=stat':
                c.sendall(('%s %s\n' % (st, vj.n)).encode())
            elif line.startswith('=set '):
                _, k, v = line.split()
                setattr(a, k, int(v))
            else:
                subprocess.run(['sh', '-c', line], stdin=subprocess.DEVNULL, stdout=c.fileno(), stderr=c.fileno())
            c.close()
        while True:
            threading.Thread(target=one, args=(s.accept()[0],), daemon=True).start()
    vj = Vj()
    log = open(a.w, 'w', buffering=1) if a.w else None
    count = [0, 0]

    def noise(b, k):
        if not a.e and not a.d:
            return b
        out = bytearray()
        for c in b:
            count[k] += 1
            if a.d and count[k] % a.d == 0:
                st['bad'] += 1
                continue
            if a.e and count[k] % a.e == 0:
                st['bad'] += 1
                c ^= 4
            out.append(c)
        return bytes(out)
    threading.Thread(target=control, daemon=True).start()
    conn = srv.accept()[0]
    print('slipnet: line connected', flush=True)
    pkt, esc = bytearray(), False
    while True:
        for f in select.select([conn, tun], [], [])[0]:
            if f is conn:
                d = conn.recv(4096)
                if not d:
                    return
                st['chars_in'] += len(d)
                for c in noise(d, 0):
                    if esc:
                        pkt.append({ESC_END: END, ESC_ESC: ESC}.get(c, c))
                        esc = False
                    elif c == ESC:
                        esc = True
                    elif c != END:
                        pkt.append(c)
                    elif pkt:
                        p, pkt = bytes(pkt), bytearray()
                        if log:
                            log.write('%.3f < %s\n' % (time.time(), p.hex()))
                        q = vj.expand(p) if a.c else p
                        st['in'] += 1
                        if q:
                            try:
                                os.write(tun, q)
                            except OSError:
                                st['bad'] += 1
            else:
                p = os.read(tun, 2048)
                if p[0] >> 4 != 4:
                    continue
                if a.c:
                    p = vj.compress(p)
                if log:
                    log.write('%.3f > %s\n' % (time.time(), p.hex()))
                b = bytes([END]) + p.replace(b'\xdb', b'\xdb\xdd').replace(b'\xc0', b'\xdb\xdc') + bytes([END])
                st['out'] += 1
                st['chars_out'] += len(b)
                conn.sendall(noise(b, 1))


if __name__ == '__main__':
    main()
