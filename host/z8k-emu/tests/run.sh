#!/bin/sh
# run.sh EMU WEGA_ROOT [ZEUS_ROOT]: the own tests of z8k-emu (tests/*.c: built with cc and scc under the emulator, the output
# compared with tests/NAME.out; those with a NAME.zeus.out also with the tools and the root of ZEUS); exit status 0 when all hold. Called by tools/checkall.sh.
set -u
EMU=$1; WROOT=$2; ZROOT=${3:-}
HERE=$(cd "$(dirname "$0")" && pwd)
W=$(mktemp -d "${TMPDIR:-/tmp}/emutest.XXXXXX")
trap 'rm -rf "$W"' EXIT
ALL=$W
# four at a time, each in a directory of its own; TESTS="NAME ...": only these
one()	# one NAME EXT: the test on the root ROOT, against NAME.EXT
{
	n=$1; t=$HERE/$n.c; want=$HERE/$n.$2 fail=0 W=$ALL/$n.$2
	mkdir "$W"
	cp "$t" "$W/$n.c"
	args=; [ -f "$HERE/$n.args" ] && args=$(cat "$HERE/$n.args")	# options of the emulator for the run (NAME.args)
	envs=; [ -f "$HERE/$n.env" ] && envs=$(sed "s#@W#$W#g" "$HERE/$n.env")	# variables of the host for the run (NAME.env; @W the work directory, its ov: an empty directory)
	in=/dev/null; [ -f "$HERE/$n.in" ] && in=$HERE/$n.in	# NAME.in: the standard input
	# NAME.machine: the description of the machine of the run (z8k-emu Z8K_MACHINE, run.c), a new run directory per run
	[ -f "$HERE/$n.machine" ] && envs="$envs Z8K_MACHINE=$W/machine"
	for cc in cc scc; do
		( cd "$W" && rm -rf machine ov && mkdir ov && rm -f a.out && "$EMU" -r "$ROOT" /bin/$cc -o a.out "$n.c" > cc.log 2>&1 &&
		  { [ ! -f "$HERE/$n.machine" ] || { mkdir -p machine/pids && cp "$HERE/$n.machine" machine/machine &&
		    for f in $(sed -n "s/^tape [a-z0-9]* \([^ ]*\).*/\1/p" machine/machine); do : > machine/$f; done; }; } &&	# (the tapes: blank ones)
		  timeout 60 env $envs "$EMU" -r "$ROOT" $args ./a.out < "$in" > "$n.$cc" 2>&1 )
		if cmp -s "$W/$n.$cc" "$want"; then echo "ok   $n ($cc${ZTAG})"; else echo "FAIL $n ($cc${ZTAG})"; diff "$want" "$W/$n.$cc"; head -5 "$W/cc.log"; fail=1; fi
	done
	[ $fail = 0 ] || : > "$ALL/failed"
}
k=0
start()	# start NAME EXT
{
	case " ${TESTS:-$1} " in *" $1 "*) ;; *) return;; esac
	one "$1" "$2" > "$ALL/$1.$2.log" 2>&1 &
	k=$((k + 1)); [ $((k % 4)) = 0 ] && wait
}

ROOT=$WROOT ZTAG=
for t in "$HERE"/*.c; do [ -f "${t%.c}.out" ] && start "$(basename "$t" .c)" out; done	# (without a NAME.out: a test for ZEUS only)
wait
if [ -n "$ZROOT" ]; then
	ROOT=$ZROOT ZTAG=", ZEUS"
	for t in "$HERE"/*.zeus.out; do start "$(basename "$t" .zeus.out)" zeus.out; done
	wait
fi
cat "$ALL"/*.log
fail=0; [ -f "$ALL/failed" ] && fail=1

# Z8K_COVER (cover.c): a process that ends leaves its record, one ended by SIGKILL the file of its map
cd "$W" || exit 1
Z8K_COVER=$W/cov "$EMU" -r "$WROOT" /bin/sh -c '/bin/sleep 30 & /bin/kill -9 $!; wait; /bin/echo x' > cover.log 2>&1
if grep -q '^/bin/echo ' cov && [ "$(cat cov.live.* 2>/dev/null | tr '\0' '\n' | grep -c '^/bin/s')" = 1 ] && [ "$(ls cov.live.* | wc -l)" = 1 ]; then
	echo "ok   cover"
else echo "FAIL cover"; ls -l cov*; fail=1; fi
exit $fail
