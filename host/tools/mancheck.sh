#!/bin/sh
# mancheck.sh [-p] PAGE ...: the manual pages (src/wega/man/man1/x.1 ...) through nroff -man of WEGA under the emulator: a message of nroff, an empty
# output, a byte over 7 bits or a line over 79 columns is reported; -p: the text of the page too. Exit status 1: something was reported.
here=`cd \`dirname $0\` && pwd`
. "$here/paths.sh"
show=
[ "$1" = -p ] && { show=1 ; shift ; }
d=`mktemp -d "$WORK/mancheck.XXXXXX"` || exit 2
trap 'rm -rf $d' 0
rc=0
for f
do
	n=`basename $f`
	LC_ALL=C grep -n '[^ -~	]' $f > $d/bad && { echo "$n: not 7 bits: `head -1 $d/bad`" ; rc=1 ; }
	cp $f $d/$n
	(cd $d ; timeout 50 "$REPO/host/z8k-emu/z8k-emu" -r "$WEGA_ROOT" /usr/bin/nroff -man $n > out 2> err)
	so=`sed -n 's,^\.so /usr/man/,,p' $f`	# a page that is only a .so: the other page must be there
	[ -n "$so" ] && { [ -f "`dirname $f`/../$so" ] || { echo "$n: no page $so" ; rc=1 ; } ; continue ; }
	[ -s $d/err ] && { echo "$n: `head -2 $d/err`" ; rc=1 ; }
	[ `wc -l < $d/out` -gt 10 ] || { echo "$n: no output" ; rc=1 ; }
	col -b < $d/out | awk -v n=$n 'length($0) > 79 { print n ": long line: " $0 }' > $d/long
	[ -s $d/long ] && { head -3 $d/long ; rc=1 ; }
	[ -n "$show" ] && col -b < $d/out | cat -s
done
exit $rc
