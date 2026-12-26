#!/bin/sh
# run.sh zeus|wega DIR: the TCP/IP of the kernel as a program under the emulator (stack.c). DIR is a built src/VARIANT/uts/inet
# with its objects. Exit status 0: every test passed. The tools of ZEUS 3.21 build and run it for both systems.
here=$(cd "$(dirname "$0")" && pwd)
REPO=$(cd "$here/../../.." && pwd)
. "$REPO/host/tools/paths.sh"
v=$1; src=$REPO/src; obj=$(cd "$2" && pwd) || exit 2
w=$(mktemp -d "${TMPDIR:-/tmp}/netstack.XXXXXX") || exit 2
trap 'rm -rf "$w"' EXIT
cp "$here/stack.c" "$w"; cd "$w" || exit 2
for f in netproc netinet netsock netmbuf ttynet; do cp "$obj/$f.o" . || exit 2; done
# the headers below the working directory: the guest sees nothing else
mkdir h; cp -r "$src/$v/head" h/v; cp -r "$src/common/head" h/c
z() { timeout 60 "$EMU" -r "$ZEUS_ROOT" "$@"; }
z /bin/scc -O -c -DINET -DSEG -Ih/v -Ih/c stack.c || exit 2
z /bin/sld -X -i -e start -Mt16 + netinet.o + -Mt17 + netmbuf.o netsock.o + -Mb19 + netmbuf.o + -o stack \
	/lib/scrt0.o stack.o netproc.o netinet.o netsock.o netmbuf.o ttynet.o /lib/slibc.a 2>&1 | grep -v 'redefined in archive'
[ -f stack ] || exit 2
python3 "$here/reorder.py" stack
Z8K_SYSMODE=1; export Z8K_SYSMODE
z ./stack
