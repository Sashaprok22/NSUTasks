asect  0x00

# =================================
# INSERT YOUR CODE BELOW
# Executable instructions only
# No dc or ds pseudo-instructions
# Do not include a halt instruction: that has been done already (below)
# ---------------------------------------------------------------------
ldi r0, "A"
ldi r3, 10
sub r0, r3

ldi r0, a
ld r0, r0

ldi r1, 0x0F
and r0, r1

if
	ldi r2, 10
	cmp r1, r2
is ge
	ldi r2, res+1
	add r3, r1
	st r2, r1
else
	ldi r2, res+1
	st r2, r1
fi

ldi r1, 0xF0
and r0, r1
shr r1
shr r1
shr r1
shr r1

if
	ldi r2, 10
	cmp r1, r2
is ge
	ldi r2, res
	add r3, r1
	st r2, r1
else
	ldi r2, res
	st r2, r1
fi


# =================================
# LEAVE THIS PART OF THE FILE ALONE
# Do not change the next two instructions: they must be the last two
# instructions executed by your program.
    ldi r0, res  # Loads the address of your result into r0 for the robot
    halt         # Brings execution to a halt

# =================================
# DATA GOES BELOW
# We have set this up for you, but you will need to test your program by
# compiling and running it several times with different input data values
# (different bit-strings placed at address a)
# ---------------------------------------------------------------------

INPUTS>
a:    dc  0b01101011  # The output for this bit-string should be "E7"
ENDINPUTS>

res:  ds 2             # Two bytes reserved for the result
end


