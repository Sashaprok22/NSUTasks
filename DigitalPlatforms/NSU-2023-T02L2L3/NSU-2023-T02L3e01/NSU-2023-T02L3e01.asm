asect  0x00

# =================================
# INSERT YOUR CODE BELOW
# Executable instructions only
# No dc or ds pseudo-instructions
# Do not include a halt instruction: that has been done already (below)
# ---------------------------------------------------------------------

jsr load_nums
if
	cmp r1, r3
is eq
	if
		cmp r0, r2
	is lo
		jsr plus
	else
		jsr minus
	fi
else
	if
	is lo
		jsr plus
	else
		jsr minus
	fi
fi

jsr save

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

load_nums:
	ldi r0, a
	ld r0, r0
	
	ldi r1, a+1
	ld r1, r1
	
	ldi r2, b
	ld r2, r2
	
	ldi r3, b+1
	ld r3, r3
	rts

save:
	ldi r2, ans
	st r2, r0
	ldi r2, ans+1
	st r2, r1

plus:
	add r2, r0
	addc r3, r1
	
	rts
	
minus:
	not r3
	sub r0, r2
	addc r1, r3
	
	move r2, r0
	move r3, r1
		
	rts

INPUTS>
a:    dc  0xf1,0x08   # replace two bytes by your choice of bit-srings for testing
b:    dc  0xfc,0x38   # replace two bytes by your choice of bit-srings for testing

ENDINPUTS>

ans:  ds 2      # two byte reserved for the result
end


