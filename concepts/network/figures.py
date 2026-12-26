#!/usr/bin/env python3
"""Draws the pictures of ../network.md: block diagrams (SysML), sequence and class diagrams (UML).

    python3 figures.py          writes the .svg files beside this script
"""
import os
import re
from html import escape

DIRECTORY = os.path.dirname(os.path.abspath(__file__))

INK, SOFT, DATA, ADDR, CTRL = '#1f2933', '#5f6b78', '#1f6fb2', '#c0392b', '#1f2933'
HOST, CORE, DISK, OUT = '#e3eefa', '#fdf1d8', '#e2f3e6', '#f1f3f5'


def bold_part(m):
    """**word** in a text is printed bold and dark."""
    return f'<tspan font-weight="bold" fill="{INK}">{m[1]}</tspan>'


class Svg:
    def __init__(self, w, h, title):
        self.w, self.h, self.title = w, h, title
        self.behind = None                              # where the text backgrounds go, if not in place
        self.o = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}" '
                  'font-family="Arial, Helvetica, Liberation Sans, sans-serif">', f'<rect width="{w}" height="{h}" fill="#ffffff"/>']
        self.text(20, 28, title, 16, bold=True)

    def text(self, x, y, s, size=12, color=INK, anchor='start', bold=False, back=False, italic=False):
        if back:                                        # white background, so that lines do not cross the text
            w = len(s) * size * 0.62
            x0 = {'start': x, 'middle': x - w / 2, 'end': x - w}[anchor]
            (self.o if self.behind is None else self.behind).append(f'<rect x="{x0 - 2:.1f}" y="{y - size + 1:.1f}" width="{w + 4:.1f}" height="{size + 1}" fill="#ffffff"/>')
        self.o.append(f'<text x="{x}" y="{y}" font-size="{size}" fill="{color}" text-anchor="{anchor}"'
                      f'{" font-weight=\"bold\"" if bold else ""}{" font-style=\"italic\"" if italic else ""}>{re.sub(r"[*]{2}(.+?)[*]{2}", bold_part, escape(s))}</text>')

    def rect(self, x, y, w, h, fill, stroke=INK, sw=1.3, r=0, dash=''):
        d = f' stroke-dasharray="{dash}"' if dash else ''
        self.o.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{r}" fill="{fill}" stroke="{stroke}" stroke-width="{sw}"{d}/>')

    def head(self, x, y, d, color, s):
        a = {'r': ((-2 * s, -s), (-2 * s, s)), 'l': ((2 * s, -s), (2 * s, s)),
             'd': ((-s, -2 * s), (s, -2 * s)), 'u': ((-s, 2 * s), (s, 2 * s))}[d]
        self.o.append(f'<path d="M{x} {y}L{x + a[0][0]} {y + a[0][1]}L{x + a[1][0]} {y + a[1][1]}Z" fill="{color}"/>')

    def line(self, pts, data=False, start=False, end=True, dash='', color=None, halo=False, serial=False):
        """Orthogonal connection; data = wide line, halo = passes over another line."""
        c, w, s = (DATA, 5, 7) if data else (CTRL, 1.5, 4)
        if serial:                                      # one bit at a time: thinner than a word
            c, w, s = DATA, 2.5, 5
        color = color or c

        def dirn(a, b):
            return ('r' if b[0] > a[0] else 'l') if a[1] == b[1] else ('d' if b[1] > a[1] else 'u')
        p = [list(q) for q in pts]
        step = {'r': (1, 0), 'l': (-1, 0), 'd': (0, 1), 'u': (0, -1)}
        d1, d2 = dirn(pts[1], pts[0]), dirn(pts[-2], pts[-1])
        if start:
            p[0] = [p[0][k] - step[d1][k] * 2 * s for k in (0, 1)]
        if end:
            p[-1] = [p[-1][k] - step[d2][k] * 2 * s for k in (0, 1)]
        d = f' stroke-dasharray="{dash}"' if dash else ''
        if halo:
            self.o.append(f'<path d="M{"L".join(f"{a} {b}" for a, b in p)}" fill="none" stroke="#ffffff" stroke-width="{w + 8}"/>')
        self.o.append(f'<path d="M{"L".join(f"{a} {b}" for a, b in p)}" fill="none" stroke="{color}" stroke-width="{w}"{d}/>')
        if start:
            self.head(*pts[0], d1, color, s)
        if end:
            self.head(*pts[-1], d2, color, s)

    def block(self, x, y, w, h, fill, name, lines, parts):
        self.rect(x, y, w, h, fill, r=4)
        ty = y + h / 2 - (len(lines) + 1) * 8.5 + 4
        self.text(x + w / 2, ty, name, 14 if len(name) * 8 < w + 10 else 12.5, anchor='middle', bold=True)
        for k, s in enumerate(lines):
            self.text(x + w / 2, ty + 18 + 16 * k, s, 11.5, anchor='middle')
        self.text(x + w / 2, ty + 20 + 16 * len(lines), parts, 10, SOFT, 'middle')

    def save(self, name):
        if self.behind is not None:
            k = self.o.index('<!-- behind -->')
            self.o[k:k + 1] = self.behind
        with open(os.path.join(DIRECTORY, name), 'w') as f:
            f.write('\n'.join(self.o + ['</svg>']) + '\n')


KERN, NET, NEW = HOST, CORE, DISK


def overview(bsd):
    g = Svg(1660, 900, '2.11BSD: the network and the kernel' if bsd else 'ZEUS and WEGA 4.0: the network in the kernel')

    def label(x, y, s, color=INK, anchor='middle'):
        g.text(x, y, s, 11, color, anchor, bold=color != INK, back=True)

    def data(pts, x, y, s, both=False, **k):
        g.line(pts, True, both, **k)
        if s:
            label(x, y, s, DATA)

    def step(x, y, n, send=False):
        c = DATA if send else INK
        g.o.append(f'<circle cx="{x}" cy="{y}" r="9" fill="{c}"/>')
        g.text(x, y + 4, n, 11, '#ffffff', 'middle', bold=True)

    g.rect(220, 50, 1220, 760, 'none', SOFT, 1.5, dash='7 4')
    g.text(232, 70, 'Kernel /unix, kernel mode' if bsd else 'Kernel, system mode: the segments it had before', 13, SOFT, bold=True)
    if bsd:
        g.rect(470, 100, 760, 450, 'none', SOFT, 2.2)
    else:                                           # netproc is outside: it belongs to the kernel as it was
        g.o.append(f'<path d="M470 100H1230V550H990V412H470Z" fill="none" stroke="{SOFT}" stroke-width="1.5" stroke-dasharray="2 4"/>')
    g.text(482, 120, 'Network /netnix: a program of its own, supervisor mode, own memory, own stack' if bsd
           else 'Network: new segments 10 to 13 of the same kernel', 13, SOFT, bold=True)
    # programs
    data([(170, 240), (260, 240)], 0, 0, '', True)
    data([(170, 420), (260, 420)], 0, 0, '', True)
    data([(170, 610), (260, 610)], 0, 0, '', True)
    # sockets
    g.line([(400, 205), (500, 205)])
    label(428, 197, 'connect')
    data([(400, 265), (500, 265)], 428, 253, 'data', True)
    data([(660, 265), (760, 265)], 710, 253, 'data', True)
    data([(400, 640), (500, 640)], 450, 628, 'characters', True)
    # out
    data([(920, 197), (1010, 197)], 965, 185, 'packets')
    data([(920, 312), (1010, 312)], 965, 300, 'packets')
    # in
    data([(1170, 222), (1200, 222), (1200, 480), (1170, 480)], 0, 0, '')
    data([(1090, 375), (1090, 440)], 0, 0, '')
    data([(1010, 465), (920, 465)], 950, 453, 'packets')
    data([(840, 440), (840, 350)], 0, 0, '')
    label(850, 384, 'received packets' if bsd else 'received packets, timers', DATA, 'start')
    # devices
    data([(1170, 185), (1260, 185)], 0, 0, '', True, halo=True)
    label(1218, 173, 'characters', DATA)
    data([(1400, 197), (1500, 197)], 0, 0, '', True)
    data([(1170, 312), (1500, 312)], 1335, 300, 'packets', True, halo=True)
    # control
    if bsd:
        g.line([(1500, 355), (1170, 355)], halo=True)
        label(1335, 349, 'interrupt')
        g.line([(760, 660), (710, 660), (710, 395), (790, 395), (790, 350)])
        label(702, 590, 'timers', anchor='end')
        g.line([(1010, 660), (970, 660), (970, 585), (840, 585), (840, 520)])
        label(850, 577, 'software interrupt', anchor='start')
    else:
        g.line([(1500, 355), (1250, 355), (1250, 585), (880, 585), (880, 520)])
        label(1335, 349, 'interrupt: wake up')
        g.line([(800, 620), (800, 520)])
        label(792, 590, 'wake up for timers', anchor='end')
        g.line([(1010, 500), (920, 500)])
        label(950, 515, 'wake up')
    # blocks
    g.block(20, 170, 150, 140, OUT, 'Network programs', ['telnet, ftp, ping', 'servers: inetd, ftpd'], '')
    g.block(20, 370, 150, 100, OUT, 'telnetd', ['one for each user', 'who comes from outside'], '')
    g.block(20, 560, 150, 100, OUT, 'Session', ['login, shell, vi', 'of this user'], '')
    g.block(260, 150, 140, 540, KERN, 'System calls', ['the door for all', 'programs: finds what', 'is behind a number:', 'file, socket', 'or terminal', '', 'select waits for', 'several of them'],
            'trap, sys_generic, ...' if bsd else 'netsys.c, select.c, sys2.c')
    g.block(500, 160, 160, 190, NET, 'Sockets', ['one end of a', 'connection each', '', 'send buffer', 'receive buffer'], 'uipc_socket.c ...')
    g.block(760, 160, 160, 190, NET, 'Protocols', ['TCP, UDP, IP, ICMP', '', 'make and check packets,', 'put them in order,', 'repeat lost ones'], 'netinet/*.c')
    g.block(1010, 150, 160, 95, NET, 'SLIP', ['packets on a serial line', 'output queue'], 'if_sl.c')
    g.block(1010, 280, 160, 95, NET, 'Ethernet', ['finds the address (ARP)', 'output queue'], 'if_ether.c, if_de.c ...' if bsd else 'if_ether.c, if_ne.c (later)')
    g.block(1010, 440, 160, 80, NET, 'Input queue', ['received packets wait'], 'ipintrq')
    if bsd:
        g.block(760, 440, 160, 80, NET, 'netintr', ['handles the input queue'], 'net_trap.s')
        g.block(1010, 620, 160, 80, KERN, 'End of interrupt', ['looks for network work'], 'mch_trap.s')
    else:
        g.block(760, 440, 160, 80, NEW, 'netproc', ['process of the kernel,', 'does the waiting work'], 'netproc.c')
    g.block(760, 620, 160, 80, KERN, 'Clock', ['calls functions later'], 'kern_clock.c' if bsd else 'trap.c, subr.c')
    g.block(500, 595, 160, 95, KERN if bsd else NEW, 'Pseudo terminal', ['joins telnetd and session,', 'looks like a terminal'], 'tty_pty.c')
    g.block(1260, 150, 140, 95, KERN, 'Terminal driver', ['each character', 'by interrupt'], 'dh.c, tty.c ...' if bsd else 'sio.c, tty.c')
    g.rect(260, 735, 1140, 45, '#ffffff')
    g.text(830, 754, 'Services of the kernel, used by all blocks: sleep and wakeup of processes, signals, copy from and to programs', 13, anchor='middle', bold=True)
    g.text(830, 771, 'the network reaches them through the gate SKcall' if bsd else 'the network calls them directly', 11, SOFT, 'middle')
    g.block(1500, 150, 140, 95, OUT, 'Serial line', ['to another machine'], '')
    g.block(1500, 280, 140, 95, OUT, 'Ethernet card', [] if bsd else ['later'], '')
    # ports
    for x, y in ((220, 240), (220, 420), (220, 610), (1440, 197), (1440, 312), (1440, 355)):
        g.rect(x - 6, y - 6, 12, 12, '#ffffff')
    if bsd:
        for x, y in ((470, 205), (470, 265), (1230, 185), (710, 550), (840, 550)):
            g.rect(x - 6, y - 6, 12, 12, INK)
        g.text(476, 290, 'KScall', 10, SOFT, 'middle', back=True)
        g.text(1232, 210, 'SKcall, KScall', 10, SOFT, 'middle', back=True)
    # steps
    for x, y, n in ((1450, 222, '1'), (1200, 400, '2'), (950, 431, '3'), (822, 380, '4'), (710, 285, '5'), (422, 285, '6')):
        step(x, y, n)
    for x, y, n in ((195, 218, 'A'), (486, 242, 'B'), (740, 240, 'C'), (940, 215, 'D'), (1450, 175, 'E')):
        step(x, y, n, True)
    # legend
    y = 845
    g.line([(20, y), (70, y)], True)
    g.text(80, y + 4, 'data', 11)
    g.line([(130, y), (180, y)])
    g.text(190, y + 4, 'call, signal', 11)
    step(285, y, 'A', True)
    g.text(300, y + 4, 'to E: a packet goes out', 11)
    step(455, y, '1')
    g.text(470, y + 4, 'to 6: a packet comes in', 11)
    g.rect(620, y - 6, 12, 12, '#ffffff')
    g.text(640, y + 4, 'edge of the kernel', 11)
    x = 760
    if bsd:
        g.rect(x, y - 6, 12, 12, INK)
        g.text(x + 20, y + 4, 'gate between the two programs', 11)
    x = 970
    for c, t in ((OUT, 'outside'), (KERN, 'kernel of BSD' if bsd else 'our kernel'), (NET, 'network of BSD')) + (() if bsd else ((NEW, 'new in our kernel'),)):
        g.rect(x, y - 8, 20, 15, c)
        g.text(x + 27, y + 4, t, 11)
        x += 45 + 7 * len(t)
    g.save('blocks_bsd.svg' if bsd else 'blocks_ours.svg')


def sequence(g, right):
    """Drawing functions for sequence diagrams."""
    def active(x, a, b, fill):
        g.rect(x - 5, a, 10, b - a, fill, sw=1)

    def msg(a, b, y, t, data=False, reply=False, dx=0):
        s = 5 if a < b else -5
        g.line([(a + s, y), (b - s, y)], data, dash='6 4' if reply else '')
        g.text((a + b) / 2 + dx, y - (9 if data else 6), t, 11, DATA if data else INK, 'middle', back=True)

    def note(x, y, *t):
        w = max(len(s) for s in t) * 6.3 + 14
        g.rect(x, y, w, 15 * len(t) + 8, '#fffbe6', SOFT, 1)
        for k, s in enumerate(t):
            g.text(x + 7, y + 16 + 15 * k, s, 10.5)

    def frame(x1, x2, y1, y2, t, tx=54, kind='loop'):
        g.rect(x1, y1, x2 - x1, y2 - y1, 'none', SOFT, 1.2)
        g.o.append(f'<path d="M{x1} {y1}h46v12l-8 8h-38Z" fill="#ffffff" stroke="{SOFT}"/>')
        g.text(x1 + 8, y1 + 14, kind, 11, bold=True)
        g.text(x1 + tx, y1 + 14, t, 11, SOFT, back=True)

    def phase(y1, y2, n, *t):
        g.o.append(f'<path d="M20 {y1}H{right}" stroke="#d9dee4"/>')
        g.text(20, y1 + 22, n, 13, bold=True)
        for k, s in enumerate(t):
            g.text(20, y1 + 38 + 14 * k, s, 10.5, SOFT)
    return active, msg, note, frame, phase


def lifelines(g, names, x0, step, bottom):
    """The heads and dashed lines; returns the x of each."""
    X = [x0 + step * k for k in range(len(names))]
    for x, (a, b, c) in zip(X, names):
        g.rect(x - 60, 48, 120, 42, c, r=4)
        g.text(x, 66, a, 12.5, anchor='middle', bold=True)
        g.text(x, 82, b, 10, SOFT, 'middle')
        g.o.append(f'<path d="M{x} 90V{bottom}" stroke="#9aa5b1" stroke-dasharray="5 4"/>')
    g.o.append('<!-- behind -->')
    g.behind = []
    return X


def sequence_legend(g, y, *fills):
    g.line([(20, y), (80, y)])
    g.text(88, y + 4, 'call or signal', 11)
    g.line([(190, y), (250, y)], dash='6 4')
    g.text(258, y + 4, 'return', 11)
    g.line([(320, y), (380, y)], True)
    g.text(390, y + 4, 'data', 11)
    g.rect(445, y - 8, 10, 16, OUT, sw=1)
    g.text(463, y + 4, 'bar: this block is at work', 11)
    x = 640
    for c, t in fills:
        g.rect(x, y - 8, 20, 15, c)
        g.text(x + 27, y + 4, t, 11)
        x += 45 + 7 * len(t)


def packet_in(bsd):
    names = [('Serial line', '', OUT), ('Terminal driver', 'dh.c, tty.c ...' if bsd else 'sio.c, tty.c', KERN), ('SLIP', 'if_sl.c', NET), ('Input queue', 'ipintrq', NET)]
    names += [('End of interrupt', 'mch_trap.s', KERN), ('netintr', 'net_trap.s', NET)] if bsd else [('netproc', 'process of the kernel', NEW)]
    names += [('Protocols', 'netinet/*.c', NET), ('Sockets', 'uipc_socket.c ...', NET), ('System calls', '', KERN), ('Program', 'telnet', OUT)]
    W, H = (1600, 850) if bsd else (1460, 850)
    g = Svg(W, H, ('2.11BSD' if bsd else 'ZEUS and WEGA 4.0') + ': a packet comes in by SLIP')
    X = lifelines(g, names, 215, 141, H - 50)
    LINE, TT, SL, Q = X[:4]
    END, NP = (X[4], X[5]) if bsd else (None, X[4])
    PR, SO, SC, PG = X[-4:]
    active, msg, note, frame, phase = sequence(g, W - 20)
    phase(105, 0, 'Program waits', 'process telnet')
    phase(245, 0, 'Interrupt', 'any program may be', 'running')
    phase(505, 0, 'Network', *(('software interrupt,', 'on the stack of', 'the network') if bsd else ('process netproc,', 'interrupts are on')))
    phase(705, 0, 'Program goes on', 'process telnet')
    for x, c, spans in ((PG, OUT, ((112, 142), (766, 790))), (SC, KERN, ((128, 176), (722, 780))), (SO, NET, ((162, 226), (650, 690), (715, 750))),
                        (TT, KERN, ((282, 330),)), (SL, NET, ((316, 442),)), (PR, NET, ((540, 700),))):
        for a, b in spans:
            active(x, a, b, c)
    if bsd:
        active(END, 442, 530, KERN)
        active(NP, 515, 700, NET)
    else:
        active(NP, 500, 700, NEW)
    msg(PG, SC, 135, 'read')
    msg(SC, SO, 169, 'KScall: soreceive' if bsd else 'soreceive')
    note(SO - 72, 180, 'receive buffer empty:', 'the process sleeps')
    frame(LINE - 45, SL + 60, 256, 345, 'each character')
    msg(LINE, TT, 292, 'interrupt: character', True)
    msg(TT, SL, 323, 'KScall: slinput' if bsd else 'slinput')
    g.text(SL + 12, 372, 'packet complete:', 11, SOFT, back=True)
    msg(SL, Q, 398, 'packet', True)
    if bsd:
        msg(SL, END, 435, 'schednetisr: sets a flag')
        note(END - 65, 450, 'when no other', 'interrupt is open')
        msg(END, NP, 522, 'KScall')
    else:
        msg(SL, NP, 435, 'schednetisr: wakeup')
        note(NP - 65, 444, 'runs at the next', 'chance, before', 'all programs')
    msg(NP, PR, 547, 'ipintr')
    frame(Q - 45, SC + 45, 560, 696, 'until the queue is empty', kind='loop')
    msg(Q, PR, 602, 'packet', True)
    g.text(PR - 8, 626, 'checksum, order', 11, INK, 'end', back=True)
    msg(PR, SO, 660, 'data', True)
    msg(SO, SC, 683, 'SKcall: wakeup' if bsd else 'wakeup')
    msg(SO, SC, 733, 'data', True)
    msg(SC, PG, 775, 'data', True)
    sequence_legend(g, H - 22, (OUT, 'outside'), (KERN, 'kernel of BSD' if bsd else 'our kernel'), (NET, 'network of BSD'), *(() if bsd else ((NEW, 'new in our kernel'),)))
    g.save('packet_in_bsd.svg' if bsd else 'packet_in_ours.svg')


def packet_out():
    names = [('Program', 'telnet', OUT), ('System calls', '', KERN), ('Sockets', 'uipc_socket.c ...', NET), ('Protocols', 'netinet/*.c', NET), ('netproc', '', NEW), ('SLIP', 'if_sl.c', NET),
             ('Terminal driver', 'sio.c, tty.c', KERN), ('Serial line', '', OUT)]
    H = 960
    g = Svg(1500, H, 'ZEUS and WEGA 4.0: a packet goes out by SLIP')
    PG, SC, SO, PR, NP, SL, TT, LINE = lifelines(g, names, 240, 165, H - 50)
    active, msg, note, frame, phase = sequence(g, 1480)
    phase(105, 0, 'Program writes', 'process telnet, all in', 'its system call')
    phase(500, 0, 'Line sends', 'by interrupt; the next', 'packet by netproc')
    phase(735, 0, 'Confirmation', 'process netproc')
    for x, c, spans in ((PG, OUT, ((112, 142), (470, 488))), (SC, KERN, ((128, 480),)), (SO, NET, ((162, 460), (840, 862))), (PR, NET, ((232, 440), (768, 850))),
                        (NP, NEW, ((632, 684), (804, 855))), (SL, NET, ((282, 425), (660, 704))), (TT, KERN, ((378, 410), (525, 712)))):
        for a, b in spans:
            active(x, a, b, c)
    msg(PG, SC, 135, 'write: data', True)
    msg(SC, SO, 169, 'sosend: data', True)
    note(SO - 72, 180, 'copy into the', 'send buffer')
    msg(SO, PR, 239, 'tcp_usrreq')
    g.text(PR + 10, 262, 'makes packet, checksum', 11, back=True)
    msg(PR, SL, 289, 'sloutput: packet', True)
    note(SL - 72, 300, 'packet into the', 'output queue if_snd')
    frame(SL - 150, TT + 65, 346, 418, 'the line is idle', kind='opt')
    msg(SL, TT, 398, 'characters', True)
    msg(SC, PG, 477, 'return', reply=True)
    frame(NP - 90, LINE + 65, 508, 728, 'until all is sent')
    msg(TT, LINE, 550, 'character', True)
    msg(LINE, TT, 580, 'interrupt: sent')
    frame(NP - 72, TT + 55, 596, 716, 'few characters left', kind='opt')
    msg(TT, NP, 638, 'wakeup')
    msg(NP, SL, 668, 'slstart')
    msg(SL, TT, 696, 'next packet', True)
    note(PR - 90, 750, 'packet with the confirmation', 'has come in (as in 3.3)')
    msg(NP, PR, 812, 'ipintr, tcp_input')
    msg(PR, SO, 847, 'sbdrop: confirmed data go')
    note(PR - 90, 868, 'no confirmation in time:', 'a timer sends the data again')
    sequence_legend(g, H - 22, (OUT, 'outside'), (KERN, 'our kernel'), (NET, 'network of BSD'), (NEW, 'new in our kernel'))
    g.save('packet_out.svg')


def classes():
    g = Svg(1300, 470, 'A socket as a file: class diagram')

    def cls(x, y, w, fill, name, fields, ops=()):
        h = 28 + 17 * len(fields) + 8 + (17 * len(ops) + 8 if ops else 0)
        g.rect(x, y, w, h, fill)
        g.text(x + w / 2, y + 19, name, 13, anchor='middle', bold=True)
        g.o.append(f'<path d="M{x} {y + 28}h{w}" stroke="{INK}"/>')
        for k, f in enumerate(fields):
            g.text(x + 8, y + 45 + 17 * k, f, 11.5)
        if ops:
            t = y + 28 + 17 * len(fields) + 8
            g.o.append(f'<path d="M{x} {t}h{w}" stroke="{INK}"/>')
            for k, f in enumerate(ops):
                g.text(x + 8, t + 17 + 17 * k, f, 11.5)
        return h

    def assoc(x1, y1, x2, y2, m, t='', mid=None):
        pts = [(x1, y1), (x2, y2)] if mid is None else [(x1, y1), (mid, y1), (mid, y2), (x2, y2)]
        g.line(pts)
        g.text(x2 - 14, y2 - 7, m, 11, INK, 'end')
        if t:
            g.text(x1 + 8, y1 - 7, t, 11, SOFT)

    for x0, bsd in ((20, True), (670, False)):
        g.rect(x0, 50, 610, 370, 'none', SOFT, 1.5, dash='7 4')
        g.text(x0 + 12, 70, '2.11BSD' if bsd else 'ZEUS and WEGA 4.0', 13, SOFT, bold=True)
        cls(x0 + 20, 100, 130, KERN, 'user', ['u_ofile[ ]'])
        cls(x0 + 230, 100, 160, KERN, 'file', ['f_flag', 'f_type', 'f_count', 'f_data / f_socket', 'f_offset'] if bsd else
            ['f_flag', 'f_count', 'f_inode', 'f_offset or f_socket', 'f_smcnt', '**f_type** (new)'])
        cls(x0 + 480, 100, 115, KERN, 'inode', ['i_mode', 'i_size', '...'])
        cls(x0 + 480, 235, 115, NET, 'socket', ['so_state', 'so_snd', 'so_rcv', '...'])
        assoc(x0 + 150, 130, x0 + 230, 130, '0..1')
        assoc(x0 + 390, 130, x0 + 480, 130, '0..1')
        assoc(x0 + 390, 180, x0 + 480, 280, '0..1', mid=x0 + 420)
        if bsd:
            cls(x0 + 230, 300, 160, KERN, 'fileops', [], ['fo_rw, fo_ioctl,', 'fo_select, fo_close'])
            g.line([(x0 + 310, 221), (x0 + 310, 300)])
            g.text(x0 + 300, 255, 'Fops[f_type]', 11, SOFT, 'end')
            g.text(x0 + 300, 292, '1', 11, INK, 'end')
        else:
            g.rect(x0 + 200, 300, 220, 72, '#fffbe6', SOFT, 1)
            for k, t in enumerate(('no table of functions: read, write,', 'close, ioctl ... test f_type', 'and call the socket directly')):
                g.text(x0 + 208, 320 + 18 * k, t, 11.5)
            g.o.append(f'<path d="M{x0 + 310} 238V300" stroke="{SOFT}" stroke-dasharray="4 3"/>')
    y = 445
    g.line([(20, y), (80, y)])
    g.text(90, y + 4, 'points to (0..1: one or none)', 11)
    for x, c, t in ((290, KERN, 'kernel'), (380, NET, 'network of BSD')):
        g.rect(x, y - 8, 20, 15, c)
        g.text(x + 27, y + 4, t, 11)
    g.save('file_socket.svg')



def black_box():
    g = Svg(1560, 600, 'The machine seen from outside')

    def data(pts, y, *t, x=None, dash=''):
        g.line(pts, True, True, dash=dash)
        for k, u in enumerate(t):
            g.text(x or (pts[0][0] + pts[1][0]) / 2, y - 12 - 15 * (len(t) - 1 - k), u, 11, DATA, 'middle', bold=True)

    data([(210, 145), (470, 145)], 145, 'keys and screen', 'telnet, ftp, ping')
    data([(210, 300), (470, 300)], 300, 'socket, connect,', 'read, write, select ...')
    data([(210, 455), (470, 455)], 455, 'ifconfig, route, slattach,', 'netstat, /etc/inetd.conf')
    data([(870, 200), (1060, 200)], 200, 'SLIP')
    data([(870, 430), (1060, 430)], 430, 'Ethernet', dash='10 6')
    data([(1250, 200), (1350, 200)], 200, 'IP')
    g.block(20, 95, 190, 100, OUT, 'Users at terminals', ['work on other machines,', 'fetch and send files'], '')
    g.block(20, 250, 190, 100, OUT, 'Programs of your own', ['talk to programs on', 'other machines'], '')
    g.block(20, 405, 190, 100, OUT, 'Administrator', ['sets up lines, addresses,', 'services'], '')
    g.rect(470, 60, 400, 480, KERN, sw=2, r=4)
    g.text(670, 95, 'S8000 or P8000', 16, anchor='middle', bold=True)
    g.text(670, 115, 'with ZEUS or WEGA 4.0', 12, anchor='middle')
    for y, h, t in ((160, 'As a client', ('goes to other machines: telnet, ftp, ping',)),
                    (230, 'As a server', ('lets others in: login by telnet, files by ftp,', 'small services: echo, daytime ...', 'up to 8 logins at the same time')),
                    (340, 'For programs', ('the socket calls of BSD,', 'for TCP, UDP and raw IP')),
                    (430, 'As a router', ('hands on packets between two lines',))):
        g.text(500, y, h, 13, bold=True)
        for k, u in enumerate(t):
            g.text(500, y + 18 + 16 * k, u, 11.5)
    g.block(1060, 140, 190, 120, OUT, 'Neighbour', ['the machine at the other', 'end of the serial line:', 'Linux, another S8000 ...'], '')
    g.block(1350, 120, 190, 160, OUT, 'Machines behind it', ['reached through the', 'neighbour; their users', 'come in by telnet', 'and ftp too'], '')
    g.block(1060, 370, 190, 120, OUT, 'Local network', ['later, with the', 'network card'], '')
    for x, y, t in ((470, 145, 'terminal'), (470, 300, 'system calls'), (470, 455, 'commands, files'), (870, 200, 'serial line'), (870, 430, 'card slot')):
        g.rect(x - 6, y - 6, 12, 12, '#ffffff')
        g.text(x + (-12 if x == 470 else 12), y + 22, t, 10, SOFT, 'end' if x == 470 else 'start')
    y = 575
    g.line([(20, y), (80, y)], True, True)
    g.text(90, y + 4, 'data', 11)
    g.line([(150, y), (210, y)], True, True, dash='10 6')
    g.text(220, y + 4, 'later', 11)
    g.rect(284, y - 6, 12, 12, '#ffffff')
    g.text(304, y + 4, 'where the two meet', 11)
    for x, c, t in ((450, OUT, 'outside'), (545, KERN, 'the machine, not opened here')):
        g.rect(x, y - 8, 20, 15, c)
        g.text(x + 27, y + 4, t, 11)
    g.save('black_box.svg')



def inside():
    g = Svg(1470, 850, 'The network opened one step')

    def data(pts, x=0, y=0, t='', both=False, end=True, **k):
        g.line(pts, True, both, end, **k)
        if t:
            g.text(x, y, t, 11, DATA, 'middle', bold=True, back=True)

    g.rect(210, 60, 1040, 610, 'none', SOFT, 1.5, dash='2 4')
    g.text(222, 80, 'Network: segments 10 to 13', 13, SOFT, bold=True)
    data([(160, 295), (240, 295)], both=True)
    data([(400, 162), (500, 162)], 450, 150, 'data', True)
    data([(400, 277), (500, 277)], 450, 265, 'data', True)
    data([(400, 392), (500, 392)], 450, 380, 'data', True)
    data([(660, 162), (760, 162)], 710, 150, 'packets', True)
    data([(660, 277), (760, 277)], 710, 265, 'packets', True)
    data([(660, 392), (760, 392)], 710, 380, 'packets', True)
    data([(660, 500), (760, 500)], 710, 488, 'messages', True)
    data([(580, 465), (580, 435)])
    data([(920, 150), (1030, 150)], 975, 138, 'packets')
    data([(920, 265), (1030, 265)], 975, 253, 'packets')
    data([(920, 380), (1030, 380)], 975, 368, 'packets')
    data([(1200, 295), (1225, 295)], end=False)
    data([(1200, 185), (1225, 185), (1225, 515), (1200, 515)])
    data([(1115, 420), (1115, 480)])
    data([(1115, 550), (1115, 700)], 1115, 600, 'received packets')
    data([(1030, 735), (975, 735), (975, 500), (920, 500)])
    g.text(985, 690, 'ipintr', 11, back=True)
    g.line([(840, 535), (840, 575)])
    g.text(850, 558, 'which way?', 11)
    data([(1200, 150), (1300, 150)], 1250, 138, 'characters', True)
    data([(1200, 265), (1300, 265)], 1262, 253, 'packets', True, halo=True)
    g.block(20, 200, 140, 190, KERN, 'System calls', ['look up the socket', 'behind the number'], '')
    g.block(240, 120, 160, 415, NET, 'Sockets', ['the same for all', 'protocols:', '', 'state of the', 'connection,', 'send buffer,', 'receive buffer,', 'who waits for it'], 'uipc_socket.c ...')
    g.block(500, 120, 160, 85, NET, 'TCP', ['safe connections'], 'tcp_*.c')
    g.block(500, 235, 160, 85, NET, 'UDP', ['single packets'], 'udp_usrreq.c')
    g.block(500, 350, 160, 85, NET, 'Raw IP', ['for ping'], 'raw_ip.c, raw_*.c')
    g.block(500, 465, 160, 70, NET, 'ICMP', ['messages of the network'], 'ip_icmp.c')
    g.block(760, 120, 160, 415, NET, 'IP', ['in: checks the packet,', 'puts pieces together,', 'gives it to the right', 'protocol or hands it on', '', 'out: finds the way,', 'cuts what is too large'], 'ip_input.c, ip_output.c')
    g.block(760, 575, 160, 75, NET, 'Routes, interfaces', ['which way is there'], 'route.c, if.c, in.c')
    g.block(1030, 120, 170, 85, NET, 'SLIP, CSLIP', ['output queue'], 'if_sl.c, slcompress.c')
    g.block(1030, 235, 170, 85, NET, 'Ethernet, ARP', ['output queue'], 'if_ether.c, if_ne.c (later)')
    g.block(1030, 350, 170, 70, NET, 'Loopback', ['back to the machine itself'], 'if_loop.c')
    g.block(1030, 480, 170, 70, NET, 'Input queue', ['received packets wait'], 'ipintrq')
    g.block(240, 575, 420, 75, NET, 'mbufs', ['the memory for all data of the network, used by all blocks here'], 'uipc_mbuf.c, segment 13')
    g.block(1030, 700, 170, 75, NEW, 'netproc', ['process of the kernel'], 'netproc.c')
    g.block(1300, 110, 150, 85, KERN, 'Terminal driver', ['serial line'], 'sio.c, tty.c')
    g.block(1300, 225, 150, 85, OUT, 'Ethernet card', ['later'], '')
    y = 820
    g.line([(20, y), (80, y)], True)
    g.text(90, y + 4, 'data', 11)
    g.line([(140, y), (200, y)])
    g.text(210, y + 4, 'asks', 11)
    for x, c, t in ((290, OUT, 'outside'), (385, KERN, 'our kernel'), (500, NET, 'network of BSD'), (650, NEW, 'new in our kernel')):
        g.rect(x, y - 8, 20, 15, c)
        g.text(x + 27, y + 4, t, 11)
    g.save('inside.svg')


def segments():
    # number, bytes, bytes of 3.21, colour, label, note (the kernel of ZEUS with all drivers: sout.py zeus.net)
    rows = [('0', 65534, 65534, KERN, 'code', ''), ('1', 36864, 16640, KERN, 'data, variables', 'also the variables of the network without a first value'),
            ('2', 48896, 38400, KERN, 'code', 'with netproc, pseudo terminals, select, system calls of the network'),
            ('3', 65024, 65024, KERN, 'variables, buffers of the disks', ''), ('4', 60928, 64512, KERN, 'variables', 'some went to segment 1'), None,
            ('10', 35584, 0, NET, 'code: TCP, UDP, IP, ARP', ''), ('11', 32512, 0, NET, 'code: sockets, mbufs, interfaces, SLIP', 'room for the driver of the Ethernet card'),
            ('12', 2304, 0, NET, 'data of the network', 'only what has a first value'), ('13', 35328, 0, NET, 'mbufs', 'room for more mbufs'), None,
            ('3E', 3584, 3072, KERN, 'struct user and kernel stack', 'of the process that runs; at the end of the segment, 512 bytes more than before')]
    g = Svg(1180, 600, 'Segments of the kernel with the network (ZEUS)')
    X, W, y = 110, 640, 60
    for k in range(5):
        g.o.append(f'<path d="M{X + W * k // 4} 52V508" stroke="#d9dee4"/>')
        g.text(X + W * k // 4, 526, f'{16 * k} KB', 10, SOFT, 'middle')
    for r in rows:
        if r is None:
            y += 20
            continue
        n, size, old, c, t, note = r
        w = max(4, round(W * size / 65536))
        g.text(X - 12, y + 19, n, 13, anchor='end', bold=True)
        g.rect(X, y, W, 28, '#ffffff', '#9aa5b1', 1)
        g.rect(X + W - w if n == '3E' else X, y, w, 28, c)
        if n == '3E':                               # the new part in front of the part of today
            g.rect(X + W - w, y, 5, 28, NEW)
            g.text(X + W - w - 8, y + 18, t, 11.5, anchor='end')
        elif c == KERN and size > old:              # what is new behind the part of 3.21
            v = round(W * old / 65536)
            g.rect(X + v, y, w - v, 28, NEW)
        if t and n != '3E':                         # beside the bar when it is too short
            g.text(X + (8 if w > 120 else w + 8), y + 18, t, 11.5)
        g.text(X + W + 14, y + 18, f'{size} bytes', 11, INK)
        if note:
            g.text(X + W + 110, y + 18 if len(note) < 48 else y + 11, note if len(note) < 48 else note[:note.rfind(' ', 0, 48)], 10.5, SOFT)
            if len(note) >= 48:
                g.text(X + W + 110, y + 24, note[note.rfind(' ', 0, 48) + 1:], 10.5, SOFT)
        y += 36
    g.text(X - 12, 45, 'segment', 10.5, SOFT, 'end')
    y = 565
    for x, c, t in ((20, KERN, 'kernel as before (size of ZEUS 3.21)'), (270, NET, 'network'), (375, NEW, 'grows by this'), (490, '#ffffff', 'free')):
        g.rect(x, y - 8, 20, 15, c)
        g.text(x + 27, y + 4, t, 11)
    g.save('segments.svg')


def stack():
    g = Svg(1240, 400, 'struct user and kernel stack of a process, segment 3E: today and with the network')
    X, W = 80, 1140                                 # 3584 bytes, up to FFFF
    rows = ((90, 'Today', 'F400', '3072 bytes', ((1500, KERN, 'struct user', '1500'), (612, '#ffffff', 'to spare', 'about 610'),
                                                  (560, OUT, 'interrupts', 'about 560'), (400, CORE, 'system call', 'about 400'))),
            (220, '4.0', 'F200', '3584 bytes', ((1500, KERN, 'struct user', '1500'), (200, NEW, 'signals', 'about 200'), (340, '#ffffff', 'to spare', 'about 340'),
                                                (560, OUT, 'interrupts', 'about 560'), (984, CORE, 'system call', 'about 980'))))
    for y, name, a, size, parts in rows:
        g.text(20, y + 28, name, 14, bold=True)
        g.text(20, y + 45, size, 10, SOFT)
        x = X + W * (1 - sum(q[0] for q in parts) / 3584)
        g.text(x, y - 8, a, 11, SOFT)
        g.text(X + W, y - 8, 'FFFF', 11, SOFT, 'end')
        for n, c, t, u in parts:
            w = W * n / 3584
            g.rect(round(x), y, round(w), 50, c)
            g.text(x + w / 2, y + 23, t, 12, anchor='middle', bold=True)
            g.text(x + w / 2, y + 40, u, 10.5, anchor='middle')
            x += w
    x = X + W * 512 / 3584                          # where the memory of today begins
    g.o.append(f'<path d="M{x:.0f} 140V270" stroke="{SOFT}" stroke-dasharray="4 3"/>')
    g.line([(X + W, 300), (X + W * 1700 / 3584, 300)])
    g.text(X + W * 0.74, 318, 'the stack grows in this direction', 11, SOFT, 'middle')
    g.text(X, 300, '512 bytes more', 11, SOFT)
    g.line([(X, 283), (round(x), 283)], start=True)
    g.text(20, 350, 'system call: the deepest one, today open, then sendto down to SLIP.   interrupts: clock, terminal and one more device on top of each other.', 11)
    g.text(20, 372, 'The use of the stack is estimated from the frames of the compiled code; it has not been measured yet.', 11, SOFT)
    g.save('stack.svg')



def flow(name, title, parts, items, step=165):
    """A sequence diagram from a list, the heights are counted here. parts: key, name, line below, colour. items:
    ('phase', title, line ...), ('call' | 'data' | 'back', from, to, text), ('note', part, line ...), ('on' | 'off', part),
    ('frame', first part, last part, kind, text) ... ('end',)"""
    y = 105
    todo, bars, open_, frames = [], [], {}, []
    for t in items:
        if t[0] == 'phase':
            y += 12
            todo.append((t, y))
            y += 14
        elif t[0] == 'on':
            open_[t[1]] = y + 6
        elif t[0] == 'off':
            bars.append((t[1], open_.pop(t[1]), y + 8))
        elif t[0] == 'note':
            todo.append((t, y + 8))
            y += 15 * (len(t) - 2) + 22
        elif t[0] == 'frame':
            y += 14
            frames.append((t, y))
            y += 18
        elif t[0] == 'end':
            y += 14
            f, y0 = frames.pop()
            todo.insert(0, (f + (y,), y0))
            y += 4
        else:
            y += 32
            todo.append((t, y))
    H = y + 75
    W = max(1150, 215 + step * (len(parts) - 1) + 90)   # the legend needs 1150
    g = Svg(W, H, title)
    X = dict(zip((q[0] for q in parts), lifelines(g, [q[1:] for q in parts], 215, step, H - 50)))
    fill = {q[0]: q[3] for q in parts}
    active, msg, note, frame, phase = sequence(g, W - 20)
    for q, a, b in bars:
        active(X[q], a, b, fill[q])
    for t, y in todo:
        if t[0] == 'phase':
            phase(y, 0, *t[1:])
        elif t[0] == 'note':
            note(X[t[1]] - 70, y, *t[2:])
        elif t[0] == 'frame':
            frame(X[t[1]] - 72, X[t[2]] + 72, y, t[5], t[4], kind=t[3])
        else:
            msg(X[t[1]], X[t[2]], y, t[3], t[0] == 'data', t[0] == 'back')
    used = [(c, u) for c, u in ((OUT, 'outside'), (KERN, 'our kernel'), (NET, 'network of BSD'), (NEW, 'new in our kernel')) if c in fill.values()]
    sequence_legend(g, H - 22, *used)
    g.save(name)


def flows():
    flow('start.svg', 'The start of the system', (
        ('M', 'Kernel start', 'main.c', KERN), ('N', 'Network start', 'netstart', NEW), ('P', 'Protocols', 'netinet/*.c', NET),
        ('I', 'Interfaces, routes', 'if.c, route.c', NET), ('S', 'SLIP', 'if_sl.c', NET), ('K', 'netproc', 'process 2', NEW),
        ('R', 'init, start files', 'process 1 and others', OUT), ('D', 'inetd', '', OUT)), (
        ('phase', 'Kernel', 'process 0'),
        ('on', 'M'), ('note', 'M', 'memory, disks, files', 'as today'), ('call', 'M', 'N', 'netstart'),
        ('on', 'N'), ('note', 'N', 'mbufs into the', 'list of free ones'), ('call', 'N', 'S', 'slattach: interface sl0'), ('call', 'N', 'I', 'loattach: interface lo0'),
        ('call', 'N', 'P', 'domaininit'), ('note', 'P', 'empty tables,', 'timers on'), ('off', 'N'),
        ('call', 'M', 'R', 'newproc'), ('call', 'M', 'K', 'newproc'), ('off', 'M'), ('on', 'K'), ('note', 'K', 'sleeps until there', 'is work'), ('off', 'K'),
        ('phase', 'Start files', 'as programs'),
        ('on', 'R'), ('call', 'R', 'I', 'ifconfig lo0: address'), ('call', 'R', 'S', 'program slattach: the line'), ('call', 'R', 'I', 'ifconfig sl0: addresses'),
        ('call', 'R', 'I', 'route: ways to others'), ('call', 'R', 'D', 'starts'), ('off', 'R'), ('on', 'D'), ('note', 'D', 'waits for', 'connections'), ('off', 'D')))
    flow('connect.svg', 'A program opens a connection', (
        ('P', 'Program', 'telnet', OUT), ('C', 'System calls', '', KERN), ('S', 'Sockets', 'uipc_socket.c ...', NET), ('T', 'TCP', 'tcp_*.c', NET),
        ('I', 'IP and SLIP', '', NET), ('K', 'netproc', '', NEW), ('O', 'Other machine', 'port 23', OUT)), (
        ('phase', 'Socket', 'process telnet'),
        ('on', 'P'), ('call', 'P', 'C', 'socket'), ('on', 'C'), ('call', 'C', 'S', 'socreate'), ('on', 'S'), ('call', 'S', 'T', 'attach'), ('off', 'S'), ('back', 'C', 'P', 'number of the file'), ('off', 'C'),
        ('phase', 'Request', 'process telnet'),
        ('call', 'P', 'C', 'connect'), ('off', 'P'), ('on', 'C'), ('call', 'C', 'S', 'soconnect'), ('off', 'C'), ('on', 'S'), ('call', 'S', 'T', 'tcp_usrreq: connect'), ('on', 'T'),
        ('data', 'T', 'I', 'packet SYN'), ('off', 'T'), ('data', 'I', 'O', 'SYN: I want to connect'), ('note', 'S', 'the process sleeps', 'until the answer'), ('off', 'S'),
        ('phase', 'Answer', 'process netproc'),
        ('data', 'O', 'I', 'SYN, ACK: yes, me too'), ('call', 'I', 'K', 'wakeup'), ('on', 'K'), ('call', 'K', 'T', 'ipintr, tcp_input'), ('on', 'T'), ('data', 'T', 'I', 'packet ACK'),
        ('data', 'I', 'O', 'ACK: agreed'), ('call', 'T', 'S', 'soisconnected'), ('off', 'T'), ('off', 'K'), ('on', 'S'), ('call', 'S', 'C', 'wakeup'), ('off', 'S'),
        ('phase', 'Connected', 'process telnet'),
        ('on', 'C'), ('back', 'C', 'P', 'connect returns 0'), ('off', 'C')))
    flow('select.svg', 'telnetd waits for two files at once', (
        ('P', 'Program', 'telnetd', OUT), ('C', 'System calls', 'select', KERN), ('S', 'Sockets', 'sys_socket.c', NET), ('Y', 'Pseudo terminal', 'tty_pty.c', NEW), ('K', 'netproc', '', NEW)), (
        ('phase', 'Look', 'process telnetd'),
        ('call', 'P', 'C', 'select: both files'), ('on', 'C'), ('call', 'C', 'S', 'soo_select'), ('on', 'S'), ('note', 'S', 'nothing there: notes', 'who is waiting'), ('off', 'S'),
        ('call', 'C', 'Y', 'ptcselect'), ('on', 'Y'), ('note', 'Y', 'nothing there: notes', 'who is waiting'), ('off', 'Y'), ('note', 'C', 'the process sleeps'), ('off', 'C'),
        ('phase', 'Data come', 'process netproc'),
        ('on', 'K'), ('data', 'K', 'S', 'data for the socket'), ('off', 'K'), ('on', 'S'), ('call', 'S', 'C', 'selwakeup: this process'), ('off', 'S'),
        ('phase', 'Look again', 'process telnetd'),
        ('on', 'C'), ('call', 'C', 'S', 'soo_select'), ('back', 'S', 'C', 'ready'), ('call', 'C', 'Y', 'ptcselect'), ('back', 'Y', 'C', 'nothing'), ('back', 'C', 'P', 'one file is ready'), ('off', 'C')), 190)
    flow('repeat.svg', 'A packet gets lost', (
        ('C', 'Clock', 'trap.c, subr.c', KERN), ('K', 'netproc', '', NEW), ('S', 'Sockets', 'send buffer', NET), ('T', 'TCP', 'tcp_timer.c ...', NET), ('I', 'IP and SLIP', '', NET), ('O', 'Other machine', '', OUT)), (
        ('phase', 'Sent', 'process of the', 'program'),
        ('on', 'T'), ('data', 'S', 'T', 'data stay in the buffer'), ('data', 'T', 'I', 'packet'), ('note', 'T', 'sets the timer', 'of the connection'), ('off', 'T'), ('note', 'I', 'lost on the way'),
        ('phase', 'Time passes', 'process netproc'),
        ('frame', 'C', 'T', 'loop', 'twice a second'), ('call', 'C', 'K', 'wakeup'), ('on', 'K'), ('call', 'K', 'T', 'pfslowtimo, tcp_slowtimo'), ('on', 'T'), ('note', 'T', 'counts the timer', 'down'), ('off', 'T'), ('off', 'K'), ('end',),
        ('phase', 'Once more', 'process netproc'),
        ('on', 'T'), ('data', 'S', 'T', 'the same data'), ('data', 'T', 'I', 'packet'), ('off', 'T'), ('data', 'I', 'O', 'packet'),
        ('data', 'O', 'I', 'ACK: confirmation'), ('call', 'I', 'K', 'wakeup'), ('on', 'K'), ('call', 'K', 'T', 'ipintr, tcp_input'), ('on', 'T'), ('call', 'T', 'S', 'sbdrop: data go'), ('note', 'T', 'timer off'), ('off', 'T'), ('off', 'K')), 180)
    flow('login.svg', 'A user from outside logs in', (
        ('O', 'Other machine', 'telnet', OUT), ('S', 'Sockets', 'and what is below', NET), ('D', 'inetd', '', OUT), ('T', 'telnetd', '', OUT), ('Y', 'Pseudo terminal', 'ptyp0, ttyp0', NEW), ('L', 'login, then shell', '', OUT)), (
        ('phase', 'Waiting', 'since the start'),
        ('on', 'D'), ('call', 'D', 'S', 'socket, bind, listen'), ('call', 'D', 'S', 'select: all services'), ('off', 'D'),
        ('phase', 'Somebody comes'),
        ('call', 'O', 'S', 'connection to port 23'), ('call', 'S', 'D', 'wakeup'), ('on', 'D'), ('call', 'D', 'S', 'accept: new socket'), ('call', 'D', 'T', 'fork, exec'), ('note', 'D', 'waits again for', 'all services'), ('off', 'D'),
        ('phase', 'Terminal', 'the socket is file', '0, 1, 2 of telnetd'),
        ('on', 'T'), ('call', 'T', 'Y', 'open master ptyp0'), ('call', 'T', 'Y', 'open slave, set modes'), ('data', 'T', 'S', 'which terminal?'), ('data', 'S', 'O', 'which terminal?'), ('data', 'O', 'S', 'vt100'), ('data', 'S', 'T', 'vt100'),
        ('call', 'T', 'L', 'fork'), ('on', 'L'), ('call', 'L', 'Y', 'setpgrp, open slave'), ('note', 'L', 'its terminal; entry', 'in utmp; exec login'), ('off', 'T'),
        ('phase', 'Session', 'every output goes', 'this way'),
        ('data', 'L', 'Y', 'login:'), ('data', 'Y', 'T', 'login:'), ('on', 'T'), ('data', 'T', 'S', 'login:'), ('data', 'S', 'O', 'login:'),
        ('phase', 'End', 'the shell ends'),
        ('call', 'L', 'T', 'signal SIGCLD'), ('off', 'L'), ('note', 'T', 'clears utmp, gives', 'the terminal back'), ('call', 'T', 'S', 'close'), ('off', 'T'), ('call', 'S', 'O', 'end of the connection')), 185)
    flow('key.svg', 'One key in a session by telnet', (
        ('O', 'Other machine', 'telnet', OUT), ('S', 'Sockets', 'and what is below', NET), ('T', 'telnetd', '', OUT), ('Y', 'Pseudo terminal', 'ptyp0, ttyp0', NEW), ('L', 'Shell', '', OUT)), (
        ('phase', 'The key', 'process telnetd'),
        ('data', 'O', 'S', 'packet with one key'), ('call', 'S', 'T', 'wakeup from select'), ('on', 'T'), ('data', 'S', 'T', 'read'), ('data', 'T', 'Y', 'write to the master'),
        ('on', 'Y'), ('note', 'Y', 'as from a keyboard:', 'the echo goes into', 'the output'), ('off', 'Y'), ('data', 'Y', 'T', 'read: the echo'), ('data', 'T', 'S', 'write'), ('off', 'T'), ('data', 'S', 'O', 'packet with the echo'),
        ('phase', 'Return key', 'process of the shell'),
        ('call', 'Y', 'L', 'the line is complete'), ('on', 'L'), ('data', 'Y', 'L', 'read: the line'), ('data', 'L', 'Y', 'output'), ('off', 'L'), ('note', 'Y', 'then to telnetd, as', 'the echo before')), 195)



def uml(g, x, y, w, fill, name, fields, obj=False):
    """A class (name, fields) or an object (name underlined, values); returns the height."""
    h = 36 + 17 * len(fields)
    g.rect(x, y, w, h, fill)
    g.text(x + w / 2, y + 19, name, 12.5, anchor='middle', bold=True)
    if obj:
        n = len(name) * 3.4
        g.o.append(f'<path d="M{x + w / 2 - n:.0f} {y + 22}h{2 * n:.0f}" stroke="{INK}"/>')
    g.o.append(f'<path d="M{x} {y + 28}h{w}" stroke="{INK}"/>')
    for k, f in enumerate(fields):
        g.text(x + 8, y + 45 + 17 * k, f, 11.5)
    return h


def connection():
    g = Svg(1200, 690, 'What belongs to a connection by TCP: class diagram')
    A, B, C, D = 30, 320, 640, 940
    uml(g, A, 70, 170, KERN, 'file', ['f_type: a socket', 'f_socket'])
    uml(g, B, 70, 200, NET, 'socket', ['so_state: connected ...', 'so_options', 'so_error', 'so_proto', 'so_pcb', 'so_q0, so_q: waiting', 'so_snd, so_rcv'])
    uml(g, C, 70, 190, NET, 'protosw', ['pr_type: stream ...', 'pr_usrreq: from the socket', 'pr_input: from IP', 'pr_slowtimo: timers'])
    uml(g, D, 70, 210, NET, 'domain', ['dom_family: Internet', 'dom_protosw'])
    uml(g, A, 300, 200, NET, 'sockbuf', ['sb_cc: bytes in it', 'sb_hiwat: most bytes', 'sb_mbcnt: memory used', 'sb_mbmax: most memory', 'sb_sel: who is in select', 'sb_mb'])
    uml(g, A, 530, 200, NET, 'mbuf', ['m_len: bytes in it', 'm_dat: the data'])
    uml(g, B, 340, 200, NET, 'inpcb', ['inp_laddr, inp_lport: here', 'inp_faddr, inp_fport: there', 'inp_socket', 'inp_ppcb', 'inp_route'])
    uml(g, C, 260, 190, NET, 'tcpcb', ['t_state', 't_timer[4]', 't_maxseg: largest piece', 'snd_una, snd_nxt: sent', 'rcv_nxt: received', 'snd_wnd, snd_cwnd', 't_srtt: time of an answer', 't_template: the head'])
    uml(g, C, 500, 190, NET, 'rtentry', ['rt_dst: where to', 'rt_gateway: over whom', 'rt_flags', 'rt_ifp'])
    uml(g, D, 500, 210, NET, 'ifnet', ['if_name, if_unit: sl0', 'if_mtu: largest packet', 'if_snd: output queue', 'if_output: sends', 'if_addrlist'])
    uml(g, D, 330, 210, NET, 'ifaddr', ['ifa_addr: address here', 'ifa_dstaddr: the other end'])

    def to(pts, m, mx, my, anchor='end', both=False):
        g.line(pts, start=both)
        g.text(mx, my, m, 11, anchor=anchor)

    def part(x, y):                                 # composition: the filled diamond at the owner
        g.o.append(f'<path d="M{x} {y}l7 8l-7 8l-7 -8Z" fill="{INK}"/>')
    to([(A + 170, 115), (B, 115)], '1', B - 8, 108)
    to([(B + 200, 150), (C, 150)], '1', C - 8, 143)
    to([(C + 190, 110), (D, 110)], '1', D - 8, 103)
    to([(B + 100, 225), (B + 100, 340)], '1', B + 110, 330, 'start', True)
    to([(B + 200, 440), (C - 60, 440), (C - 60, 350), (C, 350)], '1', C - 8, 343, both=True)
    to([(B + 100, 461), (B + 100, 560), (C, 560)], '0..1', C - 8, 553)
    to([(C + 190, 560), (D, 560)], '1', D - 8, 553)
    to([(D + 105, 500), (D + 105, 400)], '1..*', D + 115, 416, 'start')
    to([(A + 100, 438), (A + 100, 530)], '*', A + 110, 520, 'start')
    g.line([(B + 40, 241), (B + 40, 270), (A + 100, 270), (A + 100, 300)])
    part(B + 40, 225)
    g.text(A + 110, 290, '2: so_snd, so_rcv', 11)
    y = 665
    g.line([(30, y), (80, y)])
    g.text(90, y + 4, 'points to (1: one, 0..1: one or none, 1..*: one or more, *: any number)', 11)
    part(515, y - 8)
    g.text(530, y + 4, 'is part of it', 11)
    for x, c, t in ((640, KERN, 'our kernel'), (750, NET, 'network of BSD')):
        g.rect(x, y - 8, 20, 15, c)
        g.text(x + 27, y + 4, t, 11)
    g.save('connection.svg')


def mbuf():
    g = Svg(1180, 330, 'One mbuf, 128 bytes: 2.11BSD and ours')
    X, W = 190, 960
    rows = (('2.11BSD', 'pointers of 2 bytes', ((2, 'm_next', KERN), (2, 'm_off', OUT), (2, 'm_len', OUT), (2, 'm_type', OUT), (118, 'm_dat: 118 bytes for data', NET), (2, 'm_act', KERN))),
            ('ZEUS and WEGA 4.0', 'pointers of 4 bytes', ((4, 'm_next', KERN), (2, 'm_off', OUT), (2, 'm_len', OUT), (2, 'm_type', OUT), (114, 'm_dat: 114 bytes for data', NET), (4, 'm_act', KERN))))
    for r, (name, sub, parts) in enumerate(rows):
        y = 90 + 105 * r
        g.text(20, y + 20, name, 13, bold=True)
        g.text(20, y + 37, sub, 11, SOFT)
        x = X
        at = 0
        small = {2: 62, 4: 100}                         # drawn wider than they are, so that the names fit
        for n, t, c in parts:
            w = small.get(n) or W - sum(small.get(q[0], 0) for q in parts)
            g.rect(x, y, w, 44, c)
            g.text(x + w / 2, y + 27, t, 13 if n > 100 else 12, anchor='middle', bold=True)
            g.text(x + 1, y + 57, str(at), 10, SOFT)
            x += w
            at += n
    g.text(20, 56, 'Below the fields: at which byte each begins. The small fields are drawn wider than they are.', 11, SOFT)
    y = 292
    for x, c, t in ((20, KERN, 'pointer: m_next the next mbuf of the same packet, m_act the next packet'), (470, OUT, 'numbers: where the data begin, how many, what they are'), (850, NET, 'data')):
        g.rect(x, y - 8, 20, 15, c)
        g.text(x + 27, y + 4, t, 11)
    g.save('mbuf.svg')


def chain():
    g = Svg(1180, 420, 'Two packets in the receive buffer of a UDP socket: object diagram')
    uml(g, 30, 80, 180, NET, 'so_rcv : sockbuf', ['sb_cc = 1006', 'sb_mb'], True)
    uml(g, 320, 80, 180, NET, ': mbuf', ['m_len = 16', 'address of the sender'], True)
    uml(g, 610, 80, 180, NET, ': mbuf', ['m_len = 114', 'data'], True)
    uml(g, 900, 80, 180, NET, ': mbuf', ['m_len = 60', 'data, the rest'], True)
    uml(g, 320, 250, 180, NET, ': mbuf', ['m_len = 16', 'address of the sender'], True)
    uml(g, 610, 250, 180, NET, ': mbuf', ['m_len = 800', 'm_off: to the cluster'], True)
    uml(g, 900, 250, 180, KERN, ': cluster, 1024 bytes', ['800 bytes of data'], True)
    for x, y, t in ((210, 115, 'sb_mb'), (500, 115, 'm_next'), (790, 115, 'm_next'), (500, 285, 'm_next'), (790, 285, 'm_off')):
        g.line([(x, y), (x + 110, y)])
        g.text(x + 52, y - 7, t, 11, SOFT, 'middle')
    g.line([(410, 150), (410, 250)])
    g.text(420, 205, 'm_act: the next packet', 11, SOFT)
    g.text(30, 200, 'first packet: 174 bytes', 11.5)
    g.text(30, 300, 'second packet: 800 bytes', 11.5)
    g.line([(30, 385), (80, 385)])
    g.text(90, 389, 'points to', 11)
    for x, c, t in ((170, NET, 'mbuf, 128 bytes'), (310, KERN, 'cluster, 1024 bytes, for larger pieces')):
        g.rect(x, 377, 20, 15, c)
        g.text(x + 27, 389, t, 11)
    g.save('chain.svg')


def states():
    g = Svg(1180, 800, 'The states of a connection by TCP: state diagram')
    L, M, R, w, h = 210, 590, 970, 170, 40
    for x, y, a, b, t in ((20, 50, 1140, 312, 'opening'), (20, 395, 360, 335, 'we close first'), (400, 395, 380, 335, 'both close at once; the last wait'), (800, 395, 360, 335, 'the other side closes first')):
        g.rect(x, y, a, b, 'none', SOFT, 1.2, r=6, dash='7 4')
        g.text(x + 10, y + 18, t, 12, SOFT, bold=True)

    def st(x, y, n, s=''):
        g.rect(x - w / 2, y - h / 2, w, h, NET, r=14)
        g.text(x, y + (4 if not s else -1), n, 12.5, anchor='middle', bold=True)
        if s:
            g.text(x, y + 13, s, 10, SOFT, 'middle')

    def tr(pts, x, y, lines, anchor='start'):
        g.line(pts)
        for k, t in enumerate(lines):
            g.text(x, y + 14 * k, t, 11, anchor=anchor)
    g.o.append(f'<circle cx="{M}" cy="75" r="8" fill="{INK}"/>')
    g.line([(M, 83), (M, 105)])
    st(M, 125, 'CLOSED')
    st(L, 215, 'LISTEN', 'waits for others')
    st(R, 215, 'SYN_SENT', 'has asked')
    st(L, 335, 'SYN_RECEIVED', 'was asked')
    st(M, 335, 'ESTABLISHED', 'data in both directions')
    st(L, 455, 'FIN_WAIT_1', 'said that it is finished')
    st(L, 575, 'FIN_WAIT_2', 'waits for the other side')
    st(M, 535, 'CLOSING')
    st(M, 685, 'TIME_WAIT', 'waits for late packets')
    st(R, 455, 'CLOSE_WAIT', 'the program must close')
    st(R, 575, 'LAST_ACK')
    g.o.append(f'<circle cx="{R}" cy="685" r="11" fill="none" stroke="{INK}" stroke-width="1.5"/><circle cx="{R}" cy="685" r="6" fill="{INK}"/>')
    g.text(R + 20, 689, 'connection gone', 11)
    tr([(M - 85, 125), (L, 125), (L, 195)], 330, 118, ['program: listen'])
    tr([(M + 85, 125), (R, 125), (R, 195)], 715, 118, ['program: connect / SYN'])
    tr([(L, 235), (L, 315)], L + 10, 272, ['SYN / SYN, ACK', '(a new socket)'])
    tr([(R, 235), (R, 335), (M + 85, 335)], 790, 328, ['SYN, ACK / ACK'])
    tr([(L + 85, 335), (M - 85, 335)], 385, 328, ['ACK'])
    tr([(M - 40, 355), (M - 40, 384), (L, 384), (L, 435)], 225, 378, ['program: close / FIN'])
    tr([(M + 40, 355), (M + 40, 384), (R, 384), (R, 435)], 715, 378, ['FIN / ACK'])
    tr([(L, 475), (L, 555)], L + 10, 515, ['ACK of our FIN'])
    tr([(L + 85, 455), (M, 455), (M, 515)], 420, 448, ['FIN / ACK'])
    tr([(M, 555), (M, 665)], M + 10, 612, ['ACK of our FIN'])
    tr([(L, 595), (L, 685), (M - 85, 685)], 220, 678, ['FIN / ACK'])
    tr([(M + 85, 685), (R - 11, 685)], 810, 678, ['after 60 seconds'])
    tr([(R, 475), (R, 555)], R + 10, 515, ['program: close / FIN'])
    tr([(R, 595), (R, 674)], R + 10, 635, ['ACK of our FIN'])
    g.text(20, 760, 'Text at an arrow: what happens / what TCP sends then. SYN, ACK and FIN are marks in the head of a packet: "I want to connect", "I have received", "I am finished".', 11.5)
    g.text(20, 780, 'Not drawn: a refusal (RST) or the end of all tries leads from every state to the end; two machines that call each other at the same moment.', 11.5, SOFT)
    g.save('tcp_states.svg')



def slip_frame():
    g = Svg(1180, 400, 'The same packet as such, with SLIP and with CSLIP: bytes on the line')
    X = 190
    H1, H2 = ('head of IP', '20 bytes', 210, KERN), ('head of TCP', '20 bytes', 210, KERN)
    end = ('C0', 'end', 56, NEW)
    data = (('41', '', 56, NET), ('DB DC', 'instead of C0', 100, OUT), ('42', '', 56, NET))
    rows = (('The packet', '43 bytes', (H1, H2, ('41', '', 56, NET), ('C0', '', 56, NET), ('42', '', 56, NET))),
            ('SLIP', '46 bytes', (end, H1, H2) + data + (end,)),
            ('CSLIP', '9 to 11 bytes', (end, ('head', '3 to 5 bytes', 110, KERN)) + data + (end,)))
    for k, (name, sub, parts) in enumerate(rows):
        y = 65 + 95 * k
        g.text(20, y + 22, name, 14, bold=True)
        g.text(20, y + 40, sub, 11, SOFT)
        x = X
        for t, u, w, c in parts:
            g.rect(x, y, w, 50, c)
            g.text(x + w / 2, y + (30 if not u else 22), t, 13, anchor='middle', bold=True)
            if u:
                g.text(x + w / 2, y + 39, u, 10.5, SOFT, 'middle')
            x += w
    y = 370
    for x, c, t in ((20, KERN, 'heads'), (110, NET, 'data (here three bytes: 41, C0, 42)'), (365, NEW, 'end of a packet: C0'), (530, OUT, 'a byte of the data that looks like the end is sent as two others (DB itself as DB DD)')):
        g.rect(x, y - 8, 20, 15, c)
        g.text(x + 27, y + 4, t, 11)
    g.save('slip_frame.svg')


def netproc():
    g = Svg(1000, 800, 'What netproc does: activity diagram')
    M, A = 300, 700

    def act(x, y, w, t, sub='', c=NEW):
        g.rect(x - w / 2, y - 22, w, 44, c, r=16)
        g.text(x, y + (4 if not sub else -2), t, 12.5, anchor='middle', bold=True)
        if sub:
            g.text(x, y + 14, sub, 10.5, SOFT, 'middle')

    def ask(y, t, action, sub, c):
        g.o.append(f'<path d="M{M} {y - 20}l24 20l-24 20l-24 -20Z" fill="#ffffff" stroke="{INK}" stroke-width="1.3"/>')
        g.text(M - 34, y + 4, t, 12, anchor='end')
        g.line([(M + 24, y), (A - 150, y)])
        g.text(M + 34, y - 6, 'yes', 11, SOFT)
        act(A, y, 300, action, sub, c)
        g.line([(A, y + 22), (A, y + 42), (M, y + 42)])      # back to the main way
        g.line([(M, y + 20), (M, y + 70)])
        g.text(M + 8, y + 33, 'no', 11, SOFT)
    g.o.append(f'<circle cx="{M}" cy="62" r="8" fill="{INK}"/>')
    g.line([(M, 70), (M, 93)])
    act(M, 115, 300, 'sleep until something is noted')
    g.line([(M, 137), (M, 168)])
    act(M, 190, 300, 'take the notes and clear them', 'interrupts off for a moment')
    g.line([(M, 212), (M, 250)])
    ask(270, 'time for a timer?', 'pfslowtimo, pffasttimo ...', 'TCP, IP, interfaces, ARP', NET)
    ask(360, 'a line nearly idle?', 'slrun, slstart', 'the next packet to the terminal driver', NET)
    ask(450, 'packets for raw IP?', 'rawintr', 'for ping', NET)
    ask(540, 'packets for IP?', 'ipintr', 'the input queue, at most 16 packets', NET)
    ask(630, '16 packets at once?', 'sleep for a tick of the clock', 'so that a program can run', NEW)
    g.o.append(f'<path d="M{M} 690V712H60V190" fill="none" stroke="{INK}" stroke-width="1.5"/>')
    g.line([(60, 115), (M - 150, 115)])
    g.o.append(f'<path d="M60 190V115" fill="none" stroke="{INK}" stroke-width="1.5"/>')
    g.text(70, 730, 'back to the start: when something was noted meanwhile, the sleep ends at once', 11, SOFT)
    for x, c, t in ((20, NEW, 'our own code'), (150, NET, 'function of BSD')):
        g.rect(x, 762, 20, 15, c)
        g.text(x + 27, 774, t, 11)
    g.save('netproc.svg')


def pty():
    g = Svg(1420, 480, 'One pseudo terminal: block diagram')
    g.rect(210, 55, 1000, 350, 'none', SOFT, 1.5, dash='7 4')
    g.text(222, 75, 'Pseudo terminal, one of 8, in the kernel', 13, SOFT, bold=True)

    def data(pts, x=0, y=0, t=''):
        g.line(pts, True)
        if t:
            g.text(x, y, t, 11, DATA, 'middle', bold=True, back=True)
    data([(170, 165), (250, 165)], 210, 150, 'write')
    data([(250, 315), (170, 315)], 210, 300, 'read')
    data([(400, 165), (480, 165)])
    data([(680, 165), (760, 165)])
    data([(930, 165), (1010, 165)])
    data([(1160, 165), (1250, 165)], 1208, 150, 'read')
    data([(1250, 315), (1160, 315)], 1208, 300, 'write')
    data([(1010, 315), (930, 315)])
    data([(730, 315), (680, 315)])
    data([(480, 315), (400, 315)])
    data([(580, 215), (580, 270)], 616, 246, 'echo')
    g.block(20, 115, 150, 250, OUT, 'telnetd', ['holds the master;', 'behind it the socket'], '')
    g.block(250, 115, 150, 250, NEW, 'Master', ['the side of the', 'line: /dev/ptyp0', '', 'who waits in select,', 'packet mode'], 'tty_pty.c')
    g.block(480, 115, 200, 100, KERN, 'Input of a terminal', ['echo, erase a character,', '^C sends a signal'], 'ttin in tt0.c, tty.c')
    g.block(760, 115, 170, 100, KERN, 'Input queue', ['finished lines', 'wait for the reader'], 't_rawq')
    g.block(480, 270, 200, 95, KERN, 'Output queue', ['up to 100 characters', 'wait for the master'], 't_outq')
    g.block(730, 270, 200, 95, KERN, 'Output of a terminal', ['new line, tabs, delays'], 'ttwrite in tt0.c, tty.c')
    g.block(1010, 115, 150, 250, NEW, 'Slave', ['the side of the', 'user: /dev/ttyp0', '', 'opens and closes', 'as a terminal'], 'tty_pty.c')
    g.block(1250, 115, 150, 250, OUT, 'Session', ['login, shell, vi:', 'for them it is', 'a terminal'], '')
    y = 445
    g.line([(20, y), (80, y)], True)
    g.text(90, y + 4, 'characters', 11)
    for x, c, t in ((190, OUT, 'programs'), (300, KERN, 'our kernel, as for every terminal'), (540, NEW, 'new in our kernel')):
        g.rect(x, y - 8, 20, 15, c)
        g.text(x + 27, y + 4, t, 11)
    g.save('pty.svg')


def build():
    g = Svg(1420, 560, 'From the source to the running kernel: block diagram')

    def data(pts, x=0, y=0, t='', anchor='middle'):
        g.line(pts, True)
        if t:
            g.text(x, y, t, 11, DATA, anchor, bold=True, back=True)
    g.rect(20, 55, 640, 420, 'none', SOFT, 1.5, dash='7 4')
    g.text(32, 75, 'Where the system is built', 13, SOFT, bold=True)
    g.rect(840, 55, 560, 420, 'none', SOFT, 1.5, dash='7 4')
    g.text(852, 75, 'The machine of the administrator', 13, SOFT, bold=True)
    for y in (145, 210, 320, 420):
        data([(230, y), (300, y)])
    data([(470, 177), (505, 177), (505, 235), (530, 235)])
    data([(470, 320), (490, 320), (490, 260), (530, 260)])
    data([(470, 420), (510, 420), (510, 285), (530, 285)])
    data([(640, 260), (690, 260)])
    data([(810, 260), (870, 260)])
    data([(1020, 230), (1050, 230), (1050, 145), (1080, 145)], 1012, 170, 'modules')
    data([(1020, 290), (1050, 290), (1050, 410), (1080, 410)], 1000, 370, 'programs, netstart')
    data([(1160, 190), (1160, 240)], 1170, 220, 'links', 'start')
    data([(1230, 285), (1270, 285)])
    g.line([(1230, 410), (1325, 410), (1325, 330)])
    g.text(1240, 402, 'sets up the lines', 11, back=True)
    g.block(40, 95, 190, 75, KERN, 'Kernel as it was', ['with #ifdef INET'], 'uts/sys, dev, conf')
    g.block(40, 180, 190, 75, NEW, 'Our part', ['netproc, select, ...'], 'common/uts/net')
    g.block(40, 280, 190, 80, NET, 'Network of BSD', ['TCP/IP, sockets, SLIP'], 'common/uts/bsd')
    g.block(40, 380, 190, 80, NET, 'Programs of BSD', ['telnet, inetd ...'], 'cmd/net, lib/libnet')
    g.block(300, 120, 170, 115, KERN, 'Modules, kernel', ['compiled with INET'], 'LIB1, LIB2, conf.o ...')
    g.block(300, 280, 170, 80, NET, 'Modules, network', ['for segments 10 to 13'], 'netinet.o, netmbuf.o, netsock.o')
    g.block(300, 380, 170, 80, OUT, 'Programs, library', ['compiled for the Z8000'], '/z/bin, libnet.a')
    g.block(530, 215, 110, 90, OUT, 'Package', ['net'], 'packages.csv')
    g.block(690, 215, 120, 90, OUT, 'Tape, floppies', ['ZEUS: tape', 'WEGA: net1, net2'], '')
    g.block(870, 215, 150, 90, OUT, 'Installation', ['/etc/package or tar,', 'then netinst'], '/z/net, /z/bin')
    g.block(1080, 100, 160, 90, OUT, 'sysgen', ['asks for the network,', 'compiles the settings'], 'sysgen.c, sysgen.sh')
    g.block(1080, 240, 150, 90, NEW, 'New kernel', ['in /z/net, then', 'copied to /'], '/zeus, /wega')
    g.block(1080, 365, 150, 90, OUT, 'Programs', ['netstart, slattach,', 'ifconfig, inetd ...'], '/etc, /z/bin')
    g.block(1270, 240, 115, 90, OUT, 'Running', ['system with', 'the network'], '')
    y = 520
    g.line([(20, y), (80, y)], True)
    g.text(90, y + 4, 'files', 11)
    for x, c, t in ((150, KERN, 'our kernel'), (270, NET, 'network of BSD'), (420, NEW, 'new'), (500, OUT, 'programs, media')):
        g.rect(x, y - 8, 20, 15, c)
        g.text(x + 27, y + 4, t, 11)
    g.save('build.svg')


if __name__ == '__main__':
    build()
    slip_frame()
    netproc()
    pty()
    connection()
    mbuf()
    chain()
    states()
    flows()
    inside()
    segments()
    stack()
    black_box()
    for b in (False, True):
        overview(b)
        packet_in(b)
    packet_out()
    classes()
