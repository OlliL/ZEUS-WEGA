# shrink.sh FILE.s: what WEGA did to the assembler output of each module of ex, between the compiler and cas. ex fills
# nearly all of the 64K text space of a nonsegmented program; both steps make it smaller (not documented: found in
# /bin/ex, compare/ex/findings.json). The file is written over in place.
#
# 1. Every external function that the module calls three times or more gets a stub "jp _name" at the start of the
#    code, and the calls go to the stub (calr, 2 bytes, instead of call, 4 bytes). The table is in the order of
#    "sort | uniq -c | sort -n": by the number of calls, then by the name.
# 2. A frame operand with the offset 0 becomes @fp (2 bytes shorter than 0(fp)): ~L1(fp) in a function with
#    "~L1 := 0" (lda rN,~L1(fp) there becomes ld rN,fp), and the load ld rN,0(fp). (The stores of the parameters at
#    offset 0 are @fp from the compiler: v0a OLD_D18A, host/OLDCC.md.)
#    Not so the temporary of an indirect call (ld ~L1(fp),r2 ... ld r1,0(fp); call @r1): its store keeps the offset,
#    and of its loads only the last one of the function becomes @fp (listchar, normchar, vgotab: 6 places, the only
#    ones in ex; a rule read off the binary: not codgen, not popt, not the shared old cas, host/OLDCC_LOG.md 2026-11-24).
#    Written ~L1+0(fp), which step 2 leaves alone.
# awk is that of V7 on WEGA: every rule on a line of its own, no "next" needed here; sed takes no empty command file.
s=$1
LC_ALL=C ; export LC_ALL	# sort in ASCII order (_Copy before _column), as on WEGA

# 1. the jp table: the external functions called three times or more, the calls to the stubs
grep '	callr	_' $s | sed 's/.*callr	//' | sort | uniq -c | sort -n | awk '$1 >= 3 { print $2 }' > stubs.tmp
for f in `cat stubs.tmp` ; do
	grep "^$f::*$" $s > /dev/null || echo "S$f:	jp	$f"
done > table.tmp
sed -n 's/^S\(_[A-Za-z0-9_]*\):.*/s,	callr	\1$,	callr	S\1,/p' table.tmp > calls.tmp
if test -s calls.tmp ; then sed -f calls.tmp $s > shrink.tmp ; else cp $s shrink.tmp ; fi
awk 'FILENAME == "table.tmp" { t[++n] = $0 }
	FILENAME != "table.tmp" { print }
	FILENAME != "table.tmp" && $1 == ".code" && d != 1 { for (i = 1; i <= n; i++) print t[i]; d = 1 }' table.tmp shrink.tmp > shrink.s
mv shrink.s $s
rm -f stubs.tmp table.tmp calls.tmp shrink.tmp

# 2. the frame operands at offset 0 (see above)
#    Two runs each: the first one writes the commands for single lines or the numbers of the functions, the second one
#    makes the changes. The awk of WEGA has no room for the lines of a long function (commands of ex_cmds.c).
awk '{ if ($0 == "\tcall\t@r1" && p1 == "\tld\tr1,0(fp)") {
		if (l) print l "s/,0(fp)/,~L1+0(fp)/"
		l = NR - 1
		if (p2 == "\tld\t~L1(fp),r2") print (NR - 2) "s/~L1/~L1+0/"
		else if (p3 == "\tld\t~L1(fp),r2") print (NR - 3) "s/~L1/~L1+0/"
		else if (p4 == "\tld\t~L1(fp),r2") print (NR - 4) "s/~L1/~L1+0/"
	}
	p4 = p3 ; p3 = p2 ; p2 = p1 ; p1 = $0
	if ($1 == "}" && substr($2, 1, 2) == "/*") { l = 0 ; p1 = "" ; p2 = "" ; p3 = "" ; p4 = "" }
	}' $s > marks.tmp
if test -s marks.tmp ; then sed -f marks.tmp $s > shrink.tmp ; else cp $s shrink.tmp ; fi
awk 'BEGIN { f = 1 }
	{ if ($1 == "~L1" && $2 == ":=" && $3 == "0") z = 1
	if ($1 == "}" || $1 == ".code" || $1 == ".data" || $1 == ".bss") { if (z == 1) print f ; f++ ; z = 0 } }' shrink.tmp > marks.tmp
awk 'BEGIN { f = 1 ; j = 1 }
	FILENAME == "marks.tmp" { c[++n] = $1 }
	FILENAME != "marks.tmp" { if (f == c[j] && index($0, "~L1(fp)") > 0) print "Z" $0
		else print
		if ($1 == "}" || $1 == ".code" || $1 == ".data" || $1 == ".bss") { if (f == c[j]) j++ ; f++ } }' marks.tmp shrink.tmp |
sed -e '/^Z	lda	/s/lda	\(r[0-9]*\),~L1(fp)/ld	\1,fp/' -e '/^Z/s/~L1(fp)/@fp/' -e 's/^Z//' \
	-e 's/	r\([0-7]\),0(fp)$/	r\1,@fp/' -e 's/	rr\([0-7]\),0(fp)$/	rr\1,@fp/' > shrink.s
mv shrink.s $s
rm -f marks.tmp shrink.tmp
