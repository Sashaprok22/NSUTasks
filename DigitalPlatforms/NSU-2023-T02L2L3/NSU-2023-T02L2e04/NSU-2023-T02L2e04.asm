asect  0x00

# =================================
# INSERT YOUR CODE BELOW
# Executable instructions only
# No dc or ds pseudo-instructions
# Do not include a halt instruction: that has been done already (below)
# ---------------------------------------------------------------------

ldi r0, x
ld r0, r0

move r0, r1
shr r1
shr r1
xor r0, r1
not r1

move r0, r2
shl r2
shl r2
xor r0, r2

and r1, r2
ldi r3, 0b00010000
and r3, r2

ldi r3, ans
if
	tst r2
is z
	st r3, r0
else
	ldi r1, 0b01000000
	and r0, r1
	if
		tst r1
	is z
		ldi r1, 0b01000000
		or r1, r0
	else
		ldi r1, 0b10111111
		and r1, r0
	fi
	
	ldi r1, 0b00000100
	and r0, r1
	if
		tst r1
	is z
		ldi r1, 0b00000100
		or r1, r0
	else
		ldi r1, 0b11111011
		and r1, r0
	fi
	
	st r3, r0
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
# (different bit-strings placed at addresses a, x, y and z)
# ---------------------------------------------------------------------

INPUTS>
x:    dc 0b11111111
ENDINPUTS>

ans:  ds 1     # one byte reserved for the result
end

