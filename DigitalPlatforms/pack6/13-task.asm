	asect	0x00
	# WRITE YOUR CODE HERE
	
	ldi r0, 0
	push r0
	
	ldi r1, p
	ld r1, r1
	
	while
		ldi r2, s
		ld r2, r2
		add r0, r2
		ld r2, r2
		tst r2
	stays nz
		ld r1, r3
		if
			tst r3
		is z
			break
		else
			if
				cmp r2, r3
			is eq
				inc r1
			else
				pop r1
				move r0, r1
				inc r1
				push r1
				ldi r1, p
				ld r1, r1
			fi
		fi
		
		inc r0
	wend
	
	ld r1, r3
	if
		tst r3
	is z
		pop r3
	else
		ldi r3, -1
	fi



	# at this point 'res' has the answer
	ldi   r0,res
	st r0, r3
	halt
inputs>
s:		dc _s 	# do NOT use labels _s and _p above!
p:		dc _p	# do NOT use labels _s and _p above!

_s:	dc	"cats like milk cats",0 # replace that by some string for testing
_p:	dc	"cat",0			   # replace that by some pattern for testing

	ds	40     # reserve more space in case the string from tester is longer than ours
endinputs>
res:	ds	1
	end
