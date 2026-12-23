io module

$segmented

  global
    _outw procedure
      entry
	otir	@r6,@rr4,r3
	ret
  end _outw
    _outb procedure
      entry
	otirb	@r6,@rr4,r3
	ret
  end _outb
    _inw procedure
      entry
	inir	@rr4,@r6,r5
	ret
  end _inw
    _inb procedure
      entry
	inirb	@rr4,@r6,r3
	ret
  end _inb
end io
