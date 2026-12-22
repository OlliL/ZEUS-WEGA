#!/bin/sh
# cpb.sh NAME "FLAGS" [BASEROOT]: scparse of vc built with -DSEG FLAGS into private root $S/o_NAME (copy of BASEROOT or OLDROOT)
REPO=`cd "\`dirname "$0"\`/../../.." && pwd`; . "$REPO/host/tools/paths.sh"
S=/tmp/claude-1000/-mnt-share-cvs-P8000/6b8d4c9d-ace2-40e9-b4e5-33a880fd019b/scratchpad
O=${3:-$OLDROOT}
name=$1; B=$S/pp_$name
rm -rf $B; mkdir -p $B/src/common/cmd/cc $B/src/common/lib/libc
cp -r $REPO/src/common/cmd/cc/cparse $B/src/common/cmd/cc/cparse; cp -r $REPO/src/common/cmd/cc/mip $REPO/src/common/cmd/cc/z8000 $B/src/common/cmd/cc/
cp $REPO/src/common/lib/*.a $B/src/common/lib/ 2>/dev/null; mkdir -p $B/src/common/lib/libc/nonseg; cp -r $REPO/src/common/lib/libc/nonseg/crt $B/src/common/lib/libc/nonseg/crt
cd $B/src/common/cmd/cc/cparse && rm -f build/segvc/*.o build/segvc/scparse
sed -i "s|^\(\tcd build/segvc .* CFLAGS=\"\$(CFLAGS) -DSEG\).*\"|\1 $2\"|" Makefile
grep -n "build/segvc ;" Makefile | cut -c60-240
PATH=$S/wbin:$PATH make -s build/segvc/scparse MAKEARGS=-j8 2>&1 | grep -i "error\|undefined" | head -5
[ -f build/segvc/scparse ] || { echo "no build"; exit 1; }
[ "$O" = "$S/o_$name" ] || { rm -rf $S/o_$name; cp -a $O $S/o_$name; }
cp build/segvc/scparse $S/o_$name/lib/vc/scparse && echo "built o_$name"
