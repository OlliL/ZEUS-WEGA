# ncc.sh "COMPILER FLAGS" FILE.c OBJECT "-I..." "RUN": a file of the library through /lib/cpp (its messages stop the build), in the build directory
n=`basename $3 .o`
$5 /lib/cpp -P -Uunix -DZ8000 $4 $2 > n_$n.c 2> n_$n.e
if [ -s n_$n.e ]; then cat n_$n.e; exit 1; fi
$1 -c n_$n.c || exit 1
[ -f n_$n.o ] || exit 1
mv n_$n.o $3
rm -f n_$n.c n_$n.e
