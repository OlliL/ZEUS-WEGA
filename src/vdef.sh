# vdef.sh FLAG: the file vdef of the directory holds the system of the last build (-DWEGA, -DZEUS: VDEF of the Makefiles); it is
# written only when that changes. An object whose source differs by system (#ifdef ZEUS) depends on it.
if [ "`cat vdef 2>/dev/null`" != "$1" ]
then
	echo "$1" > vdef
fi
