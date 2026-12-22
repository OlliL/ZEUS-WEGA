#!/bin/sh
# cas_old.sh ARGS...: the old cas of the old compilers (old/cas, installed by make oldroot as lib/old/cas of OLDROOT), run by
# the emulator: what the host build casold was before increment 178 (the recon tools take it as CAS).
REPO=`cd "\`dirname "$0"\`/../.." && pwd`
. "$REPO/host/tools/paths.sh"
exec "$EMU" -r "$OLDROOT" /lib/old/cas "$@"
