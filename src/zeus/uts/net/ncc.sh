# ncc.sh COMPILER DIR/NAME OBJECT "RUN": a file of the network (src/common/uts/bsd/DIR/NAME.c); the object goes to this directory.
# The headers of machine/ come first: they stand for those of the kernel of 2.11BSD.
B=../../../common/uts/bsd
H="-I$B/machine -I$B/h -I$B/netinet -I$B/net -I$B -I../../head -I../../../common/head"
t=`basename $3 .o`
$4 ./netcpp -P -Uunix -DKERNEL -DSUPERVISOR -DINET -DZ8000 $H $B/$2.c > $t.c 2> $t.e
if [ -s $t.e ]; then cat $t.e; exit 1; fi
$1 -c -O $t.c || exit 1
[ -f $3 ] || exit 1
rm -f $t.c $t.e
