#!/bin/sh
# release.sh: the release WEGA 3.1 from the files of git (increment 180; make -C host release).
#   1. the tools it needs, all missing ones named at once (MAME and its ROMs only warned: the boot test alone needs them)
#   2. a copy of the files of git (src old host) in build/wega/tree: the working tree is not written
#   3. make all, make install PREFIX=build/wega/root (OLDROOT build/wega/oldroot, the tools under the emulator build/wega/bin)
#   4. the install tree against host/release/expected-wega31.csv (mkexpected.py check): stops on a difference
# Today with the tools of checkall (the originals of WEGA_ROOT under the emulator); without them: step 4 of 180.
# The logs: build/wega/make.log, install.log. macOS: build/ is a link to the case-sensitive volume (getty and GETTY).
# Environment: as paths.sh; MAKEJOBS (default -jNPROC).
HERE=`cd "\`dirname "$0"\`" && pwd`
REPO=`cd $HERE/../.. && pwd`
. $REPO/host/tools/paths.sh
NPROC=`nproc 2>/dev/null || sysctl -n hw.ncpu`
J=${MAKEJOBS:--j$NPROC}

# 1. the tools
miss=''
for t in ${CC:-cc} make python3 zip tar; do
	command -v $t > /dev/null 2>&1 || miss="$miss
  $t"
done
[ -x "$EMU" ] || miss="$miss
  the emulator $EMU (make -C host/z8k-emu)"
m=`python3 -c "import sys; sys.path.insert(0, '$REPO/host/floppies'); import mkfloppies; print(mkfloppies.check_dskconv('$DSKCONV') or '')"`
[ -z "$m" ] || miss="$miss
  $m"
"$CHDMAN" --help > /dev/null 2>&1 || command -v "$CHDMAN" > /dev/null 2>&1 || miss="$miss
  chdman ($CHDMAN; CHDMAN=PATH)"
[ -d "$WEGA_ROOT/bin" ] || miss="$miss
  the WEGA root $WEGA_ROOT (still needed: step 4 of increment 180)"
if [ -n "$miss" ]; then
	echo "release: missing:$miss" >&2
	exit 1
fi
[ -x "$MAME_BIN" ] || echo "release: no MAME ($MAME_BIN): the boot test cannot run" >&2

# 2. the copy
if [ "`uname -s`" = Darwin ] && [ ! -e $REPO/build ]; then
	mkdir -p $WORK/build && ln -s $WORK/build $REPO/build
fi
B=$REPO/build/wega
rm -rf $B/tree $B/root $B/bin
mkdir -p $B/tree $B/root
(cd $REPO && git ls-files -co --exclude-standard -- src old host | tar cf - -T - 2>/dev/null) | (cd $B/tree && tar xf -) || exit 1
echo "release: the files of git in $B/tree"

# 3. build and install
sh $REPO/host/tools/oldroot.sh $WEGA_ROOT $B/oldroot || exit 1
sh $REPO/host/tools/wbin.sh $B/bin $WEGA_ROOT $B/oldroot $EMU || exit 1
RUN=wrun
export RUN
if (cd $B/tree/src && PATH=$B/bin:$PATH make all OLDROOT=$B/oldroot MAKEARGS="$J") > $B/make.log 2>&1; then :; else
	echo "release: make all failed, see $B/make.log" >&2
	exit 1
fi
if (cd $B/tree/src && PATH=$B/bin:$PATH make install PREFIX=$B/root MAKEARGS="$J") > $B/install.log 2>&1; then :; else
	echo "release: make install failed, see $B/install.log" >&2
	exit 1
fi

# 4. the expected list
python3 $HERE/mkexpected.py check $B/root
