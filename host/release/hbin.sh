#!/bin/sh
# hbin.sh DIR: the C99 tools of host/ under the names of the WEGA tools, for the PATH of make in front of wbin.sh (increment
# 180, step 4): cc, scc, ld, sld, gld, cas, ar, ranlib, strip, size, yacc, lex, as, plz, plzsys, plzcg, uimage as symbolic links, chkout, hrun (the $(RUN) of the Makefiles), sh the sh of the host (a driver finds its passes next to its
# executable). The files of the system they read (crt0, libc, the headers, the libraries of -l and of absolute names) lie
# below $WEGA_ROOT, which the caller sets. Built first: make -C host all. What has no C99 tool yet stays with wbin.sh.
set -e
[ $# -eq 1 ] || { echo "usage: $0 DIR" >&2; exit 2; }
H=`cd "\`dirname "$0"\`/.." && pwd`
mkdir -p "$1"
# put FILE NAME: a link, or with WBIN_LOG set a script that writes each call to that log (host/tools/wlog.py), as those of wbin.sh
put() {
	if [ -z "$WBIN_LOG" ]; then
		ln -sf $1 "$2"
	else
		rm -f "$2"
		printf '#!/bin/sh\nexec ${WBIN_LOG:+python3 %s/tools/wlog.py %s 1} %s "$@"\n' $H `basename $2` $1 > "$2"
		chmod +x "$2"
	fi
}
# ar: a member gets a fixed date, owner and mode (AR_TIME of host/ar; else LIB1, LIB2, BOOTLIB, libc.a, slibc.a of WEGA differ from build to build)
[ -x $H/ar/ar ] || { echo "hbin.sh: $H/ar/ar is missing (make -C host all)" >&2; exit 1; }
printf '#!/bin/sh\nAR_TIME=${AR_TIME:-${SOURCE_DATE_EPOCH:-600000000}}; export AR_TIME\nexec ${WBIN_LOG:+python3 %s/tools/wlog.py ar 1} %s "$@"\n' $H $H/ar/ar > "$1/ar"
chmod +x "$1/ar"
for t in cc/cc cc/scc ld/ld ld/sld ld/gld cas/cas binutils/ranlib binutils/strip binutils/size yacc/yacc lex/lex; do
	[ -x $H/$t ] || { echo "hbin.sh: $H/$t is missing (make -C host all)" >&2; exit 1; }
	put $H/$t "$1/`basename $t`"
done
# vw (ccvw, sccvw, casvw, ldvw, sldvw: the tool chain of WEGA 3.1) stays with wbin.sh: the host ports follow ZEUS 3.21 since increment 210
# the PLZ tools: the driver plz and uimage of plzdriver/, the assembler and PLZ/SYS of the submodule PLZ under the names of WEGA
for t in plzdriver/plz:plz plzdriver/uimage:uimage PLZ/z8000/plzasm/plzasmz8000:as PLZ/sys/plzsys:plzsys PLZ/z8000/plzcg/plzcgz8000:plzcg; do
	[ -x $H/${t%%:*} ] || { echo "hbin.sh: $H/${t%%:*} is missing (make -C host all)" >&2; exit 1; }
	put $H/${t%%:*} "$1/${t#*:}"
done
# chkout: with the clock and the zone of wbin.sh (the machine's time 605545021, CHKOUT_TIME another one; no TZ in the
# guest: EST of the libc of WEGA)
[ -x $H/chkout/chkout ] || { echo "hbin.sh: $H/chkout/chkout is missing (make -C host all)" >&2; exit 1; }
printf '#!/bin/sh\nunset TZ\nCHKOUT_TIME=${CHKOUT_TIME:-605545021} exec %s "$@"\n' $H/chkout/chkout > "$1/chkout"
chmod +x "$1/chkout"
# hrun PROGRAM [ARG ...]: the $(RUN) of the Makefiles (a program of the WEGA system that a Makefile runs itself) on the host
# tools: /lib/cpp the cpp of host/cc/cpp, /usr/lib/lint1 the lint1 of host/lint1, /bin/cp the cp of the host with the
# absolute names of WEGA below $WEGA_ROOT (cp /lib/crt0.o NAME); ./NAME a program of the build of host/gen (the generators,
# gen/Makefile: proc, spellin, symcut, mkstr, xstr, ovsplit, mtab, mign, suftabmake, bldtab, maketerms, fsepar); every other
# program by wrun (wbin.sh: under the emulator)
for t in cc/cpp/cpp lint1/lint1 gen/proc gen/spellin gen/symcut gen/mkstr gen/xstr gen/ovsplit gen/mtab gen/mign gen/suftabmake gen/bldtab gen/maketerms gen/fsepar; do
	[ -x $H/$t ] || { echo "hbin.sh: $H/$t is missing (make -C host all)" >&2; exit 1; }
done
cat > "$1/hrun" <<EOF2
#!/bin/sh
p=\$1
shift
case \$p in
/lib/cpp)	exec $H/cc/cpp/cpp "\$@" ;;
/usr/lib/lint1)	exec $H/lint1/lint1 "\$@" ;;
./proc|./spellin|./symcut|./mkstr|./xstr|./ovsplit|./mtab|./mign|./suftabmake|./bldtab|./maketerms|./fsepar)
	exec $H/gen/\${p#./} "\$@" ;;
/bin/cp)
	for a in "\$@"; do
		case \$a in
		/*) [ -e "\$WEGA_ROOT\$a" ] && a=\$WEGA_ROOT\$a ;;
		esac
		set -- "\$@" "\$a"
		shift
	done
	exec cp "\$@" ;;
*)	exec wrun "\$p" "\$@" ;;
esac
EOF2
chmod +x "$1/hrun"
# the scripts that the Makefiles run (sh mkar.sh ...): the sh of the host (owner 2026-12-21: /bin/sh of WEGA is not ported)
put /bin/sh "$1/sh"
