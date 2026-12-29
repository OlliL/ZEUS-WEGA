: "@[$]basename	2.2  01/26/83 11:45:49 - Zilog Inc"
a=`expr "${1-.}//" : '\(.*[^/]\)//*$'`
if test -z "$a" ; then
	echo /
	exit
fi
s="$2"
case "$s" in
*\[*|*\**|*\\*|*\^*|*\$*|*.*)
	s=`echo "$s" | sed 's/[*[\\^$.]/\\\\&/g'` ;;
esac
expr "//$a" : ".*/\(.*\)$s\$" \| "//$a" : '.*/\(.*\)'
