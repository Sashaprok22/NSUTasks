	asect	0x00
	# WRITE YOUR CODE HERE

	ldi r0, n
	ld r0, r0
	
	ldi r1, s
	ldi r2, 0
	
	while
		push r1
		ld r1, r1
		tst r1
		pop r1
	stays nz
		if
			cmp r0, r2
		is eq
			ldi r3, res
			push r1
			ld r1, r1
			st r3, r1
			pop r1
			break
		fi
		inc r1
		inc r2
	wend
	
	if
		push r1
		ld r1, r1
		tst r1
		pop r1
	is z
		ldi r3, res
		ldi r2, "?"
		st r3, r2
	fi
	
	


	# at this point 'res' has the answer
	ldi   r0,res
	halt
inputs>
n:	dc	5 		# replace 0 by your choice of n for testing
s:	dc	"...",0 	# replace ... by some text for testing
	ds	18 	# reserve more space in case the string from tester is longer than ours
endinputs>
res:	ds	1
	end
