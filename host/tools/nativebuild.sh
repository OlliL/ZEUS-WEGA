#!/bin/sh
# nativebuild.sh: the native build of 3.21 as the owner starts it on the machine, but under the emulator: the make, sh, cc ... of the install tree of a
# checkall build src and old below /z. Finds what the build on the host cannot see: make runs sh -ce, whose -e also ends at the left side of ||; a program
# cannot be written while it runs. Nothing of the original roots (SRC-15). Not seen: the space of the disk, the memory, faults of the kernel (MAME).
#
#   nativebuild.sh wega|zeus TREE [DIR]    TREE: the install tree of the system (/tmp/wega_check.NAME/install, install.zeus); DIR: the work directory
#                                          (default /tmp/wega_native.SYSTEM; made anew, a run that passed removes it, KEEP=1 keeps it)
#   CONT=1 nativebuild.sh ...              go on in DIR after a stop: only the sources that have changed are written again
# 1. DIR/root: a copy of TREE with src and old of the working tree (the files git knows) in /z, as on the disk of the release
# 2. make ... all install in /z/src, the call of increment 275 (LOG: DIR/make.log)
#    -e: the native make hands the macros of its command line down to the makes it starts only so; GNU make always does. Without it VARIANT and VDEF
#    of ZEUS are lost in the directories below. SHELL: with -e that of the environment (csh) would hold.
#    The environment has SHELL=/bin/csh, as at the login of the owner; WEGA is made without -e: a Makefile without SHELL = /bin/sh is run by csh
#    then, whose || and && are the wrong way round.
# 3. /z/install against host/release/expected-*321.csv (nativecmp.py, DIR/check.txt)
# 4. the same make once more: a build that goes on after a stop (DIR/again.log), and the list again
# GOALS="check stage1": other targets, then without 3. Exit status 0 when all of it holds.
HERE=`cd "\`dirname "$0"\`" && pwd`
. "$HERE/paths.sh"
sys=$1 tree=$2 d=${3:-/tmp/wega_native.$1}
case $sys in
wega)	vars= ;;
zeus)	vars='-e SHELL=/bin/sh VARIANT=zeus VDEF=-DZEUS' ;;
*)	sed -n 6,14p "$0" >&2; exit 2 ;;
esac
[ -x "$tree/bin/make" ] || { echo "nativebuild: $tree is no install tree (make -C host checkall NAME=x CHECK_KEEP=1)" >&2; exit 2; }
make -C "$HERE/../z8k-emu" z8k-emu-native > /dev/null || exit 1
E=`cd "$HERE/../z8k-emu" && pwd`/z8k-emu-native
if [ -e "$d" ] && [ ! -e "$d/.nativebuild" ]; then echo "nativebuild: $d is not mine" >&2; exit 2; fi
if [ -n "$CONT" ]; then [ -d "$d/root/z/src" ] || { echo "nativebuild: nothing to go on with in $d" >&2; exit 2; }
else rm -rf "$d" && mkdir -p "$d" && : > "$d/.nativebuild" && cp -a "$tree" "$d/root" || exit 1; fi
R=`cd "$d/root" && pwd -P`
mkdir -p "$R/tmp" "$R/usr/tmp" "$R/z/oldroot" "$R/z/install" && cp "$E" "$d/emu" || exit 1
python3 - "$HERE" "$R/z" $sys <<'P' || exit 1
import os, sys
sys.path.insert(0, sys.argv[1])
import mkzfs
for p, (ex, data) in mkzfs.build_only(mkzfs.sources(True)).items():
    if sys.argv[3] == 'zeus' and p.startswith('src/wega/') and not p.startswith('src/wega/head/'):	# as host/release/mkzeusdisk.py
        continue
    f = os.path.join(sys.argv[2], p)
    os.makedirs(os.path.dirname(f), exist_ok=True)
    if os.path.isfile(f) and open(f, 'rb').read() == data:	# CONT=1
        continue
    open(f, 'wb').write(data)
    os.chmod(f, 0o755 if ex else 0o644)
P
if [ $sys = zeus ]; then	# plz, plzcg, plzsys, which ZEUS does not have, as on the disk zeus-3.21-src (mkzeusdisk.py --plz): from the ZEUS build beside TREE
	for f in plz cg/build/plzcg sys/build/plzsys; do
		x=${f##*/}
		rm -f "$R/usr/bin/$x" ; cp "$tree/../tree/WEGA/src/common/cmd/plz/$f" "$R/usr/bin/$x" && "$d/emu" -r "$R" /usr/bin/strip "/usr/bin/$x" && chmod 751 "$R/usr/bin/$x" || exit 1
	done
fi
run()	# run LOG: the make of the owner
{
	chmod -R u+w "$R/z/install"	# root writes over a file of mode 400 (pb.image), the user of the emulator does not
	(cd "$R" && "$d/emu" -r "$R" -e PATH=/bin:/usr/bin:/etc:/z/oldroot/bin -e HOME=/ -e SHELL=/bin/csh /bin/sh -c \
		"cd /z/src ; exec make $vars OLDROOT=/z/oldroot PREFIX=/z/install ${GOALS:-all install}") > "$1" 2>&1 < /dev/null
	rc=$?
	[ $rc = 0 ] || { echo "nativebuild $sys: make stopped ($rc), see $1:"; tail -12 "$1" | cut -c1-300; return 1; }
}
t0=`date +%s`
run "$d/make.log" || exit 1
echo "nativebuild $sys: make ${GOALS:-all install}: ok, $((`date +%s` - t0)) s"
if [ -z "$GOALS" ]; then
	python3 "$HERE/../release/nativecmp.py" $sys "$R/z/install" "$tree" > "$d/check.txt"; c1=$?
	tail -1 "$d/check.txt"
	t0=`date +%s`
	run "$d/again.log" || exit 1
	echo "nativebuild $sys: make once more: ok, $((`date +%s` - t0)) s"
	python3 "$HERE/../release/nativecmp.py" $sys "$R/z/install" "$tree" > "$d/check2.txt"; c2=$?
	tail -1 "$d/check2.txt"
	[ $c1 = 0 ] && [ $c2 = 0 ] || { head -20 "$d/check.txt"; echo "nativebuild $sys: the lists: $d/check.txt, check2.txt"; exit 1; }
fi
[ -n "$KEEP" ] || rm -rf "$d"
