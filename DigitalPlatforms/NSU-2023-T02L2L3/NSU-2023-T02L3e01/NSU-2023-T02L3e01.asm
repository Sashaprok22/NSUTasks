asect  0x00

# =================================
# INSERT YOUR CODE BELOW
# Executable instructions only
# No dc or ds pseudo-instructions
# Do not include a halt instruction: that has been done already (below)
# ---------------------------------------------------------------------

if
	ldi r0, a+1
	ld r0, r0
	
	ldi r1, b+1
	ld r1, r1
	cmp r0, r1
is eq
	if
		ldi r0, a
		ld r0, r0
		
		ldi r1, b
		ld r1, r1
		cmp r0, r1
	is lt
		jsr plus
	else
		jsr minus
	fi
else
	if
	is lt
		jsr plus
	else
		jsr minus
	fi
fi



# =================================
# LEAVE THIS PART OF THE FILE ALONE
# Do not change the next two instructions: they must be the last two
# instructions executed by your program.
    ldi r0, ans  # Loads the address of your result into r0 for the robot
    halt         # Brings execution to a halt

# =================================
# DATA GOES BELOW
# We have set this up for you, but you will need to test your program by
# compiling and running it several times with different input data values
# (different bit-strings placed at address x)
# ---------------------------------------------------------------------

plus:
	ldi r0, a
	ld r0, r0
	
	ldi r1, b
	ld r1, r1
	
	ldi r2, a+1
	ld r2, r2
	
	ldi r3, b+1
	ld r3, r3
	
	add r1, r0
	addc r3, r2
	
	ldi r2, ans
	st r2, r0
	ldi r2, ans+1
	st r2, r1
	rts
	
minus:
	push r2
	push r3
	
	not r3
	sub r0, r2
	addc r1, r3
	
	move r2, r0
	move r3, r1
	
	pop r3
	pop r2
	ldi r2, ans
	st r2, r0
	ldi r2, ans+1
	st r2, r1
	rts

INPUTS>
a:    dc  0x23,0xa8   # replace two bytes by your choice of bit-srings for testing
b:    dc  0xf3,0x07   # replace two bytes by your choice of bit-srings for testing

ENDINPUTS>

ans:  ds 2      # two byte reserved for the result
end


