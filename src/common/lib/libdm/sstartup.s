sstartup module

$segmented

  external
    _main procedure
    _exit procedure

  global
    start procedure
      entry
	ld	r15,#%FFFE
	ld	r14,#0
	call	_main
	jp	_exit
  end start
end sstartup
