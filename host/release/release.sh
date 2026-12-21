#!/bin/sh
# release.sh: the release WEGA 3.1 from the files of git (increment 180; make -C host release).
#   1. the tools it needs, all missing ones named at once (MAME and its ROMs only warned: the boot test alone needs them)
#   2. a copy of the files of git (src old host) in build/wega/tree: the working tree is not written
#   3. make all, make install PREFIX=build/wega/root (OLDROOT build/wega/oldroot, the tools under the emulator build/wega/bin)
#   4. the install tree against host/release/expected-wega31.csv (mkexpected.py check): stops on a difference
#   5. the 14 installation floppies and the start disk (host/floppies, legacy/followup*.py: the layout of the originals), raw,
#      .cqm, .td0; the raw images against host/release/images-wega31.sha256 (the checksums of the originals): stops on a difference
#   6. the two hard disks (mkdisk.py): disk1 (ROB K5504.50, the kernel and the tree as released, /z empty), disk2 (1024/16/18,
#      the kernel disk2/wega of uts/conf with a /z of 200000 blocks, src and old on /z), raw and .chd (chdman createhd)
#   7. build/out/wega: a ZIP per kind (wega31-floppies-raw.zip, -cqm, -td0; wega31-start-raw.zip, -cqm, -td0;
#      wega31-disk1-raw.zip, -chd; wega31-disk2-raw.zip, -chd), the times of the files fixed (SOURCE_DATE_EPOCH, default
#      600000000), so that two runs give the same ZIP
# The boot test of the disks in MAME: make -C host release-test (boottest.py; after this).
# Today with the tools of checkall (the originals of WEGA_ROOT under the emulator); without them: step 4 of 180.
# The logs: build/wega/make.log, install.log. macOS: build/ is a link to the case-sensitive volume (getty and GETTY).
# Environment: as paths.sh; MAKEJOBS (default -jNPROC); RELEASE_HOSTTOOLS=1: the C99 tools of host/ (hbin.sh) in front of wbin.sh.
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
P=$B/bin
if [ -n "$RELEASE_HOSTTOOLS" ]; then	# step 4 of 180: the C99 tools of host/ in front of the originals
	rm -rf $B/hbin
	make -C $REPO/host all > $B/hbin.log 2>&1 && sh $HERE/hbin.sh $B/hbin >> $B/hbin.log 2>&1 ||
		{ echo "release: the host tools, see $B/hbin.log" >&2; exit 1; }
	P=$B/hbin:$B/bin
	export WEGA_ROOT	# the files of the system the host tools read (today the original root)
fi
RUN=wrun
[ -n "$RELEASE_HOSTTOOLS" ] && RUN=hrun	# hbin.sh: cpp, lint1 and cp of the host, the rest by wrun
export RUN
if (cd $B/tree/src && PATH=$P:$PATH make all OLDROOT=$B/oldroot MAKEARGS="$J") > $B/make.log 2>&1; then :; else
	echo "release: make all failed, see $B/make.log" >&2
	exit 1
fi
if (cd $B/tree/src && PATH=$P:$PATH make install PREFIX=$B/root MAKEARGS="$J") > $B/install.log 2>&1; then :; else
	echo "release: make install failed, see $B/install.log" >&2
	exit 1
fi

# 4. the expected list
python3 $HERE/mkexpected.py check $B/root || exit 1

# 5. the floppies and the start disk
F=$REPO/host/floppies
rm -rf $B/floppies $B/images
mkdir -p $B/images
if (cd $B/tree/src && PATH=$P:$PATH make floppies PREFIX=$B FLOPPIES=/floppies && cd ../host/pack && make) > $B/floppies.log 2>&1; then :; else
	echo "release: make floppies failed, see $B/floppies.log" >&2
	exit 1
fi
python3 $F/legacy/followup.py --tree $B/root --floppies $B/floppies --pack $B/tree/host/pack/pack --out $B/images/floppies \
	--convert cqm,td0 --dskconv "$DSKCONV" >> $B/floppies.log 2>&1 || { echo "release: the floppies, see $B/floppies.log" >&2; exit 1; }
python3 $F/legacy/followup_start.py --tree $B/root --floppies $B/floppies --out $B/images/start \
	--convert cqm,td0 --dskconv "$DSKCONV" >> $B/floppies.log 2>&1 || { echo "release: the start disk, see $B/floppies.log" >&2; exit 1; }
python3 - $HERE/images-wega31.sha256 $B/images/floppies $B/images/start <<'EOF' || exit 1
import hashlib, os, sys
want = dict(l.split()[::-1] for l in open(sys.argv[1]) if l.strip())
bad = []
for n, h in sorted(want.items()):
    p = [os.path.join(d, n) for d in sys.argv[2:] if os.path.exists(os.path.join(d, n))]
    if not p or hashlib.sha256(open(p[0], 'rb').read()).hexdigest() != h:
        bad.append(n)
print('release: %d of %d images as the originals' % (len(want) - len(bad), len(want)) + (': not ' + ' '.join(bad) if bad else ''))
sys.exit(1 if bad else 0)
EOF

# 6. the hard disks
if (cd $B/tree/src/wega/uts/conf && PATH=$P:$PATH make disk2/wega) > $B/disks.log 2>&1; then :; else
	echo "release: the kernel of disk 2, see $B/disks.log" >&2
	exit 1
fi
mkdir -p $B/images/disk1 $B/images/disk2
python3 $HERE/mkdisk.py --tree $B/root --drive K5504 --out $B/images/disk1/disk1.raw >> $B/disks.log 2>&1 &&
python3 $HERE/mkdisk.py --tree $B/root --drive MAME151 --kernel $B/tree/src/wega/uts/conf/disk2/wega --zgit \
	--out $B/images/disk2/disk2.raw >> $B/disks.log 2>&1 || { echo "release: the disks, see $B/disks.log" >&2; exit 1; }
for d in disk1:1024,5,18 disk2:1024,16,18; do
	"$CHDMAN" createhd -i $B/images/${d%%:*}/${d%%:*}.raw -o $B/images/${d%%:*}/${d%%:*}.chd -chs ${d#*:} -ss 512 -c none -f >> $B/disks.log 2>&1 ||
		{ echo "release: chdman, see $B/disks.log" >&2; exit 1; }
done
echo "release: `grep -c '^check:' $B/disks.log` disks, every entry of the list on them"

# 7. the ZIPs
O=$REPO/build/out/wega
rm -rf $O
mkdir -p $O
T=`python3 -c "import time; print(time.strftime('%Y%m%d%H%M.%S', time.gmtime(${SOURCE_DATE_EPOCH:-600000000})))"`
for k in floppies:raw floppies:cqm floppies:td0 start:raw start:cqm start:td0 disk1:raw disk1:chd disk2:raw disk2:chd; do
	e=${k#*:} k=${k%%:*}
	(cd $B/images/$k && TZ=UTC touch -t $T *.$e && TZ=UTC zip -q -X $O/wega31-$k-$e.zip `ls *.$e | sort`) || exit 1
done
echo "release: `ls $O | wc -l | tr -d ' '` ZIPs in $O"
