# kcc.sh COMPILER FILE.c "FLAGS" [SED]: a file of the kernel, as the Makefiles of sys and dev do it: compiled to assembler, changed
# by the script SED (the interrupt functions in line), assembled; the object in this directory.
# A directory for each file, as they are compiled side by side and all make the same names.
b=`basename $2 .c`
d=tmp.$b
rm -rf $d
mkdir $d || exit 1
sed 's:"\.\./h/\([a-z.]*\)":<sys/\1>:' $2 > $d/$b.c
f=`echo "$3" | sed 's:-I\.\./:-I../../:g'`
if [ "$4" = "" ]; then
	(cd $d; $1 $f -c $b.c)
else
	cp $4 $d/inl.sed
	(cd $d; $1 $f -S $b.c && sed -f inl.sed $b.s > $b.i && mv $b.i $b.s && $1 -c $b.s)
fi
[ -f $d/$b.o ] || exit 1
mv $d/$b.o $b.o
rm -rf $d
