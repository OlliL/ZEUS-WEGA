"""The files of the spooler that hold more than what the program set, for the corpora of dqueuer, nq and xq: their structures are locals written whole
(issues #494, #304), so behind the end of each string and in the members not set stands what the stack held, another value with another libc or
compiler; and the backend a case makes with cc: its bytes are those of the libc.a of the tree."""
import re
import struct

# a request that was printed while the daemon read the directory (issue #641): only a file that is gone gives the three together, now and then under load
GONE = (r'[^\n]* 131 error linking out a bad file \(Warning\)\n[^\n]* 132 error unlinking a bad file \(Warning\)\n'
        r'[^\n]* 033 error while trying to open a req file \(Warning\)\n')


def active(d):
    """activeconfig (queue() and device() of qparse.c, the structures of queuer.h) by its set fields (not h_lock, c_sp, d_sp)"""
    s = lambda o, n: d[o:o + n].split(b'\0')[0]
    magic, pid, seq, count, cl, other = struct.unpack('>HH2xHHLL', d[:18])
    out = ['head %x %d %d %d %d %d, %d bytes' % (magic, pid, seq, count, cl, other, len(d))]
    while cl and len(out) < 100:
        nxt, dev = struct.unpack('>LL', d[cl + 10:cl + 18])
        out.append('class %d %r %d %d %r' % (cl, s(cl, 10), nxt, dev, s(cl + 18, 66)))
        while dev and len(out) < 100:
            nd, = struct.unpack('>L', d[dev + 10:dev + 14])
            out.append('device %d %r %d %r' % (dev, s(dev, 10), nd, [s(dev + o, 65) for o in (0xe, 0x4f, 0x90, 0xd1)]))
            dev = nd
        cl = nxt
    return '\n'.join(out).encode()


def normalize(name, data):
    """a status of 30 bytes is that of a device that has printed nothing: Dstatus and the empty Dform (device() of qparse.c sets nothing else; retrys only
    the daemon). acf and de: the copies the cases bad-files make"""
    if not isinstance(data, bytes):
        return re.sub(GONE, '', data) if isinstance(data, str) else data
    if name.endswith('spool/queuer/logfile'):
        return re.sub(GONE.encode(), b'', data)
    if name.endswith(('spool/queuer/activeconfig', 'spool/queuer/acf')) and len(data) >= 18:
        return active(data)
    if ('spool/queuer/statusdir/' in name and ':' in name or name.endswith('spool/queuer/de')) and len(data) == 30:
        return data[:2] + data[4:5] + b' of 30 bytes'
    if name.endswith('usr/lib/be') and data[:2] in (b'\xe7\x07', b'\xe7\x11', b'\xe7\x10'):
        return b'the backend, a program'
    return data


def dqueuer_for_all():
    """only root may start dqueuer (the boot does it): the original's in the layer, root's, set-user-id, for everybody, so that a case of another user
    has one. A host: line has the root of WEGA only: the system stands in the name of the layer. The directories are root's too"""
    return ('host: o() { stat -c "%d %i 0 0" "$@" >> "$Z8K_MACHINE/owners"; }; q=$Z8K_OVERLAY/usr/spool/queuer; case "$Z8K_OVERLAY" in *.zeus/*) r=$ZEUS_ROOT;; '
            '*) r=$WEGA_ROOT;; esac; mkdir -p "$Z8K_OVERLAY/etc" "$q" && cp "$r/etc/dqueuer" "$Z8K_OVERLAY/etc/dqueuer" && '
            'chmod 4755 "$Z8K_OVERLAY/etc/dqueuer" && o "$Z8K_OVERLAY/etc" "$Z8K_OVERLAY/etc/dqueuer" "$Z8K_OVERLAY/usr" "$Z8K_OVERLAY/usr/spool" "$q" "$q"/*')
