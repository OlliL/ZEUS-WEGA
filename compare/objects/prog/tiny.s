! tiny.s: the smallest program: a greeting, no data, no library !
tiny module
  internal
    text array [* byte] := 'the small test program of the corpora%r'
  global
    start procedure
      entry
	ldk	r0,#1
	lda	r1,text
	ld	r2,#38
	sc	#4
	jr	c,bad
	ldk	r0,#0
	sc	#1
bad:	ldk	r0,#1
	sc	#1
    end start
end tiny
