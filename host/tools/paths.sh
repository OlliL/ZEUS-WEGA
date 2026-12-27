# paths.sh: the single point of truth for the paths of the system, on Linux and on macOS. Nothing else spells a path of this
# machine (no /home/NAME, no /tmp/...): every script takes them from here (paths.py for Python).
#
#   REPO=/path/of/the/repository; . $REPO/host/tools/paths.sh      sets and exports the variables below (REPO: the caller knows it)
#   PATHS_MODE=print sh paths.sh                          NAME=VALUE, one per line (host/tools/paths.py reads that)
#
# Every variable can be set in the environment before; that value wins.
#   REPO         the top of the repository; tmp/ in it (not in git, a directory or a symbolic link) holds the originals and the scratch
#   WEGA_ROOT    the WEGA 3.1 file tree (ROOT of z8k-emu -r); $WEGA is taken too. macOS: the complete copy on the case-sensitive
#                volume once host/tools/wegaroot.sh has made it (the checkout lacks getty/GETTY, init/INIT)
#   ZEUS_ROOT    the file tree of ZEUS 3.21 with its update installed (the reference of checkall; made by host/tools/zeusupdate.py, increment 280);
#                macOS: its complete copy on the volume (host/tools/wegaroot.sh zeus), as WEGA_ROOT
#   ZEUS321_ROOT the file tree of ZEUS 3.21 as its installation tape has it (increment 207)
#   OLDROOT      the tree of the old compilers (make -C host oldroot)
#   WBIN         the tools of the build for the PATH of make (make -C host wbin: selfbuild.sh; they read WEGA_ROOT=tmp/self/boot.wega)
#   EMU          the emulator
#   WORK         where large scratch data goes: Linux /tmp, macOS the case-sensitive volume (host/tools/macvol.sh, mounted here)
#   RECON_TMP    scratch of the recon tools
#   MATRIX_LOG   the build log of the matrix (host/recon/oldcc.sh matrix log)
#   SYS3SRC, SYS3LIBC   usr/src/cmd and usr/src/lib/libc of the System III tree
#   UNIX_ARCHIVE the unix-history-archive (all UNIX releases; sources System III and Plexus do not have)
#   MAME_ROMS8   the ROMs of the P8000 for MAME
#   MAME_S8000   the S8000 for MAME: roms/, s8000.cfg (the jumper for segmented programs), build/*.chd (disks with ZEUS 3.21); github.com/tpaxia/Zilog_S8000
#   MAME_BIN     the MAME with the P8000 machines; CHDMAN its chdman (default: the one beside MAME_BIN, else the PATH's)
#   MAME_ZEUS    the MAME of the S8000 with the cartridge tape (branch s8000-development; host/mame/README.md); its ROMs in roms/ beside it
#   DSKCONV      dskconv of libdsk >= 1.5.22 (.cqm, .td0)
if [ -z "$REPO" ]; then
	REPO=`cd "\`dirname "$0"\`/../.." && pwd`
fi
_pu=`uname -s`
if [ "$_pu" = Darwin ]; then
	_pm=${WEGA_VOL_MNT:-/private/tmp/wega_cs}
	mount | grep -q " on $_pm (" || sh "$REPO/host/tools/macvol.sh" > /dev/null
	[ -n "$WORK" ] || WORK=$_pm
	[ -n "$RECON_TMP" ] || RECON_TMP=$WORK/recon
else
	[ -n "$WORK" ] || WORK=${TMPDIR:-/tmp}
	[ -n "$RECON_TMP" ] || RECON_TMP=$REPO/tmp/tmp
fi
if [ -z "$WEGA_ROOT" ]; then
	WEGA_ROOT=${WEGA:-$REPO/tmp/wega31_root}
	[ "$_pu" != Darwin ] || WEGA_ROOT=`WEGA_ROOT=$WEGA_ROOT sh "$REPO/host/tools/wegaroot.sh"`
fi
if [ -z "$ZEUS_ROOT" ]; then
	ZEUS_ROOT=$REPO/tmp/zeus321update_root
	[ "$_pu" != Darwin ] || ZEUS_ROOT=`ZEUS_ROOT=$ZEUS_ROOT sh "$REPO/host/tools/wegaroot.sh" zeus`
fi
[ -n "$ZEUS321_ROOT" ] || ZEUS321_ROOT=$REPO/tmp/zeus321_root
[ -n "$OLDROOT" ] || OLDROOT=$REPO/tmp/self/oldroot
[ -n "$WBIN" ] || WBIN=$REPO/tmp/self/hbin
[ -n "$EMU" ] || EMU=$REPO/host/z8k-emu/z8k-emu
[ -n "$MATRIX_LOG" ] || MATRIX_LOG=$WORK/wega_matrix_log
[ -n "$SYS3SRC" ] || SYS3SRC=$REPO/tmp/sys3/usr/src/cmd
[ -n "$SYS3LIBC" ] || SYS3LIBC=$REPO/tmp/sys3/usr/src/lib/libc
[ -n "$UNIX_ARCHIVE" ] || UNIX_ARCHIVE=$HOME/git/unix-history-archive
[ -n "$MAME_ROMS8" ] || MAME_ROMS8=$HOME/Downloads/P8000/mame/roms
[ -n "$MAME_S8000" ] || MAME_S8000=/mnt/share/git/Zilog_S8000
[ -n "$MAME_BIN" ] || MAME_BIN=/mnt/share/git/mame/mame
[ -n "$MAME_ZEUS" ] || MAME_ZEUS=$HOME/git/mame/s8000
if [ -z "$CHDMAN" ]; then
	CHDMAN=`dirname "$MAME_BIN"`/chdman
	[ -x "$CHDMAN" ] || CHDMAN=chdman
fi
[ -n "$DSKCONV" ] || DSKCONV=dskconv
export REPO WEGA_ROOT ZEUS_ROOT ZEUS321_ROOT OLDROOT WBIN EMU WORK RECON_TMP MATRIX_LOG SYS3SRC SYS3LIBC UNIX_ARCHIVE MAME_ROMS8 MAME_S8000 MAME_BIN MAME_ZEUS CHDMAN DSKCONV
unset _pu _pm
case "${PATHS_MODE-}" in
print)
	for _n in REPO WEGA_ROOT ZEUS_ROOT ZEUS321_ROOT OLDROOT WBIN EMU WORK RECON_TMP MATRIX_LOG SYS3SRC SYS3LIBC UNIX_ARCHIVE MAME_ROMS8 MAME_S8000 MAME_BIN MAME_ZEUS CHDMAN DSKCONV; do
		eval "echo $_n=\$$_n"
	done ;;
esac
