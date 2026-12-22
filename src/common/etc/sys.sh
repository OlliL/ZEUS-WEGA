# sys.sh VARIANT < FILE: FILE with the lines of the system VARIANT (wega, zeus): a line beginning with @WEGA@ or @ZEUS@ belongs to that system only
case $1 in
zeus)	sed -e '/^@WEGA@/d' -e 's/^@ZEUS@//' ;;
*)	sed -e '/^@ZEUS@/d' -e 's/^@WEGA@//' ;;
esac
