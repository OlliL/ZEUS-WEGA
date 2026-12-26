#!/bin/sh
# release.sh: the release 3.21 of WEGA and ZEUS from the files of git (increments 180, 270; make -C host release).
#   1. the tools it needs, all missing ones named at once (MAME and its ROMs only warned: the boot test alone needs them)
#   2. a copy of the files of git (src old host) in build/wega/tree: the working tree is not written
#   3. the tools: the C99 tools of host/ (make -C host all, hbin.sh: build/wega/hbin); the pre-stage: build/wega/boot, the root
#      of the build made from src by the host tools in a copy of its own (build/wega/boottree): the headers, the libraries and
#      loose objects as make shipinstall of src/common/lib makes them, yaccpar, and the passes the old compiler drivers run under
#      the emulator (cpp, cparse, scparse, codgen, scodgen, popt, spopt, gopt, cas, ld, sld, by make shipped of src/common/cmd;
#      /bin/mv, which they run to move the files of gopt and fpf);
#      WEGA_ROOT of the host tools and the root of OLDROOT (build/wega/oldroot); under the emulator only the old compilers
#      (build/wega/bin, wbin.sh). Its second half: with the old compilers of that root, make check stage1 lib stage2 and the
#      passes and mv in build/wega/boottree, as the release makes them, installed over those of the first half. make check stage1 lib, the libraries of lib installed over those of the pre-stage in
#      build/wega/boot, make stage2 cmds uts, make install PREFIX=build/wega/root. RELEASE_WBIN=1: instead the tools of WEGA_ROOT
#      (the originals, tmp/wega31_root) under the emulator, make all as checkall does.
#   4. the install tree against host/release/expected-wega321.csv (mkexpected.py check): stops on a difference
#   5. the 14 installation floppies and the start disk (host/floppies: mkfloppies.py, mkstart.py) and those of the packages for /z (mkpkg.py), raw, .cqm, .td0; stops when a file is missing or does not fit
#   6. the two hard disks (mkdisk.py): disk1 (ROB K5504.50, the kernel and the tree as released, /z empty), disk2 (1024/16/18,
#      the kernel disk2/wega of uts/conf with a /z of 200000 blocks, src and old on /z), raw and .chd (chdman createhd)
#   7. ZEUS: make install VARIANT=zeus PREFIX=build/wega/root.zeus in the same tree with the same tools, as checkall does; zeus-images.sh:
#      the install tree against expected-zeus321.csv, the installation tape (stops unless it has the checksum of the original), the
#      two disks (disk1 as released, disk2 with the sources on /z) in build/wega/images/zeus
#   8. build/out/release: a ZIP per kind (wega321-floppies-raw.zip, -cqm, -td0; -packages and -start likewise; wega321-disk1-raw.zip,
#      -chd; wega321-disk2-raw.zip, -chd; zeus321-tape.zip, zeus321-disk1-raw.zip, -chd, zeus321-disk2-raw.zip, -chd), the times of the
#      files fixed (SOURCE_DATE_EPOCH, default 600000000), so that two runs give the same ZIP; SHA256SUMS of them
# The boot test of the disks in MAME: make -C host release-test (boottest.py; after this).
# The logs: build/wega/make.log, install.log. macOS: build/ is a link to the case-sensitive volume (getty and GETTY).
# Environment: as paths.sh; MAKEJOBS (default -jNPROC); RELEASE_WBIN=1: the tools of WEGA_ROOT under the emulator (no host tools).
HERE=`cd "\`dirname "$0"\`" && pwd`
REPO=`cd $HERE/../.. && pwd`
if [ -z "$RELEASE_WBIN" ]; then
	WEGA_ROOT=$REPO/build/wega/boot	# made below (3.): nothing of tmp/ is read
	export WEGA_ROOT
fi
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
[ -n "$RELEASE_WBIN" ] && [ ! -d "$WEGA_ROOT/bin" ] && miss="$miss
  the WEGA root $WEGA_ROOT (RELEASE_WBIN)"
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
if [ -z "$RELEASE_WBIN" ]; then
	WEGA_ROOT=$B/boot	# the physical path of what 1. named
	export WEGA_ROOT
fi
rm -rf $B/tree $B/root $B/root.zeus $B/bin $B/hbin $B/boot $B/boottree $B/oldroot
mkdir -p $B/tree $B/root
(cd $REPO && git ls-files -co --exclude-standard -- src old host | tar cf - -T - 2>/dev/null) | (cd $B/tree && tar xf -) || exit 1
# the submodule PLZ from the commit the repository pins (tag v3.1-wega of PLZ), not its working tree (objects of a host build)
PLZC=`cd $REPO && git ls-tree HEAD host/PLZ | awk '{print $3}'`
# the host tools are made in $REPO/host (below): its PLZ must be that commit without a change
if [ "`cd $REPO/host/PLZ && git rev-parse HEAD`" != "$PLZC" ] || [ -n "`cd $REPO/host/PLZ && git status --porcelain --untracked-files=no`" ]; then
	echo "release: host/PLZ is not the commit $PLZC the repository pins, or has changes (git submodule update host/PLZ)"
	exit 1
fi
rm -rf $B/tree/host/PLZ && mkdir -p $B/tree/host/PLZ || exit 1
(cd $REPO/host/PLZ && git archive --format=tar $PLZC) | (cd $B/tree/host/PLZ && tar xf -)
[ -f $B/tree/host/PLZ/Makefile ] || { echo "release: host/PLZ: no files of $PLZC"; exit 1; }
echo "release: the files of git in $B/tree, PLZ $PLZC `cd $REPO/host/PLZ && git describe --tags --exact-match $PLZC 2>/dev/null`"

# 3. build and install
if [ -n "$RELEASE_WBIN" ]; then	# the originals of WEGA_ROOT under the emulator, as checkall
	sh $REPO/host/tools/oldroot.sh $WEGA_ROOT $B/oldroot || exit 1
	sh $REPO/host/tools/wbin.sh $B/bin $WEGA_ROOT $B/oldroot $EMU || exit 1
	RUN=wrun
	export RUN
	if (cd $B/tree/src && PATH=$B/bin:$PATH make all OLDROOT=$B/oldroot MAKEARGS="$J") > $B/make.log 2>&1; then :; else
		echo "release: make all failed, see $B/make.log" >&2
		exit 1
	fi
	P=$B/bin
else
	make -C $REPO/host all > $B/hbin.log 2>&1 && sh $HERE/hbin.sh $B/hbin >> $B/hbin.log 2>&1 ||
		{ echo "release: the host tools, see $B/hbin.log" >&2; exit 1; }
	sh $REPO/host/tools/wbin.sh $B/bin $WEGA_ROOT $B/oldroot $EMU > /dev/null || exit 1	# the old compilers (OLDROOT made below)
	P=$B/hbin:$B/bin
	RUN=hrun	# hbin.sh: cpp, lint1, cp and the generators of the host, the rest by wrun
	export RUN
	# the pre-stage: build/wega/boot from a copy of its own (its objects must not stand in the tree of the build)
	mkdir -p $B/boottree $WEGA_ROOT/usr/lib
	(cd $REPO && git ls-files -co --exclude-standard -- src old | tar cf - -T - 2>/dev/null) | (cd $B/boottree && tar xf -) || exit 1
	BT=$B/boottree/src/common
	if (cd $BT/head && make install PREFIX=$WEGA_ROOT) && (cd $B/boottree/src/wega/head && make install PREFIX=$WEGA_ROOT) &&
	   (cd $BT/lib && PATH=$P:$PATH make shipinstall PREFIX=$WEGA_ROOT MAKEARGS="$J") &&
	   cp $BT/cmd/yacc/yaccpar $WEGA_ROOT/usr/lib/yaccpar &&
	   (cd $BT/cmd && PATH=$P:$PATH make shipped PARTS= SUBDIRS="cc/cpp cc/cparse cc/codgen cc/popt cc/gopt cas ld sld" MAKEARGS="$J") &&
	   (cd $BT/cmd/cc/cpp && PATH=$P:$PATH make install PREFIX=$WEGA_ROOT CC=cc LIBC=/lib/libc.a CRT0MODE=1) &&
	   (cd $BT/cmd/cc/cparse && PATH=$P:$PATH make install PREFIX=$WEGA_ROOT) &&
	   (cd $BT/cmd/cc/codgen && PATH=$P:$PATH make install PREFIX=$WEGA_ROOT) &&
	   (cd $BT/cmd/cc/popt && PATH=$P:$PATH make install PREFIX=$WEGA_ROOT) &&
	   (cd $BT/cmd/cc/gopt && PATH=$P:$PATH make install PREFIX=$WEGA_ROOT SCC=scc SLD=sld LIBC=/lib/slibc.a CRT0MODE=1) &&
	   (cd $BT/cmd/cas && PATH=$P:$PATH make install PREFIX=$WEGA_ROOT) &&
	   (cd $BT/cmd/ld && PATH=$P:$PATH make install PREFIX=$WEGA_ROOT) &&
	   (cd $BT/cmd/sld && PATH=$P:$PATH make install PREFIX=$WEGA_ROOT SCC=scc LIBC=/lib/slibc.a CRT0MODE=1) &&
	   (cd $BT/cmd && PATH=$P:$PATH make -f Make.bin.1 mv CCV1=cc LIBC_V6=/lib/libc.a OLDV7= CRT0MODE=1 CFLAGS="-O -DSHIPPED") &&
	   mkdir -p $WEGA_ROOT/bin && cp $BT/cmd/mv $WEGA_ROOT/bin/mv; then :; else
		echo "release: the pre-stage failed, see $B/boot.log" >&2
		exit 1
	fi > $B/boot.log 2>&1
	sh $REPO/host/tools/oldroot.sh $WEGA_ROOT $B/oldroot || exit 1
	# the second half of the pre-stage: the passes of the first half are not those of WEGA (gopt and cas of make shipped
	# behave as the originals only where these do not read what their frame holds), so the old compilers, made with them,
	# make in build/wega/boottree the libraries and the passes as the release does; they replace those of the first half
	PS="cc/cpp cc/cparse cc/codgen cc/popt cc/gopt cas ld sld"
	if (cd $B/boottree/src && PATH=$P:$PATH make check stage1 lib OLDROOT=$B/oldroot MAKEARGS="$J") &&
	   (cd $BT/lib && PATH=$P:$PATH make install PREFIX=$WEGA_ROOT) &&
	   (cd $B/boottree/src && PATH=$P:$PATH make stage2 OLDROOT=$B/oldroot MAKEARGS="$J") &&
	   (for d in $PS; do (cd $BT/cmd/$d && PATH=$P:$PATH make clean && PATH=$P:$PATH make MAKEARGS="$J" &&
	        PATH=$P:$PATH make install PREFIX=$WEGA_ROOT) || exit 1; done) &&
	   (cd $BT/cmd && rm -f mv mv.o crt0-mv.o crt0-mv.s && PATH=$P:$PATH make -f Make.bin.1 mv) &&
	   cp $BT/cmd/mv $WEGA_ROOT/bin/mv; then :; else
		echo "release: the pre-stage (second half) failed, see $B/boot.log" >&2
		exit 1
	fi >> $B/boot.log 2>&1
	echo "release: the pre-stage in $WEGA_ROOT"
	# the build: the old compilers, the libraries (then over those of the pre-stage), the rest
	if (cd $B/tree/src && PATH=$P:$PATH make check stage1 lib OLDROOT=$B/oldroot MAKEARGS="$J") > $B/make.log 2>&1 &&
	   (cd $B/tree/src/common/lib && PATH=$P:$PATH make install PREFIX=$WEGA_ROOT) >> $B/make.log 2>&1 &&
	   (cd $B/tree/src && PATH=$P:$PATH make stage2 cmds uts OLDROOT=$B/oldroot MAKEARGS="$J") >> $B/make.log 2>&1; then :; else
		echo "release: make failed, see $B/make.log" >&2
		exit 1
	fi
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
mkdir -p $Z/zeus-tape $Z/zeus-disk1 $Z/zeus-disk2
mv $Z/zeus-3.21-install.tap $Z/zeus-tape && mv $Z/zeus-3.21.img $Z/zeus-disk1/zeus-3.21.raw && mv $Z/zeus-3.21.chd $Z/zeus-disk1 &&
mv $Z/zeus-3.21-src.img $Z/zeus-disk2/zeus-3.21-src.raw && mv $Z/zeus-3.21-src.chd $Z/zeus-disk2 || exit 1
echo "release: `grep 'as expected\|checksum of the original' $B/zeus-images.log | tr '\n' ';'` 2 disks of ZEUS"

# 8. the ZIPs
O=$REPO/build/out/release
rm -rf $O
mkdir -p $O
T=`python3 -c "import time; print(time.strftime('%Y%m%d%H%M.%S', time.gmtime(${SOURCE_DATE_EPOCH:-600000000})))"`
for k in floppies:raw floppies:cqm floppies:td0 packages:raw packages:cqm packages:td0 start:raw start:cqm start:td0 disk1:raw disk1:chd disk2:raw disk2:chd; do
	e=${k#*:} k=${k%%:*}
	(cd $B/images/$k && TZ=UTC touch -t $T *.$e && TZ=UTC zip -q -X $O/wega321-$k-$e.zip `ls *.$e | LC_ALL=C sort`) || exit 1	# C: the same order on every host
done
for k in tape:tap: disk1:raw:-raw disk1:chd:-chd disk2:raw:-raw disk2:chd:-chd; do
	n=${k##*:} k=${k%:*} e=${k#*:} k=${k%%:*}
	(cd $Z/zeus-$k && TZ=UTC touch -t $T *.$e && TZ=UTC zip -q -X $O/zeus321-$k$n.zip *.$e) || exit 1
done
echo "release: `ls $O | wc -l | tr -d ' '` ZIPs in $O"
# the checksums of the ZIPs (for the release on GitHub)
(cd $O && if command -v sha256sum >/dev/null 2>&1; then sha256sum *.zip; else shasum -a 256 *.zip; fi > SHA256SUMS) || exit 1
echo "release: $O/SHA256SUMS"
