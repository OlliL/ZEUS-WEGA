#!/usr/bin/env python3
"""linejoin.py PORT1 PORT2 [-w FILE]: joins the serial lines of two MAME machines (each a null_modem with -bitbN socket.127.0.0.1:PORT);
-w: what goes over the line, in hexadecimal, > from the first to the second. Ends when one of them ends."""
import select
import socket
import sys
import time


def main():
    a = sys.argv[1:]
    log = None
    if '-w' in a:
        i = a.index('-w')
        log = open(a[i + 1], 'w', buffering=1)
        del a[i:i + 2]
    c = []
    srv = []
    for p in a:
        s = socket.socket()
        s.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        s.bind(('127.0.0.1', int(p)))
        s.listen(1)
        srv.append(s)
    for s in srv:
        c.append(s.accept()[0])
    print('linejoin: both connected', flush=True)
    n = [0, 0]
    while True:
        for s in select.select(c, [], [])[0]:
            d = s.recv(4096)
            if not d:
                print('linejoin: %d and %d characters' % tuple(n))
                return
            k = c.index(s)
            n[k] += len(d)
            if log:
                log.write('%.3f %s %s\n' % (time.time(), '><'[k], d.hex()))
            c[1 - k].sendall(d)


if __name__ == '__main__':
    main()
