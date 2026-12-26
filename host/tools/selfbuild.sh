#!/bin/sh
# selfbuild.sh: the build of src with nothing but the sources of the repository (increments 180, 265), for checkall.sh and release.sh. No tool, library or
# file of tmp/wega31_root, tmp/zeus321_root or tmp/zeus321update_root: the tools of the system are those of 3.21, the C99 tools of host/ (hbin.sh); under the emulator run only the
# old compilers, made from old/ in stage1, and what a Makefile starts itself.
#
#   selfbuild.sh tools DIR TREE EMU          TREE: a copy of src, old and host in which nothing is built yet (host/PLZ is added when it is empty). Makes
#                                            DIR/hbin   the C99 tools under the names of WEGA (made in TREE/host)
#                                            DIR/bin    the old compilers under the emulator (wbin.sh)
#                                            DIR/boot   the root the tools read: the headers, libraries and start-up files of src, made by the C99 tools
#                                                       as make shipinstall makes them, and the few programs and tables a build starts or reads
#                                                       (mv: the old drivers; cat: adventure; yaccpar; the tables of nroff and troff: the macros they pack)
#                                            DIR/oldroot  the root of the old compilers (oldroot.sh: links to DIR/boot)
#   selfbuild.sh shiproot DIR NEW TREE FLAG  NEW: a copy of DIR/boot with the libraries of TREE made by make shipinstall with VDEF=FLAG; NEW.bin: its wbin
#   selfbuild.sh run DIR COMMAND [ARG ...]   COMMAND with the environment of the build (PATH, RUN, WEGA_ROOT)
#   selfbuild.sh lib DIR TREE [MAKEARG ...]  make lib of src, then its libraries over those of DIR/boot
# Environment: MAKEJOBS (default -jNPROC). Output: the output of the makes.
HERE=`cd "\`dirname "$0"\`" && pwd`
REPO=`cd $HERE/../.. && pwd`
NPROC=`nproc 2>/dev/null || sysctl -n hw.ncpu`
J=${MAKEJOBS:--j$NPROC}
what=$1
B=`mkdir -p "$2" && cd "$2" && pwd -P` || exit 1
shift 2
# nothing of the originals: whoever calls may have them in the environment
unset WEGA ZEUS_ROOT ZEUS321_ROOT OLDROOT Z8K_OVERLAY
WEGA_ROOT=$B/boot
RUN=hrun	# hbin.sh: cpp, lint1, cp and the generators of the host, the rest by wrun
export WEGA_ROOT RUN

case $what in
run)
	PATH=$B/hbin:$B/bin:$PATH
	export PATH
	exec "$@" ;;

lib)
	t=`cd "$1" && pwd -P`; shift
	PATH=$B/hbin:$B/bin:$PATH
	export PATH
	(cd $t/src && make lib OLDROOT=$B/oldroot MAKEARGS="$J" "$@") || exit 1
	(cd $t/src/common/lib && make install PREFIX=$WEGA_ROOT "$@") ;;

shiproot)
	new=$1 t=`cd "$2" && pwd -P` flag=$3
	rm -rf $new $new.bin && cp -a $B/boot $new || exit 1
	WEGA_ROOT=`cd $new && pwd -P`
	sh $HERE/wbin.sh $new.bin $WEGA_ROOT $B/oldroot ${EMU:-$REPO/host/z8k-emu/z8k-emu} || exit 1
	PATH=$B/hbin:$new.bin:$PATH
	export PATH
	cd $t/src/common/lib && make shipinstall PREFIX=$WEGA_ROOT VDEF=$flag MAKEARGS="$J" ;;

tools)
	T=`cd "$1" && pwd -P`; EMU=$2
	rm -rf $B/hbin $B/bin $B/boot $B/boottree $B/oldroot
	mkdir -p $B/boot/usr/lib $B/boot/bin $B/boot/tmp $B/boot/usr/tmp $B/boottree || exit 1
	# the submodule PLZ: the commit the repository pins, not its working tree
	if [ ! -f $T/host/PLZ/Makefile ]; then
		c=`cd $REPO && git ls-tree HEAD host/PLZ | awk '{print $3}'`
		mkdir -p $T/host/PLZ && (cd $REPO/host/PLZ && git archive --format=tar $c) | (cd $T/host/PLZ && tar xf -)
		[ -f $T/host/PLZ/Makefile ] || { echo "selfbuild: host/PLZ: no files of $c (git submodule update host/PLZ)" >&2; exit 1; }
	fi
	cp -a $T/src $T/old $B/boottree || exit 1	# its objects must not stand in the tree of the build
	make -C $T/host plz && make -C $T/host all || { echo "selfbuild: the host tools" >&2; exit 1; }
	sh $T/host/release/hbin.sh $B/hbin && sh $HERE/wbin.sh $B/bin $WEGA_ROOT $B/oldroot $EMU || exit 1
	PATH=$B/hbin:$B/bin:$PATH
	export PATH
	unset WBIN_LOG	# the log of the build (wlog.py; the tools above write it) holds the build itself, not its root
	C=$B/boottree/src/common
	(cd $C/head && make install PREFIX=$WEGA_ROOT) && (cd $B/boottree/src/wega/head && make install PREFIX=$WEGA_ROOT) &&
	(cd $C/lib && make shipinstall PREFIX=$WEGA_ROOT MAKEARGS="$J" SHIPNET=) &&	# (the network's library: no tool needs it)
	cp $C/cmd/yacc/yaccpar $WEGA_ROOT/usr/lib/yaccpar &&
	(cd $C/cmd && make shipped SHIPT=mv PARTS=bin.1 SUBDIRS= VDEF=-DWEGA MAKEARGS="$J" &&
	              make shipped SHIPT=cat PARTS=bin.1 SUBDIRS= VDEF=-DWEGA MAKEARGS="$J" && cp mv cat $WEGA_ROOT/bin) &&
	(cd $C/cmd/text/roff.d && make suftab CCS=cc SHIP=-DSHIPPED && cp suftab $WEGA_ROOT/usr/lib/suftab) &&
	(cd $C/cmd/text/roff.d/terms.d && make install PREFIX=$WEGA_ROOT CC=cc SHIP=-DSHIPPED) &&
	(cd $C/cmd/text/roff.d/fonts.d && make install PREFIX=$WEGA_ROOT CC=cc LD=ld) &&
	sh $HERE/oldroot.sh $WEGA_ROOT $B/oldroot ||
		{ echo "selfbuild: the root of the build ($B/boot)" >&2; exit 1; } ;;

*)	sed -n 2,20p "$0" >&2; exit 2 ;;
esac
