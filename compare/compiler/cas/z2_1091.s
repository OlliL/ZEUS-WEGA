	.blkw 3000
lab:	jpr lab
	jpr z,far
	callr far
.seg
far:	jpr lab
	callr |lab|
	jpr |lab|
	jpr ext
	callr ext
	.extern ext
	jpr nz,@rr2

