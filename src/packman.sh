# packman.sh DIR: packs the manual pages below DIR (.../usr/man) with pack; man, makewhatis and whereis read them so (ZEUS and WEGA 4.0).
# RUN (wrun under the emulator) runs pack. A page another one takes in by .so stays as it is: nroff reads it itself.
cd $1 || exit 1
so=`cat man?/* | sed -n 's,^\.so /usr/man/,,p'`
for d in man? ; do
	l=
	for f in `ls $d` ; do
		case "$f" in
		*.z)	continue ;;
		esac
		case " "`echo $so`" " in
		*" $d/$f "*)	continue ;;
		esac
		rm -f $d/$f.z
		l="$l $f"
	done
	# pack leaves a page alone that would not lose a block
	test -z "$l" || (cd $d ; echo $l | xargs -n40 $RUN /usr/bin/pack > /dev/null)
done
exit 0
