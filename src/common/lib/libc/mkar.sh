# mkar.sh ARCHIVE ARHDR.O MEMBER...: the archive from the members, with the headers of the table in ARHDR.O (arhdr.s), in its order.
# The table starts at byte 40 of the object: 2 bytes magic, 26 bytes per member, then the padding byte (if the last member is odd). dd and cat also exist on WEGA.
out=$1
h=$2
shift
shift
dd if=$h bs=1 skip=40 count=2 > $out 2>/dev/null
n=42
for f in $*
do
	dd if=$h bs=1 skip=$n count=26 >> $out 2>/dev/null
	cat $f >> $out
	n=`expr $n + 26`
done
# the padding of the last member when its size is odd (the only one of odd size; the byte of the original from the table)
s=`wc -c < $f`
if [ `expr $s % 2` = 1 ]
then
	dd if=$h bs=1 skip=$n count=1 >> $out 2>/dev/null
fi
# the sizes in the table are ZEUS 3.21's: a member of another size (ctime.o of the WEGA build) makes every member behind it
# unreadable; then ar makes the archive (../shipar.sh, as in make shipped; from the build directory)
l=
k=0
for f in `ar t $out`
do
	l=$f
	k=`expr $k + 1`
done
if [ "$k $l" != "$# Library.SC" ]
then
	sh ../../../shipar.sh $out $h $*
fi
