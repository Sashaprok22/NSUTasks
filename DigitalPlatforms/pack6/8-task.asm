	asect 	0x00
	# WRITE YOUR CODE HERE

	ldi r0, s
	
	while
		ld r0, r1
		tst r1
	stays nz
		if
			ldi r2, "a"
			cmp r1, r2
		is ge
			if
				ldi r2, "z"
				cmp r1, r2
			is le
				ldi r2, 32
				sub r1, r2
				st r0, r2
			fi
		fi
		inc r0
	wend


	# at this point 'res' has the answer
	ldi   r0,res
	halt
inputs>
res:
s:	dc	"...aZAz",0 	# replace ... by some text for testing
	ds      17      # reserve more space in case the string from tester is longer than ours
endinputs>
	end
