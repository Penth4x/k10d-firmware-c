; companion CPU reset entry (stock 0xd55ba), written from the stock code instruction for instruction.
; It must be assembly: it sets the stack pointer before any C can run.
;   SP = 0x3fffc; zero RAM 0x3c000..0x3ffff (16 KiB, by words from the top);
;   companion_main(0, 0); then stock calls 0xfffffffe (never reached: main does not return) and spins.
; Real instructions only: FASM aligns .DATA.L to 4 bytes, so an LDI:32 immediate must not be emitted as data.
	.PROGRAM	companion_crt0
	.SECTION	CODE, CODE, ALIGN=2
	.GLOBAL		_companion_reset
	.IMPORT		_companion_main
_companion_reset:
	LDI:32		#0x0003FFFC, R15
	LDI:8		#0, R0
	LDI:20		#0x4000, R1
	LDI:32		#0x0003C000, R13
	CMP		#0, R1
	BEQ		L_zeroed
L_zero:
	ADD2		#-4, R1
	BNE:D		L_zero
	ST		R0, @(R13, R1)
L_zeroed:
	LDI:8		#0, R4
	LDI:32		#_companion_main, R12
	CALL:D		@R12
	LDI:8		#0, R5
	LDI:32		#0xFFFFFFFE, R12
	CALL		@R12
L_spin:
	BRA		L_spin

; PS read / write for C (fcc has __DI/__EI/__set_il but nothing that reads PS). Stock saves PS around its
; critical sections (ST PS,@-R15 ... LD @R15+,PS) and restores exactly what it saved, so a nested section
; does not re-enable interrupts an outer one disabled. The decompile shows them as readPS()/writePS().
	.GLOBAL		_companion_read_ps
	.GLOBAL		_companion_write_ps
_companion_read_ps:
	RET:D
	MOV		PS, R4
_companion_write_ps:
	RET:D
	MOV		R4, PS
	.END
