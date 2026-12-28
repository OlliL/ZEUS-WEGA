#!/bin/sh
# makes the test files of the corpora once, with the native tools of 3.3 below ROOT: out/ns, out/seg (objects, libraries, programs),
# out/trees (the directories of the corpora of size, nm, ld ...: mktrees.py); out/etc, man, manpages, prog, adb are copies of the sources
# usage: make.sh ROOT
cd "`dirname "$0"`" || exit 1
R=$1; E=$PWD/../../host/z8k-emu/z8k-emu; M=$PWD/md; mkdir -p md; echo 'time 600000000' > md/machine; echo 'user 0 0' >> md/machine
run() { Z8K_MACHINE=$M TZ=MET-1MES timeout 60 $E -r $R "$@" || { echo "failed: $*" 1>&2; exit 1; }; }
ORDER="callex cuexit getenv getopt perror printf doprnt puts flsbuf data malloc qsort abs atoi ctype_ index toupper strcat strcmp strcpy strlen environ kill SIG read write open close getpid exit cerror"
one() {	# $1: ns or seg
	if test $1 = ns; then CC=/bin/cc LIB=libc.a D=; else CC=/bin/scc LIB=slibc.a D=-DSEG; fi
	rm -rf out/$1 w.$1; mkdir -p out/$1 w.$1; cd w.$1 || exit 1
	cp ../lib/*.c ../lib/*.h ../lib/$1/*.s ../prog/*.[ch] ../adb/*.c . 2>/dev/null
	for f in *.c; do test $f = mkcore.c || test $1$f = segsig.c || run $CC -c -O $D $f; done
	for f in *.s; do run /bin/as -u -o `basename $f .s`.o $f; done
		test $1 = ns && sig=signal || sig=
	o=; for m in `echo $ORDER | sed "s/SIG/$sig/"`; do o="$o $m.o"; done
	touch -d @600000000 *.o; run /bin/ar rc $LIB $o
	if test $1 = ns; then
		run /bin/as -u -o tiny.o ../prog/tiny.s; run /bin/ld -s -e start -o tiny tiny.o
		for f in ../prof/*.s; do run /bin/as -u -o `basename $f .s`.o $f; done
		run /bin/cc -c -O ../prof/mon.c; run /bin/cc -c -p -O ptest.c
		link() { p=$1; shift; run /bin/ld -X -e start "$@" -o $p; }
		link hello crt0.o hello.o libc.a; link eco -s crt0.o eco.o libc.a; link calc crt0.o calc.o calc2.o libc.a
		link calci -i crt0.o calc.o calc2.o libc.a; link calcs -s -i crt0.o calc.o calc2.o libc.a
		link words -s crt0.o words.o libc.a; link wordsi -s -i crt0.o words.o libc.a
		link ptest pcrt0.o ptest.o mcount.o mon.o libc.a; run ./ptest; mv mon.out ptest.mon
		link fac crt0.o fac.o libc.a; link sig crt0.o sig.o libc.a; link tab crt0.o tab.o libc.a; link tabi -i crt0.o tab.o libc.a
		run /bin/as -u -f -o insns.o ../adb/insn_ns.s
		run /bin/scc -o mkcore mkcore.c; run ./mkcore core 0 8 e707; run ./mkcore corei 0 8 e711; 		x="core corei fac sig tab tabi hello eco calc calci calcs words wordsi ptest ptest.mon tiny"
	else
		link() { p=$1; shift; run /bin/sld -X -e start -z "$@" -o $p; }
		link hello crt0.o hello.o slibc.a; link eco -s crt0.o eco.o slibc.a; link calc crt0.o calc.o calc2.o slibc.a
		link calci -i crt0.o calc.o calc2.o slibc.a; link calcs -s -i -Md5 -Mb7 crt0.o calc.o calc2.o slibc.a; link calcm -M3 -Md5 crt0.o calc.o calc2.o slibc.a
		link fac crt0.o fac.o slibc.a; link tab crt0.o tab.o slibc.a; link tabi -i crt0.o tab.o slibc.a
		run /bin/as -u -f -o insns.o ../adb/insn_sl.s
		run /bin/scc -o mkcore mkcore.c; run ./mkcore cores 4 4 e607
		x="cores fac tab tabi hello eco calc calci calcs calcm"
	fi
	cp *.o $LIB $x ../out/$1/
	cd ..
}
(one ns) & a=$!; (one seg) & b=$!; wait $a && wait $b || exit 1
for d in etc man manpages prog; do rm -rf out/$d; mkdir -p out/$d; cp -r $d/. out/$d/; done
cp adb/fac.c adb/sig.c adb/tab.c out/prog/; rm -f out/prog/tiny.s; mkdir -p out/adb; cp adb/mkcore.c out/adb/
rm -rf out/trees; python3 mktrees.py $R out/trees || exit 1
