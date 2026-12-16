asect  0x00

# =================================
# INSERT YOUR CODE BELOW
# Executable instructions only
# No dc or ds pseudo-instructions
# Do not include a halt instruction: that has been done already (below)
# ---------------------------------------------------------------------

ldi r0, x
ld r0, r0

if
	tst r0
is z
	ldi r1, ans
	ldi r0, 99
	st r1, r0
else
	if
		ldi r1, 1
		and r0, r1
		tst r1
	is z
		ldi r1, 2
	else
		ldi r1, 1
	fi
	
	if
		tst r0
	is mi
		neg r1
	fi
	
	ldi r0, ans
	st r0, r1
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

INPUTS>
x:    dc  -17   # replace -18 by your choice of integers for testing
ENDINPUTS>

ans:  ds 1      # one byte reserved for the result
end


