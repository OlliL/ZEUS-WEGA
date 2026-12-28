.seg
lab:	jpr lab
	jpr z,far
	callr far
	.blkw 3000
far:	jpr lab
	callr |lab|
	jpr |lab|
	jpr ext
	callr ext
	.extern ext
	jpr nz,@rr2
