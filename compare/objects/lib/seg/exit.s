! exit.s of the small library of the test cases !
mexit module
$segmented
  global
    __exit procedure
      entry
	ld	r0,r7
	sc	#1
    end __exit
end mexit
