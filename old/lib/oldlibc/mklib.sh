#!/bin/sh
# mklib.sh LIB AR OBJ...: the archive LIB with the members OBJ in this order, each named after its module (NAME/0_n.o: NAME.o);
# +/NAME.o: the member NAME.o of ../../../src/common/lib/libc/build/nonseg (the shipped libc, increment 178).
# expr in place of dirname and basename: they are scripts, and /bin/sh can lose the name of a script it starts (src/cmd/sh/service.c, execs)
lib=$1; ar=$2; shift; shift	# the shift of WEGA takes no number
d=$lib.d
rm -rf $d $lib
mkdir $d
names=
for o in "$@"; do
	case $o in
	+/*) n=`expr $o : '.*/\(.*\)'` ; o=../../../src/common/lib/libc/build/nonseg/$n ;;
	../../../src/common/lib/libc/build/nonseg/*) n=`expr $o : '.*/\(.*\)'` ;;
	*) n=`expr $o : '\(.*\)/[^/]*'`.o ;;
	esac
	cp $o $d/$n
	names="$names $n"
done
here=`pwd`
(cd $d && $ar r ../`expr $lib : '.*/\(.*\)'` $names) || exit 1
rm -rf $d
