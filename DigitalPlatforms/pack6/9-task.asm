	asect 	0x00
	# WRITE YOUR CODE HERE

	ldi r0, s
	ldi r1, res
	st r1, r0
	inc r1
	
	while
		ld r0, r2
		tst r2
	stays nz
		if
			ld r0, r2
			ldi r3, " "
			cmp r2, r3
		is eq
			ldi r3, 0
			st r0, r3
			
			move r0, r3
			inc r3
			st r1, r3
			inc r1
		fi
		inc r0
	wend


	# at this point 'res' has the answer
	ldi   r0,res
	halt
res:	ds	9	# pointers to at most 8 words and the null
inputs>
s:	dc	"... tst word",0 # replace ... by some text for testing
	ds      57      # reserve more space in case the string from tester is longer than ours
endinputs>
	end
