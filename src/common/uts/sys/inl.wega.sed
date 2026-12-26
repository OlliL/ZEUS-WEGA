s/^	callr\{0,1\}	_dvi$/	ldctl	r2,fcw\
	di	vi,nvi/
s/^	callr\{0,1\}	_evi$/	ldctl	r2,fcw\
	ei	vi,nvi/
s/^	callr\{0,1\}	_rvi$/	ldctl	fcw,r7/
s/^	callr\{0,1\}	_in$/	in	r2,@r7/
s/^	callr\{0,1\}	_inb$/	inb	rl2,@r7\
	xorb	rh2,rh2/
s/^	callr\{0,1\}	_out$/	out	@r7,r6/
s/^	callr\{0,1\}	_outb$/	outb	@r7,rl6/
s/^	callr\{0,1\}	_otirb$/	otirb	@r7,@rr4,r3/
s/^	callr\{0,1\}	_sotirb$/	sotirb	@r7,@rr4,r3/
