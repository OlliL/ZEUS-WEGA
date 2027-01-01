#!/bin/sh
# zeus-images.sh TREE: the installation tape and the two disks of ZEUS (increments 270, 320) into build/out/zeus, from TREE, the install tree of the ZEUS
# build (install.zeus of host/tools/checkall.sh -b). TREE is held against expected-zeus.csv; the manual pages are packed on the tape and the disks.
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
[ -n "$ZEUS_PATH" ] || { WEGA_ROOT=$REPO/tmp/self/boot.zeus; RUN=hrun; export RUN; export WEGA_ROOT; }	# the root those tools read
[ -x ${ZPATH%%:*}/cas ] || { echo "zeus-images: no tools in $ZPATH: make -C host wbin SYS=zeus" >&2; exit 1; }
(PATH=$ZPATH:$PATH; export PATH; make -s -C $ZSRC/zeus/cmd tape TAPE=$O/tape) || exit 1
python3 $REPO/host/release/mkexpected.py --zeus check "$1" || exit 1
# the manual pages packed, in a copy of TREE (increment 308)
K=$O/tree
rm -rf $K && cp -a "$1" $K && make -s -C $REPO/host/pack || exit 1
printf '#!/bin/sh\nshift\nexec %s "$@"\n' $REPO/host/pack/pack > $O/hpack && chmod +x $O/hpack || exit 1
(RUN=$O/hpack; export RUN; sh $ZSRC/packman.sh $K/usr/man) || exit 1
python3 $REPO/host/tapes/mktape.py --tree $K --built $O/tape --out $O/zeus-4.0-install.tap || exit 1
# the PLZ/SYS compiler for the disk with the sources: ZEUS does not have it, its libp.a and plzcg2, plzcg3 are made with it (owner 2026-12-27)
P=$O/plz
rm -rf $P && mkdir -p $P || exit 1
for f in plz cg/build/plzcg sys/build/plzsys; do
	cp $ZSRC/common/cmd/plz/$f $P/${f##*/} && (PATH=$ZPATH:$PATH; strip $P/${f##*/}) || { echo "zeus-images: no $f in $ZSRC/common/cmd/plz" >&2; exit 1; }
done
# two disks: zeus-4.0 as released, zeus-4.0-src with the sources on /z (for the native build), made at the same time
disk() {	# NAME [OPTION]
	n=$1; shift
	python3 $REPO/host/release/mkzeusdisk.py --tree $K --out $O/$n.img --package plzasm "$@" &&
	python3 $REPO/host/release/zeusdiskcmp.py $O/$n.img &&
	"$CHDMAN" createhd -f -i $O/$n.img -o $O/$n.chd -chs 1024,8,32 -ss 512 -c none > /dev/null 2>&1 ||
		{ echo "zeus-images: the disk $n" >&2; return 1; }
}
disk zeus-4.0 & p=$!
disk zeus-4.0-src --src --plz $P || { wait $p; exit 1; }
wait $p || exit 1
rm -rf $K $O/hpack
(cd $O && ls -l zeus-4.0*)
