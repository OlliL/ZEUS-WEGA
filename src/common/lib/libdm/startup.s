startup module

  external
    _main procedure
    _exit procedure

  global
    startup procedure
      entry
	ld	r15,#%FFFE
	call	_main
	jp	_exit
  end startup
end startup
