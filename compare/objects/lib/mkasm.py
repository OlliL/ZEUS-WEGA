"""the assembler modules of the library, nonsegmented (ns/) and segmented (seg/): start-up code and system calls"""
import os
def w(n, mod, ns, seg):
    for d, t in (('ns', ns), ('seg', '$segmented\n' + seg)):
        os.makedirs(d, exist_ok=True); open('%s/%s.s' % (d, n), 'w').write('! %s.s of the small library of the test cases !\n%s module\n%send %s\n' % (n, mod, t, mod))
call = lambda n, k, body: '  external\n    cerror procedure\n  global\n    _%s procedure\n      entry\n%s\tsc\t#%d\n\tld\tr2,r4\n\tret\tnc\n\tjp\tcerror\n    end _%s\n' % (n, body, k, n)
for n, k in (('read', 3), ('write', 4)):
    w(n, 'm' + n, call(n, k, '\tld\tr0,r7\n\tld\tr1,r6\n\tld\tr2,r5\n'), call(n, k, '\tld\tr0,r7\n\tld\tr1,r4\n\tld\tr2,r5\n'))
w('open', 'mopen', call('open', 5, '\tld\tr0,r7\n\tld\tr1,r6\n\tld\tr2,r5\n'), call('open', 5, '\tldl\trr0,rr6\n\tld\tr2,r5\n\tld\tr3,r4\n'))
w('close', 'mclose', *[call('close', 6, '\tld\tr0,r7\n')] * 2)
w('kill', 'mkill', *[call('kill', 37, '\tld\tr0,r7\n\tld\tr1,r6\n')] * 2)
w('getpid', 'mgetpid', *['  global\n    _getpid procedure\n      entry\n\tsc\t#20\n\tld\tr2,r4\n\tret\n    end _getpid\n'] * 2)
w('exit', 'mexit', *['  global\n    __exit procedure\n      entry\n\tld\tr0,r7\n\tsc\t#1\n    end __exit\n'] * 2)
w('cerror', 'mcerror', *['  global\n    _errno word\n    _deverr word\n    cerror procedure\n      entry\n\tld\t_errno,r2\n\tld\t_deverr,r5\n\tldl\trr2,#%ffffffff\n\tret\n    end cerror\n'] * 2)
start = '''  external
    _environ %s
    __callex procedure
    _main procedure
  internal
    foo word
  global
    start procedure
      entry
%s	call	_main
	ld	r7,r2
	push	@%s,r7
	call	__callex
	pop	r0,@%s
	sc	#1
    end start
'''
ns = '''	ld	r7,@r15
	lda	r6,%0002(r15)
	ld	r5,r7
	inc	r5,#1
	add	r5,r5
	add	r5,r6
	ld	_environ,r5
'''
sg = '''	ld	r7,@rr14
	ldl	rr4,rr14
	inc	r5,#2
	ld	r1,r7
	inc	r1,#1
	sla	r1,#2
	ldl	rr2,rr4
	add	r3,r1
	ldl	_environ,rr2
'''
w('crt0', 'mcrt0', start % ('word', ns, 'r15', 'r15'), start % ('long', sg, 'rr14', 'rr14'))
# signal: nonsegmented only (adb/sig.c); a handler gets the number of its signal
tr = ''.join('\tcalr\tcaught\n' for i in range(20))
open('ns/signal.s', 'w').write('''! signal.s of the small library of the test cases !
msignal module
  external
    cerror procedure
  internal
    hand array [20 word]
  global
    _signal procedure
      entry
	ld	r3,r7
	add	r3,r3
	ld	r2,hand(r3)
	ld	hand(r3),r6
	ld	r0,r7
	ld	r1,r6
	cp	r6,#1
	jr	ule,setit
	lda	r1,tramp(r3)
setit:	sc	#48
	ld	r2,r4
	ret	nc
	jp	cerror
tramp:
''' + tr + '''caught:	sub	r15,#30
	ldm	@r15,r0,#15
	ld	r7,30(r15)
	sub	r7,#tramp+2
	ld	r2,hand(r7)
	srl	r7,#1
	call	@r2
	ldm	r0,@r15,#15
	add	r15,#32
	sc	#0
    end _signal
end msignal
''')
