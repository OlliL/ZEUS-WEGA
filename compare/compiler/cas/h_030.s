abs1 := 5
	.code
L1:
	.stabp ,2,3,4,"ab"
	.stabp  , 1,2,3,4,"ab"
	.stabp 1 ) 2,3,4,"ab"
	.stabp 12,3,4,"ab"
	.stabp 1 , ,2,3,4,"ab"
	.stabp 1, ) ,3,4,"ab"
	.stabp 1,,3,4,"ab"
	.stabp 1, , 2,3,4,"ab"
	.stabp 1,2 ) 3,4,"ab"
	.stabp 1,23,4,"ab"
	.stabp 1,2 , ,3,4,"ab"
	.stabp 1,2, ) ,4,"ab"
