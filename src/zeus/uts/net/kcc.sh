# kcc.sh COMPILER FILE.c "FLAGS": a file of the kernel, as the Makefiles of sys and dev do it; the object in this directory.
# A directory for each file, as they are compiled side by side and all make the same names.
b=`basename $2 .c`
d=tmp.$b
rm -rf $d
mkdir $d || exit 1
sed 's:"\.\./h/\([a-z.]*\)":<sys/\1>:' $2 > $d/$b.c
cd $d || exit 1
f=`echo "$3" | sed 's:-I\.\./:-I../../:g'`
$1 $f -S $b.c && sed -f ../../sys/inline.sed $b.s > $b.i.s && mv $b.i.s $b.s && $1 -c $b.s && mv $b.o ../$b.o
r=$?
cd ..
[ $r = 0 ] && rm -rf $d
exit $r
