kk := %10000
lab:	.word 1
.extern ext
	.word 12 + 3, k + 2, (k + 1) + 1
	.byte 9 + 2
	.long kk + 3
	.word 12 - 3, k - 2, (k - 1) + 1
	.byte 9 - 2
	.long kk - 3
	.word 12 * 3, k * 2, (k * 1) + 1
	.byte 9 * 2
	.long kk * 3
	.word 12 / 3, k / 2, (k / 1) + 1
	.byte 9 / 2
	.long kk / 3
	.word 12 ^< 3, k ^< 2, (k ^< 1) + 1
	.byte 9 ^< 2
	.long kk ^< 3
	.word 12 ^> 3, k ^> 2, (k ^> 1) + 1
	.byte 9 ^> 2
	.long kk ^> 3
	.word 12 ^& 3, k ^& 2, (k ^& 1) + 1
	.byte 9 ^& 2
	.long kk ^& 3
	.word 12 ^| 3, k ^| 2, (k ^| 1) + 1
	.byte 9 ^| 2
	.long kk ^| 3
	.word 12 ^X 3, k ^X 2, (k ^X 1) + 1
	.word -1 ^X 1, k ^X -1, (k ^X 2) + 2
	.byte 9 ^X 2
	.long kk ^X 3
	.word -k, +k, -(k + 1), +(3), - 5
	.long %4, -65535, 0, %(256)1, %(2)2, 65535 ^X 2 ^| 2 ^& 6 + 4
	nop

	.word 1 + 2 * 3 - 4 / 2, (1 + 2) * 3

