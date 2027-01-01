lab:	nop
	.stabn  +
	.stabn 1 r1
	.stabn 1, +
	.stabn 1,2 r1
	.stabn 1,2, +
	.stabn 1,2,3 r1
	.stabn 1,2,3, 5
	.stabr  +
	.stabr 1 r1
	.stabr 1, +
	.stabr 1,2 r1
	.stabr 1,2, 5
	.stabp  +
	.stabp 1 r1
	.stabp 1, +
	.stabp 1,2 r1
	.stabp 1,2, +
	.stabp 1,2,3 r1
	.stabp 1,2,3, +
	.stabp 1,2,3,4 r1
	.stabp 1,2,3,4, 5
	.stabl
	.stabl x
	nop
