# paths.sh: the single point of truth for the paths of the system, on Linux and on macOS. Nothing else spells a path of this
# machine (no /home/NAME, no /tmp/...): every script takes them from here (paths.py for Python).
#
#   REPO=/path/of/the/repository; . $REPO/host/tools/paths.sh      sets and exports the variables below (REPO: the caller knows it)
#   PATHS_MODE=print sh paths.sh                          NAME=VALUE, one per line (host/tools/paths.py reads that)
#   PATHS_MODE=conf sh paths.sh                           writes host/cc/cc.conf, scc.conf and ld.conf (local files, not in git)
#
# Every variable can be set in the environment before; that value wins.
#   REPO         the top of the repository; tmp/ in it (not in git, a directory or a symbolic link) holds the originals and the scratch
#   WEGA_ROOT    the WEGA 3.1 file tree (ROOT of z8k-emu -r); $WEGA is taken too. macOS: the complete copy on the case-sensitive
#                volume once host/tools/wegaroot.sh has made it (the checkout lacks getty/GETTY, init/INIT)
#   OLDROOT      the tree of the old compilers (make -C host oldroot)
#   WBIN         the tools of WEGA under the emulator for the PATH of make (host/tools/wbin.sh)
#   EMU          the emulator
#   WORK         where large scratch data goes: Linux /tmp, macOS the case-sensitive volume (host/tools/macvol.sh, mounted here)
#   RECON_TMP    scratch of the recon tools
#   MATRIX_LOG   the build log of the matrix (host/recon/oldcc.sh matrix log)
#   SYS3SRC, SYS3LIBC   usr/src/cmd and usr/src/lib/libc of the System III tree
#   UNIX_ARCHIVE the unix-history-archive (all UNIX releases; library sources where System III has none)
#   MAME_ROMS8   the ROMs of the P8000 for MAME
#   MAME_BIN     the MAME with the P8000 machines; CHDMAN its chdman (default: the one beside MAME_BIN, else the PATH's)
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
[ -n "$OLDROOT" ] || OLDROOT=$REPO/tmp/oldroot
[ -n "$WBIN" ] || WBIN=$REPO/tmp/wbin
[ -n "$EMU" ] || EMU=$REPO/host/z8k-emu/z8k-emu
[ -n "$MATRIX_LOG" ] || MATRIX_LOG=$WORK/wega_matrix_log
[ -n "$SYS3SRC" ] || SYS3SRC=$REPO/tmp/sys3/usr/src/cmd
[ -n "$SYS3LIBC" ] || SYS3LIBC=$REPO/tmp/sys3/usr/src/lib/libc
[ -n "$UNIX_ARCHIVE" ] || UNIX_ARCHIVE=$HOME/git/unix-history-archive
[ -n "$MAME_ROMS8" ] || MAME_ROMS8=$HOME/Downloads/P8000/mame/roms
[ -n "$MAME_BIN" ] || MAME_BIN=/mnt/share/git/mame/mame
if [ -z "$CHDMAN" ]; then
	CHDMAN=`dirname "$MAME_BIN"`/chdman
	[ -x "$CHDMAN" ] || CHDMAN=chdman
fi
[ -n "$DSKCONV" ] || DSKCONV=dskconv
export REPO WEGA_ROOT OLDROOT WBIN EMU WORK RECON_TMP MATRIX_LOG SYS3SRC SYS3LIBC UNIX_ARCHIVE MAME_ROMS8 MAME_BIN CHDMAN DSKCONV
unset _pu _pm
case "${PATHS_MODE-}" in
print)
	for _n in REPO WEGA_ROOT OLDROOT WBIN EMU WORK RECON_TMP MATRIX_LOG SYS3SRC SYS3LIBC UNIX_ARCHIVE MAME_ROMS8 MAME_BIN CHDMAN DSKCONV; do
		eval "echo $_n=\$$_n"
	done ;;
conf)
	# the local config files of the host tools, from the .example files (the passes of the host as the owner uses them)
	sed -e "s|/path/to/WEGA|$REPO|g" -e "s|/path/to/wega31_root|$WEGA_ROOT|g" \
		-e "s|^popt *=.*|popt   = $REPO/host/popt/popt|" -e "s|^cas *=.*|cas    = $REPO/host/cas/cas|" \
		-e "s|^ld *=.*|ld     = $REPO/host/ld/ld|" "$REPO/host/cc/cc.conf.example" > "$REPO/host/cc/cc.conf"
	sed -e "s|/path/to/WEGA|$REPO|g" -e "s|/path/to/wega31_root|$WEGA_ROOT|g" "$REPO/host/cc/scc.conf.example" > "$REPO/host/cc/scc.conf"
	sed -e "s|/path/to/wega31_root|$WEGA_ROOT|g" "$REPO/host/ld/ld.conf.example" > "$REPO/host/ld/ld.conf" ;;
esac
