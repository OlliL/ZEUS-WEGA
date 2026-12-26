#!/bin/sh
# zeus-images.sh TREE: the installation tape and the disk of ZEUS 3.21 (increment 270) into build/out/zeus, from TREE, the install
# tree of the ZEUS build (install.zeus of host/tools/checkall.sh -b). The tape is compared with the original when that is there
# (MAME_S8000 of paths.sh): a difference is an error.
# The disk has the package plzasm (/bin/as: without it no source in PLZ/ASM can be assembled;
# owner 2026-12-26), the others come from the tape (/etc/package).
REPO=`cd "\`dirname "$0"\`/../.." && pwd`
. $REPO/host/tools/paths.sh
[ -d "$1" ] || { echo "zeus-images: TREE is no directory: $1" >&2; exit 1; }
O=$REPO/build/out/zeus
rm -rf $O/tape
mkdir -p $O/tape || exit 1
# the programs that are only on the tape, with the tools of "make -C host src"
[ -x $WBIN/cas ] || { echo "zeus-images: no tools in $WBIN: make -C host wbin" >&2; exit 1; }
(PATH=$WBIN:$PATH; export PATH; make -s -C $REPO/src/zeus/cmd tape TAPE=$O/tape) || exit 1
ORIG=$MAME_S8000/tapes/images/zeus-3.21-install.tap
if [ -f "$ORIG" ]; then
	python3 $REPO/host/tapes/mktape.py --tree "$1" --built $O/tape --out $O/zeus-3.21-install.tap --compare "$ORIG" || exit 1
else
	echo "zeus-images: no original tape ($ORIG): not compared" >&2
	python3 $REPO/host/tapes/mktape.py --tree "$1" --built $O/tape --out $O/zeus-3.21-install.tap || exit 1
fi
python3 $REPO/host/release/mkzeusdisk.py --package plzasm $O/zeus-3.21-install.tap $O/zeus-3.21.img || exit 1
"$CHDMAN" createhd -f -i $O/zeus-3.21.img -o $O/zeus-3.21.chd -chs 1024,8,32 -ss 512 > /dev/null 2>&1 || exit 1
(cd $O && ls -l zeus-3.21*)
