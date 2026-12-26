#!/usr/bin/env python3
"""zeusupdate.py: the root of ZEUS 3.21 with the tape "ZEUS 3.21 UPDATE" installed (increment 280): the reference of checkall (ZEUS_ROOT).

Usage: zeusupdate.py [-c] [TAR [ROOT321 [OUT]]]    TAR      tmp/zeus321_upgrade/file-000.tar, the tar file of the tape
                                                    ROOT321  the root of ZEUS 3.21 (ZEUS321_ROOT), only read
                                                    OUT      tmp/zeus321update_root, made anew
       -c: print the files of OUT that differ from ROOT321 or are new, one path per line (what host/OPEN_ZEUS begins with); nothing is made

Does what INSTALL of the tape does: the files to their directories (mv keeps their dates), then "ar r LIB1 sys1.o" and "ar r slibc.a malloc.o": the
member is replaced in its place, its header is made from the file. INSTALL makes no kernel: /zeus stays that of 3.21. Not made: /tmp/save (the old files).
Hard links stay hard links. The devices are left out (only root can make them; zeuscmp.py does not compare them, the emulator has its own).
The modes are those of the tape with the right to read for all added, as ROOT321 was unpacked (increment 270, "modes and owners").
"""
import filecmp
import os
import shutil
import stat
import struct
import sys
import tarfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import paths
import war

TOP = '3.21.update/'
# the loops of INSTALL: where the files go
DEST = {
    'lib': 'cparse scparse codgen scodgen cpp popt spopt libc.a slibc.a malloc.o',
    'usr/bin': 'delta get prs val',
    'bin': 'cc scc cas sld',
    'usr/lib': 'libcurses.a slibcurses.a libscreen.a slibscreen.a lp_nf text_nf',
    'usr/sys/dev': 'md.o',
    'usr/sys/sys': 'sys1.o',
}
ARR = (('usr/sys/sys/LIB1', 'usr/sys/sys/sys1.o'), ('lib/slibc.a', 'lib/malloc.o'))


def copytree(src, dst):
    """src to dst without the devices; hard links are kept, the modes of the directories set last"""
    seen, dirs = {}, []
    for d, _, names in os.walk(src):
        t = os.path.normpath(os.path.join(dst, os.path.relpath(d, src)))
        os.mkdir(t, 0o755)
        dirs.append((d, t))
        for n in names:
            p, q = os.path.join(d, n), os.path.join(t, n)
            st = os.lstat(p)
            if stat.S_ISLNK(st.st_mode):
                os.symlink(os.readlink(p), q)
            elif stat.S_ISREG(st.st_mode):
                k = (st.st_dev, st.st_ino)
                if k in seen:
                    os.link(seen[k], q)
                else:
                    shutil.copy2(p, q)
                    os.chmod(q, stat.S_IMODE(st.st_mode) | 0o400)	# the copy is the user's: 4115 (uustat) must be readable for him, as in keepmodes.py
                    seen[k] = q
    for d, t in reversed(dirs):
        shutil.copystat(d, t)


def replace(path, data, mode, mtime):
    """a new file under the name (a link of the old one keeps the old content, as mv does)"""
    if os.path.lexists(path):
        os.unlink(path)
    with open(path, 'wb') as f:
        f.write(data)
    os.chmod(path, mode | 0o404)
    os.utime(path, (mtime, mtime))


def ar_r(lib, name, ti, body):
    """ar r: the member replaced where it stands, its header from the file (ti: its entry of the tape)"""
    data = open(lib, 'rb').read()
    m = [x for x in war.members(data) if x['name'] == name]
    if len(m) != 1:
        sys.exit('zeusupdate: %s: %d members %s' % (lib, len(m), name))
    m = m[0]
    hdr = struct.pack('>14sIBBHI', name.encode(), ti.mtime, ti.uid, ti.gid, stat.S_IFREG | ti.mode, len(body))
    end = m['off'] + m['size'] + (m['size'] & 1)
    st = os.stat(lib)
    with open(lib, 'wb') as f:
        f.write(data[:m['hdr']] + hdr + body + b'\0' * (len(body) & 1) + data[end:])
    os.utime(lib, (st.st_mtime, st.st_mtime))


def make(tar, root, out):
    if not os.path.isdir(root):
        sys.exit('zeusupdate: no root of ZEUS 3.21: %s' % root)
    with tarfile.open(tar) as t:
        files = {}
        for ti in t.getmembers():
            if ti.name.startswith(TOP):
                files[ti.name[len(TOP):]] = (ti, t.extractfile(ti).read())	# a link: the content of the file it names
    where = {n: d for d, l in DEST.items() for n in l.split()}
    where.update({n: 'usr/lib/me' for n in files if n.endswith('.me')})
    if set(where) != set(files):
        sys.exit('zeusupdate: the tar file is not the update: %s' % sorted(set(where) ^ set(files)))
    new = out + '.new'
    if os.path.exists(new):
        shutil.rmtree(new)
    copytree(root, new)
    os.makedirs(os.path.join(new, 'usr/lib/me'))	# the mkdir of INSTALL; the mode is that of WEGA 3.1
    os.chmod(os.path.join(new, 'usr/lib/me'), 0o755)
    for n, d in where.items():
        ti, body = files[n]
        replace(os.path.join(new, d, n), body, ti.mode, ti.mtime)
    for lib, obj in ARR:
        n = os.path.basename(obj)
        ar_r(os.path.join(new, lib), n, *files[n])
    if os.path.exists(out):
        shutil.rmtree(out)
    os.rename(new, out)
    print('zeusupdate: %s: %d files of the update, %d archives' % (out, len(files), len(ARR)))


def changed(root, out):
    for d, _, names in os.walk(out):
        for n in names:
            p = os.path.join(d, n)
            r = os.path.relpath(p, out)
            q = os.path.join(root, r)
            if not os.path.exists(q) or not filecmp.cmp(p, q, shallow=False):
                yield r


def main():
    a = sys.argv[1:]
    c = a[:1] == ['-c']
    a = a[c:]
    if len(a) > 3 or a[:1] in (['-h'], ['--help']):
        sys.exit(__doc__)
    a += [os.path.join(paths.REPO, 'tmp/zeus321_upgrade/file-000.tar'), paths.ZEUS321_ROOT, os.path.join(paths.REPO, 'tmp/zeus321update_root')][len(a):]
    if c:
        print('\n'.join(sorted(changed(a[1], a[2]))))
    else:
        make(*a)


if __name__ == '__main__':
    main()
