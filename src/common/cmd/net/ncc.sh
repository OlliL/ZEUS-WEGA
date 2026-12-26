# ncc.sh "COMPILER -FLAGS" DIR/NAME "-D... -I..." "RUN": a program of the network, DIR/NAME.c to DIR/NAME.o; the paths of -I seen
# from DIR. The preprocessor is netcpp of the library.
cd `dirname $2` || exit 1
b=`basename $2`
t=n_$b
$4 ../../../lib/libnet/netcpp -P $3 $b.c > $t.c 2> $t.e
if [ -s $t.e ]; then cat $t.e; exit 1; fi
rm -f $t.o
$1 -c $t.c || exit 1
[ -f $t.o ] || exit 1
mv $t.o $b.o
rm -f $t.c $t.e
