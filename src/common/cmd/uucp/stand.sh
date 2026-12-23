# stand.sh DIR CC FLAGS INC MODULE ...: the objects of the modules in DIR: copies of the sources with the SCCS stamps of the
# file stands (ZEUS built the same sources several times, each build with stamps of its own)
d=$1 ; cc=$2 ; f=$3 ; inc=$4
shift ; shift ; shift ; shift
if [ ! -d $d ]
then
	mkdir $d || exit 1
fi
for m
do
	t=`grep "^$d	$m	" stands | cut -f3`
	if [ -n "$t" ]
	then
		sed "1s, [0-9][0-9]/[0-9][0-9]/[0-9][0-9] [0-9:]* , $t ," $m.c > $d/$m.c
	else
		cp $m.c $d/$m.c
	fi
	( cd $d ; $cc $f -c $inc $m.c ) || exit 1
done
