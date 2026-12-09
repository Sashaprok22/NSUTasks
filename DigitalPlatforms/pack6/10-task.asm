	asect 	0x00
	# WRITE YOUR CODE HERE
	
	ldi r0, res
	ldi r1, 8
	ldi r2, array
	
	while
		tst r1
	stays nz
		if
			ld r2, r3
			tst r3
		is mi
			st r0, r3
			inc r0
		fi
		dec r1
		inc r2
	wend
	
	ldi r1, 8
	ldi r2, array
	while
		tst r1
	stays nz
		if
			ld r2, r3
			tst r3
		is pl
			st r0, r3
			inc r0
		fi
		dec r1
		inc r2
	wend
	
	# at this point 'res' has the answer
	ldi   r0,res
	halt
inputs>
array:	dc	 5,-1,-3,7,4,2,2,-8 # choose some numbers for testing
endinputs>
res:	ds	8
	end
