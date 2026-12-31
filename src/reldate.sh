# reldate.sh SRC FILE: puts the date of the release into FILE, a ver.c that chkout made: the date behind "Generated" becomes the line of
# SRC/RELEASE_DATE (MM/DD/YY HH:MM:SS), the only place where it stands. So every build of these sources gives the same kernel, on the host and natively.
# A kernel that sysgen makes on the machine shows the time of its own build: there chkout makes ver.c without this script.
d=`sed -n 1p $1/RELEASE_DATE`
case "$d" in
[01][0-9]/[0-3][0-9]/[0-9][0-9]\ [0-2][0-9]:[0-5][0-9]:[0-5][0-9])	;;
*)	echo "reldate: $1/RELEASE_DATE: not MM/DD/YY HH:MM:SS: $d" 1>&2
	exit 1 ;;
esac
sed "s;Generated [0-9/]* [0-9:]*;Generated $d;" $2 > reldate.tmp || { rm -f reldate.tmp ; exit 1 ; }
rm -f $2
mv reldate.tmp $2
