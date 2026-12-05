; @k10d isr_stub_vec49_basetimer3 @ 0x104912f6  (ISR stub: stm/.../reti, 40 bytes; byte-faithful, B-8)
; One of 43 vector-table ISR stubs (stride 0x28). Catalog had these split 8 bytes late
; (prologue bled into the previous stub) -> re-bounded at the true vector target.
	.SECTION	CODE, CODE, ALIGN=2
	.GLOBAL	_isr_stub_vec49_basetimer3
_isr_stub_vec49_basetimer3:
	.DATA.B	0x8f,0x0c
	.DATA.B	0x8e,0xff
	.DATA.B	0x17,0x84
	.DATA.B	0x17,0x85
	.DATA.B	0x17,0x81
	LDI:32	#_irq_dispatch_prologue, R12
	.DATA.B	0x97,0x1c
	LDI:32	#_irq_dispatch_single, R12
	.DATA.B	0x9f,0x1c
	.DATA.B	0xc1,0xe4
	.DATA.B	0x07,0x81
	.DATA.B	0x07,0x85
	.DATA.B	0x07,0x84
	.DATA.B	0x8c,0xff
	.DATA.B	0x8d,0x30
	.DATA.B	0x97,0x30
	.END
