	fadd fs0,fs1
	fldctl fflags,r256
	fsetflg inv
	fresflg inv,ovfl,unfl
	fsetmode rn,aff
	fresmode rz
	fsetmode rn
	fsetmode rn,rz
	fsetmode aff,proj,rm
	fsetmode rn,
	fsetflg inv,
	fsetmode rn,5
	fsetflg ,

