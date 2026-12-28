abs1 := 5
	.code
L1:
	.stabn 1,2,3
	.stabn 1,2,3,
	.stabn  ) ,2,3,"ab"
	.stabn ,2,3,"ab"
	.stabn  , 1,2,3,"ab"
	.stabn 1 ) 2,3,"ab"
	.stabn 12,3,"ab"
	.stabn 1 , ,2,3,"ab"
	.stabn 1, ) ,3,"ab"
	.stabn 1,,3,"ab"
	.stabn 1, , 2,3,"ab"
	.stabn 1,2 ) 3,"ab"
