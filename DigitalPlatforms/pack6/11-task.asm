	asect	0x00
	# WRITE YOUR CODE HERE
		ldi r0, S
		
		while
			push r0
			ld r0, r0
			tst r0
		stays nz
			if
				ldi r1, "a"
				cmp r0, r1
			is ge
				if
					ldi r1, "z"
					cmp r0, r1
				is le
					jsr add_letter
				fi
			fi
			
			pop r0
			inc r0
		wend


        # at this point 'result' has the answer
        ldi   r0,result
        halt

save_letter:
	ldi r2, 0b10000000
	
	while
		tst r0
	stays nz
		shr r2
		dec r0
	wend
	
	ld r1, r3
	or r2, r3
	st r1, r3
	rts

add_letter:
	ldi r1, "a"
	sub r0, r1
	move r1, r0
	
	ldi r1, result
	while
		ldi r2, 8
		cmp r0, r2
	stays ge
		inc r1
		sub r0, r2
		move r2, r0
	wend
	
	jsr save_letter

	rts
inputs>
S:	dc	"{a,b,c,d,e,f}",0 	# replace by your choice of S for testing
	ds	40	# reserve more space in case the string from tester is longer than ours
endinputs>
result: ds	4
        end
