#!/bin/sh
# release.sh: the release 3.21 update of WEGA and ZEUS from the files of git (increments 180, 270; make -C host release).
#   1. the tools it needs, all missing ones named at once (MAME and its ROMs only warned: the boot test alone needs them)
#   2. a copy of the files of git (src old host) in build/wega/tree: the working tree is not written
#   3. host/tools/selfbuild.sh, the same as checkall: the C99 tools of host/ and the root of the build (build/wega/hbin, boot, oldroot), then make
#      check stage1 lib stage2 cmds uts, make install PREFIX=build/wega/root; under the emulator only the old compilers and what a Makefile starts.
#      Nothing of tmp/ is read.
#   4. the install tree against host/release/expected-wega321.csv (mkexpected.py check): stops on a difference
#   5. the 14 installation floppies and the start disk (host/floppies: mkfloppies.py, mkstart.py) and those of the packages for /z (mkpkg.py), raw, .cqm, .td0; stops when a file is missing or does not fit
#   6. the two hard disks (mkdisk.py): disk1 (ROB K5504.50, the kernel and the tree as released, /z empty), disk2 (1024/16/18,
#      the kernel disk2/wega of uts/conf with a /z of 200000 blocks, src and old on /z), raw and .chd (chdman createhd)
#   7. ZEUS: make install VARIANT=zeus PREFIX=build/wega/root.zeus in the same tree with the same tools, as checkall does; zeus-images.sh:
#      the install tree against expected-zeus321.csv, the update tape (stops unless it has the checksum of the original), the
#      installation tape with the update in it (its checksum: images-zeus321.sha256), the two disks (disk1 as released, disk2 with the sources on /z) in build/wega/images/zeus
#   8. build/out/release: a ZIP per kind (wega321-update-floppies-raw.zip, -cqm, -td0; -packages and -start likewise; wega321-update-disk1-raw.zip,
#      -chd; wega321-update-disk2-raw.zip, -chd; zeus321-update-tape.zip: the installation tape with the update in it; zeus321-upgrade-tape.zip: the update
#      tape of Zilog alone; zeus321-update-disk1-raw.zip, -chd, zeus321-update-disk2-raw.zip, -chd; the names without "update" are those of the release 3.21), the times of the
#      files fixed (SOURCE_DATE_EPOCH, default 600000000), so that two runs give the same ZIP; SHA256SUMS of them
# The boot test of the disks in MAME: make -C host release-test (boottest.py; after this).
# The logs: build/wega/make.log, install.log. macOS: build/ is a link to the case-sensitive volume (getty and GETTY).
# Environment: as paths.sh; MAKEJOBS (default -jNPROC).
HERE=`cd "\`dirname "$0"\`" && pwd`
REPO=`cd $HERE/../.. && pwd`
WEGA_ROOT=$REPO/build/wega/boot	# made below (3.): nothing of tmp/ is read
export WEGA_ROOT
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
if [ -n "$miss" ]; then
	echo "release: missing:$miss" >&2
	exit 1
fi
[ -x "$MAME_BIN" ] || echo "release: no MAME ($MAME_BIN): the boot test cannot run" >&2

# 2. the copy
# macOS: build is a link to the case-sensitive volume of paths.sh (macvol.sh, mounted on WORK); a link whose target is gone (the
# volume made anew) is made again. B is the physical path: the emulator and the tools see no link in it.
if [ "`uname -s`" = Darwin ]; then
	mount | grep -q " on $WORK (" || { echo "release: the case-sensitive volume is not mounted on $WORK (host/tools/macvol.sh)" >&2; exit 1; }
	[ -L $REPO/build ] && [ ! -e $REPO/build ] && rm -f $REPO/build
	[ -e $REPO/build ] || { mkdir -p $WORK/build && ln -s $WORK/build $REPO/build; } || exit 1
fi
mkdir -p $REPO/build/wega || exit 1
B=`cd $REPO/build/wega && pwd -P`
# the build needs a file system that tells getty from GETTY (macOS: the volume above)
c=$B/.case$$
rm -f $c.a $c.A && : > $c.a && if [ -e $c.A ]; then
	rm -f $c.a
	echo "release: $B does not tell upper from lower case (macOS: build must be the link to the volume of host/tools/macvol.sh)" >&2
	exit 1
fi
rm -f $c.a
WEGA_ROOT=$B/boot	# the physical path of what 1. named
export WEGA_ROOT
rm -rf $B/tree $B/root $B/root.zeus $B/bin $B/hbin $B/boot $B/boottree $B/oldroot
mkdir -p $B/tree $B/root
(cd $REPO && git ls-files -co --exclude-standard -- src old host | tar cf - -T - 2>/dev/null) | (cd $B/tree && tar xf -) || exit 1
# the submodule PLZ from the commit the repository pins (tag v3.1-wega of PLZ), not its working tree (objects of a host build)
PLZC=`cd $REPO && git ls-tree HEAD host/PLZ | awk '{print $3}'`
rm -rf $B/tree/host/PLZ && mkdir -p $B/tree/host/PLZ || exit 1
(cd $REPO/host/PLZ && git archive --format=tar $PLZC) | (cd $B/tree/host/PLZ && tar xf -)
[ -f $B/tree/host/PLZ/Makefile ] || { echo "release: host/PLZ: no files of $PLZC"; exit 1; }
echo "release: the files of git in $B/tree, PLZ $PLZC `cd $REPO/host/PLZ && git describe --tags --exact-match $PLZC 2>/dev/null`"

# 3. build and install
SB=$REPO/host/tools/selfbuild.sh
sh $SB tools $B $B/tree "$EMU" > $B/boot.log 2>&1 || { echo "release: the tools and the root of the build, see $B/boot.log" >&2; exit 1; }
echo "release: the tools and the root of the build in $B/hbin, $B/boot"
P=$B/hbin:$B/bin
RUN=hrun
export RUN
if { sh $SB run $B make -C $B/tree/src check stage1 OLDROOT=$B/oldroot MAKEARGS="$J" && sh $SB lib $B $B/tree &&
     sh $SB run $B make -C $B/tree/src stage2 cmds uts OLDROOT=$B/oldroot MAKEARGS="$J"; } > $B/make.log 2>&1; then :; else
	echo "release: make failed, see $B/make.log" >&2
	exit 1
fi
if sh $SB run $B make -C $B/tree/src install PREFIX=$B/root MAKEARGS="$J" > $B/install.log 2>&1; then :; else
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
python3 $F/mkfloppies.py --tree $B/root --floppies $B/floppies --pack $B/tree/host/pack/pack --out $B/images/floppies \
	--convert cqm,td0 --dskconv "$DSKCONV" >> $B/floppies.log 2>&1 || { echo "release: the floppies, see $B/floppies.log" >&2; exit 1; }
python3 $F/mkstart.py --tree $B/root --floppies $B/floppies --out $B/images/start \
	--convert cqm,td0 --dskconv "$DSKCONV" >> $B/floppies.log 2>&1 || { echo "release: the start disk, see $B/floppies.log" >&2; exit 1; }
python3 $F/mkpkg.py --tree $B/root --out $B/images/packages \
	--convert cqm,td0 --dskconv "$DSKCONV" >> $B/floppies.log 2>&1 || { echo "release: the floppies of the packages, see $B/floppies.log" >&2; exit 1; }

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

# 7. ZEUS
if (cd $B/tree/src && PATH=$P:$PATH make install VARIANT=zeus VDEF=-DZEUS PREFIX=$B/root.zeus MAKEARGS="$J") > $B/install.zeus.log 2>&1; then :; else
	echo "release: make install VARIANT=zeus failed, see $B/install.zeus.log" >&2
	exit 1
fi
Z=$B/images/zeus
ZEUS_OUT=$Z ZEUS_SRC=$B/tree/src ZEUS_PATH=$P sh $HERE/zeus-images.sh $B/root.zeus > $B/zeus-images.log 2>&1 ||
	{ echo "release: the tape and the disks of ZEUS, see $B/zeus-images.log" >&2; exit 1; }
mkdir -p $Z/zeus-tape $Z/zeus-update-tape $Z/zeus-disk1 $Z/zeus-disk2
mv $Z/zeus-3.21-update-install.tap $Z/zeus-tape && mv $Z/zeus-3.21-upgrade.tap $Z/zeus-update-tape && mv $Z/zeus-3.21.img $Z/zeus-disk1/zeus-3.21.raw && mv $Z/zeus-3.21.chd $Z/zeus-disk1 &&
mv $Z/zeus-3.21-src.img $Z/zeus-disk2/zeus-3.21-src.raw && mv $Z/zeus-3.21-src.chd $Z/zeus-disk2 || exit 1
echo "release: `grep 'as expected' $B/zeus-images.log | tr '\n' ';'` 2 disks of ZEUS"

# 8. the ZIPs
O=$REPO/build/out/release
rm -rf $O
mkdir -p $O
T=`python3 -c "import time; print(time.strftime('%Y%m%d%H%M.%S', time.gmtime(${SOURCE_DATE_EPOCH:-600000000})))"`
for k in floppies:raw floppies:cqm floppies:td0 packages:raw packages:cqm packages:td0 start:raw start:cqm start:td0 disk1:raw disk1:chd disk2:raw disk2:chd; do
	e=${k#*:} k=${k%%:*}
	(cd $B/images/$k && TZ=UTC touch -t $T *.$e && TZ=UTC zip -q -X $O/wega321-update-$k-$e.zip `ls *.$e | LC_ALL=C sort`) || exit 1	# C: the same order on every host
done
for k in tape:tap: update-tape:tap: disk1:raw:-raw disk1:chd:-chd disk2:raw:-raw disk2:chd:-chd; do
	n=${k##*:} k=${k%:*} e=${k#*:} k=${k%%:*}
	case $k in update-tape) z=upgrade-tape ;; *) z=update-$k ;; esac	# the tape of Zilog; what has the update in it
	(cd $Z/zeus-$k && TZ=UTC touch -t $T *.$e && TZ=UTC zip -q -X $O/zeus321-$z$n.zip *.$e) || exit 1
done
echo "release: `ls $O | wc -l | tr -d ' '` ZIPs in $O"
# the checksums of the ZIPs (for the release on GitHub)
(cd $O && if command -v sha256sum >/dev/null 2>&1; then sha256sum *.zip; else shasum -a 256 *.zip; fi > SHA256SUMS) || exit 1
echo "release: $O/SHA256SUMS"
