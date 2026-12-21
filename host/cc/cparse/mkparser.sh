#!/bin/sh
# Make cgram1.c from cgram1.y with the original yacc of WEGA, run by z8k-emu (as ../../cas/mkparser.sh).
# usage: WEGA=<file tree of the original system> sh mkparser.sh
#
# cgram1.c is kept in the repository: in a state with an error rule the yacc of WEGA makes the error the default action, bison
# reduces there; the messages behind a syntax error were others.
set -e
: "${WEGA:?set WEGA=<file tree of the original system>}"
here=$(cd "$(dirname "$0")" && pwd)
emu=${EMU:-$here/../../z8k-emu/z8k-emu}
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cp "$here/cgram1.y" "$tmp/"
(cd "$tmp" && "$emu" -r "$WEGA" /usr/bin/yacc cgram1.y)
# the stacks of the generated driver may be used one entry beyond YYMAXDEPTH, yyparse() gets a prototype, the stack pointers start one
# entry before the stacks without indexing -1; the label of the driver that nothing jumps to and its falling through without warnings
sed -e 's/^\(YYSTYPE yyv\[YYMAXDEPTH\)\]/\1 + 1]/' \
    -e 's/^\(	short yys\[YYMAXDEPTH\)\]/\1 + 1]/' \
    -e 's/^yyparse() {/int yyparse(void) {/' \
    -e 's/yyps= &yys\[-1\];/yyps= yys - 1;/' \
    -e 's/yypv= &yyv\[-1\];/yypv= yyv - 1;/' \
    -e 's/^\([ 	]*\)yyerrlab:/\1/' \
    -e 's/^\([ 	]*\)case 1:/\1\/* fall through *\/\n&/' \
    "$tmp/y.tab.c" > "$here/cgram1.c"
grep -c 'YYMAXDEPTH + 1' "$here/cgram1.c" | grep -qx 2 || { echo "mkparser: the driver was not changed as expected" >&2; exit 1; }
