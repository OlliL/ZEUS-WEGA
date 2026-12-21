# chksys.sh COMMON SYSTEM: the rule of the tree (increment 178): a path is in COMMON or in the system directory SYSTEM, never
# in both (no shadowing). The Makefiles of the directories (Makefile, Make.vars, Make.1 ...) and .gitignore are no paths of a package: each
# directory of the build has its own. Prints the paths that are in both and ends with status 1; status 0 when there is none.
# Only sh, find, sort and comm: it runs under WEGA as on the host.
c=$1
s=$2
if [ ! -d "$c" ] || [ ! -d "$s" ]; then
	echo "chksys: $c or $s is not a directory"
	exit 1
fi
t=${TMPDIR:-/tmp}/chksys$$
(cd $c ; find . -type f ! -name Makefile ! -name 'Make.*' ! -name .gitignore -print | sort) > $t.c
(cd $s ; find . -type f ! -name Makefile ! -name 'Make.*' ! -name .gitignore -print | sort) > $t.s
comm -12 $t.c $t.s > $t.both
rm -f $t.c $t.s
if [ -s $t.both ]; then
	echo "chksys: in both $c and $s:"
	cat $t.both
	rm -f $t.both
	exit 1
fi
rm -f $t.both
exit 0
