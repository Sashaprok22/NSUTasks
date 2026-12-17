asect  0x00

# =================================
# INSERT YOUR CODE BELOW
# Executable instructions only
# No dc or ds pseudo-instructions
# Do not include a halt instruction: that has been done already (below)
# ---------------------------------------------------------------------

ldi r0, x
ld r0, r0
push r0

ldi r1, 4
ldi r3, 1
while
	tst r1
stays nz
	push r0
	move r0, r2
	shr r2
	xor r0, r2
	not r2
	
	ldi r0, 1
	and r0, r2
	and r2, r3
	pop r0
	shr r0
	shr r0
	dec r1
wend

if
	tst r3
is nz
	ldi r1, ans
	pop r0
	st r1, r0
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
x:    dc 0b00110011
ENDINPUTS>

ans:  ds 1     # one byte reserved for the result
end

