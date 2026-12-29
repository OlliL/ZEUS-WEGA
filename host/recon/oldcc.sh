#!/bin/sh
# oldcc.sh: the switch matrix of the old compilers (old/OLDCC.md): which switch of which version still has a witness among the
# modules of the tree, and which version still has users. (The measuring loop of the compiler work, model, bench, build,
# lines, findings and their tools d12model, witness, oldvar, poptrace, poptveto, went away in increment 210: the old passes
# are done, owner 2026-12-22.)
#
#   oldcc.sh matrix log                  the build the matrix measures: checkall.sh -b with the build log of wlog.py, in MATRIX_LOG
#                                        (default: paths.sh)
#   oldcc.sh matrix [-j N] [VERSION ...] each switch of each version (ccv1j, sccvc ...; default all) taken out alone, every module
#                                        of the version measured: old/OLDCC_SWITCHES_VERSION.md (host/recon/matrixrun.py)
#   oldcc.sh matrix check                no measurement: versions, switches and modules of the sources against those tables
#
# Environment (defaults as in host/tools/paths.sh): WEGA_ROOT, OLDROOT (the tree of the old compilers, `make -C host oldroot`),
# MATRIX_LOG.
HERE=`cd \`dirname $0\` && pwd`
REPO=`cd $HERE/../.. && pwd`
. $REPO/host/tools/hostenv.sh
. $REPO/host/tools/paths.sh
mkdir -p $RECON_TMP
# the tools of WEGA and the emulator with the guest environment of this host (wbin.sh, guestenv.sh), as in checkall.sh and host/Makefile
sh $REPO/host/tools/wbin.sh $RECON_TMP/wbin $WEGA_ROOT $OLDROOT $EMU || exit 1
EMU=$RECON_TMP/wbin/emu
export RECON_TMP WEGA_ROOT EMU

case "$1" in
matrix)
	shift
	# macOS: the store on the case-sensitive volume, with a short path
	# and the temporary directories (the guest /tmp is one of them: case-sensitive, or cc.N.s and cc.N.S clash)
	if [ "`uname -s`" = Darwin ]; then
		MV=`sh $REPO/host/tools/macvol.sh` || exit 1
		[ -z "$MATRIX_STORE" ] && export MATRIX_STORE=$MV/matrix
		mkdir -p $MV/mxtmp && export TMPDIR=$MV/mxtmp
	fi
	case "$1" in
	log)
		rm -rf $MATRIX_LOG && mkdir -p $MATRIX_LOG || exit 1
		WEGA=$WEGA_ROOT CHECK_NAME=mx WBIN_LOG=$MATRIX_LOG/build.log WBIN_STORE=$MATRIX_LOG/store \
			sh $REPO/host/tools/checkall.sh -b > $MATRIX_LOG/checkall.out 2>&1 || { tail -3 $MATRIX_LOG/checkall.out; exit 1; }
		if [ "`uname -s`" = Darwin ]; then CT=`sh $REPO/host/tools/macvol.sh scratch mx`/c; else CT=$WORK/wega_check.mx; fi
		ln -sfn $CT/install $MATRIX_LOG/install
		tail -1 $MATRIX_LOG/checkall.out
		;;
	check)
		if [ -f $MATRIX_LOG/build.log ]; then
			exec python3 $REPO/host/recon/matrixrun.py check --log $MATRIX_LOG
		fi
		exec python3 $REPO/host/recon/matrixrun.py check
		;;
	*)
		# the old compilers of the build that is measured (beside its install tree), not those of tmp/oldroot
		unset OLDROOT
		exec python3 $REPO/host/recon/matrixrun.py run --log $MATRIX_LOG "$@"
		;;
	esac
	;;
*)
	sed -n '2,14p' $0
	exit 1
	;;
esac
