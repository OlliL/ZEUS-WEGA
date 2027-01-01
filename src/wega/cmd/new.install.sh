# Installation der WEGA-Dateisysteme nach Neufuellung der Platte

echo Bei einer Veraenderung der Plattenaufteilung, bei der sich die Offset-Werte
echo der Dateisysteme /dev/tmp und /dev/z verschieben, sind diese Dateisysteme
echo neu anzulegen.
echo Dabei werden die alten Inhalte dieser Dateisysteme zerstoert!
echo
echo Sollen in Ihrem System die Dateisysteme /dev/tmp und /dev/z
echo -n "neu angelegt werden ? (j/n) : "
set i=`gets`
if ($i != "j") then
	echo Benennen der Dateisysteme
	echo
	goto bb
endif

echo Eingabe der Anzahl der Bloecke in  den Dateisystemen
echo "(fuer Standardwerte RETURN eingeben)"
echo
set TMP=4000
set Z=60732

echo -n "/dev/tmp (Standard 4000) : "
set n=`gets`
if ($n != "") set TMP=$n

echo
echo -n "/dev/z  (Standard 60732) : "
set n=`gets`
if ($n != "") set Z=$n

echo
echo /etc/mkfs /dev/rtmp $TMP
/etc/mkfs /dev/rtmp $TMP
echo
echo /etc/mkfs /dev/rz $Z
/etc/mkfs /dev/rz $Z

echo
echo Benennen der Dateisysteme
echo
/etc/labelit /dev/rtmp /tmp 1
/etc/labelit /dev/rz /z 1
bb:
/etc/labelit /dev/rroot root 1
/etc/labelit /dev/rusr /usr 1

echo
echo Schreiben des Boot-Blocks
echo
echo dd if=/pb.image of=/dev/rmd0 conv=sync count=1
dd if=/pb.image of=/dev/rmd0 conv=sync count=1

echo
/etc/mfs
echo
echo Anlegen der Directories lost+found
echo
/etc/makelost+found /
/etc/makelost+found /usr
if ($i == "j") then
	/etc/makelost+found /tmp
	/etc/makelost+found /z
endif

/etc/umfs

echo
echo Damit ist das System vollstaendig eingerichtet.
echo
echo Uebergang in den Multi-User-Mode durch Eingabe von
echo "      init 2"
echo
