# ncc.sh COMPILER BSD DIR/NAME OBJECT "-I..." "RUN": a file of the network (BSD/DIR/NAME.c); the object goes to this directory.
# The headers of machine/ come first: they stand for those of the kernel of 2.11BSD.
B=$2
t=`basename $4 .o`
$6 /lib/cpp -P -Uunix -DKERNEL -DSUPERVISOR -DINET -DZ8000 -I$B/machine -I$B/h -I$B/netinet -I$B/net -I$B $5 $B/$3.c > $t.c 2> $t.e
if [ -s $t.e ]; then cat $t.e; exit 1; fi
$1 -c -O $t.c || exit 1
[ -f $4 ] || exit 1
rm -f $t.c $t.e
