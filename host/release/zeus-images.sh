#!/bin/sh
# zeus-images.sh TREE: the update tape, the installation tape with the update in it and the two disks of ZEUS 3.21 (increments 270, 292) into
# build/out/zeus, from TREE, the install tree of the ZEUS build (install.zeus of host/tools/checkall.sh -b). TREE is held against expected-zeus321.csv,
# the tapes against images-zeus321.sha256: zeus-3.21-upgrade.tap is the original byte for byte (compared with it, when it is there: MAME_S8000 of
# paths.sh); zeus-3.21-update-install.tap has no original, its checksum is the one of the release. A difference is an error.
# The disks have the package plzasm (/bin/as: without it no source in PLZ/ASM can be assembled;
# owner 2026-12-26), the others come from the tape (/etc/package).
# Environment (release.sh): ZEUS_OUT another directory, ZEUS_SRC the src TREE was made from, ZEUS_PATH the directories of its tools.
REPO=`cd "\`dirname "$0"\`/../.." && pwd`
. $REPO/host/tools/paths.sh
[ -d "$1" ] || { echo "zeus-images: TREE is no directory: $1" >&2; exit 1; }
O=${ZEUS_OUT:-$REPO/build/out/zeus}
ZSRC=${ZEUS_SRC:-$REPO/src}
ZPATH=${ZEUS_PATH:-$WBIN}
rm -rf $O/tape
mkdir -p $O/tape || exit 1
# the programs that are only on the tape, with the tools of "make -C host src"
[ -n "$ZEUS_PATH" ] || { WEGA_ROOT=$REPO/tmp/self/boot; export WEGA_ROOT; }	# the root those tools read
[ -x ${ZPATH%%:*}/cas ] || { echo "zeus-images: no tools in $ZPATH: make -C host wbin" >&2; exit 1; }
(PATH=$ZPATH:$PATH; export PATH; make -s -C $ZSRC/zeus/cmd tape TAPE=$O/tape) || exit 1
python3 $REPO/host/release/mkexpected.py --zeus check "$1" || exit 1
# the update tape: slibc.a as it is before INSTALL
(PATH=$ZPATH:$PATH; export PATH; make -s -C $ZSRC/common/lib/libc tape VARIANT=zeus VDEF=-DZEUS) || exit 1
ORIG=$MAME_S8000/tapes/images/zeus-3.21-upgrade.tap
C=
[ -f "$ORIG" ] && C="--compare $ORIG"
python3 $REPO/host/tapes/mkupdate.py --tree "$1" --slibc $ZSRC/common/lib/libc/build/seg/slibc-tape.a --out $O/zeus-3.21-upgrade.tap $C || exit 1
python3 $REPO/host/tapes/mktape.py --tree "$1" --built $O/tape --update --out $O/zeus-3.21-update-install.tap || exit 1
for t in upgrade update-install; do python3 $REPO/host/release/mkexpected.py --zeus tape $O/zeus-3.21-$t.tap || exit 1; done
# the PLZ/SYS compiler for the disk with the sources: ZEUS does not have it, its libp.a and plzcg2, plzcg3 are made with it (owner 2026-12-27)
P=$O/plz
rm -rf $P && mkdir -p $P || exit 1
for f in plz cg/build/plzcg sys/build/plzsys; do
	cp $ZSRC/common/cmd/plz/$f $P/${f##*/} && (PATH=$ZPATH:$PATH; strip $P/${f##*/}) || { echo "zeus-images: no $f in $ZSRC/common/cmd/plz" >&2; exit 1; }
done
# two disks: zeus-3.21 as released, zeus-3.21-src with the sources on /z (for the native build), made at the same time
disk() {	# NAME [OPTION]
	n=$1; shift
	python3 $REPO/host/release/mkzeusdisk.py --package plzasm "$@" $O/zeus-3.21-update-install.tap $O/$n.img &&
	python3 $REPO/host/release/zeusdiskcmp.py $O/$n.img &&
	"$CHDMAN" createhd -f -i $O/$n.img -o $O/$n.chd -chs 1024,8,32 -ss 512 > /dev/null 2>&1 ||
		{ echo "zeus-images: the disk $n" >&2; return 1; }
}
disk zeus-3.21 & p=$!
disk zeus-3.21-src --src --plz $P || { wait $p; exit 1; }
wait $p || exit 1
(cd $O && ls -l zeus-3.21*)
