; lib911 thunks (generated). Stock 0x105441f2..0x10545fxx IS Softune's lib911, linked into the firmware: each
; routine below was located there byte for byte (differences: relocated address words only). The decompiled C
; copies are gone; each tree name jumps to the library routine, which the linker pulls from lib911.lib -- the
; same code stock runs. LDI:32 + JMP keeps every argument register and the stack, so variadic calls and calls
; through vtables or function pointers work unchanged. The library's RAM data (INIT) is placed where stock
; linked it (link.mk: -sc INIT=0x80014a60).
; The string/memory/conversion routines are called by their C names (funcs.h macros); only the
; arithmetic helpers and the variadic sprintf/sscanf keep a thunk.
; Final form: call sites written as native C (double / float / string ops), each compiler emitting its own
; runtime calls (fcc: lib911, gcc fr30: libgcc soft-float) -- task #7.
	.PROGRAM	lib911_thunks
	.SECTION	CODE, CODE, ALIGN=2
	.IMPORT	__subd
	.IMPORT	__addd
	.IMPORT	__subf
	.IMPORT	__addf
	.IMPORT	__cmpd
	.IMPORT	__cmpf
	.IMPORT	__divd
	.IMPORT	__divf
	.IMPORT	__dtof
	.IMPORT	__dtoi
	.IMPORT	__ftod
	.IMPORT	__ftoi
	.IMPORT	__muld
	.IMPORT	__mulf
	.IMPORT	__udivi
	.IMPORT	__uitod
	.IMPORT	__uitof
	.IMPORT	__umodi
	.IMPORT	__opdconvm
	.IMPORT	_sprintf
	.IMPORT	_sscanf
	.IMPORT	__opconv
	.GLOBAL	_compare_64_bit_integers
_compare_64_bit_integers:			; = __subd
	LDI:32	#__subd, R12
	JMP	@R12
	.GLOBAL	_add_two_64_bit_integers
_add_two_64_bit_integers:			; = __addd
	LDI:32	#__addd, R12
	JMP	@R12
	.GLOBAL	_compare_signed_fixed_point
_compare_signed_fixed_point:			; = __subf
	LDI:32	#__subf, R12
	JMP	@R12
	.GLOBAL	_multiply_fixed_point_values_10544412
_multiply_fixed_point_values_10544412:			; = __addf
	LDI:32	#__addf, R12
	JMP	@R12
	.GLOBAL	_compute_lens_fw_block_offset_10544502
_compute_lens_fw_block_offset_10544502:			; = __cmpd
	LDI:32	#__cmpd, R12
	JMP	@R12
	.GLOBAL	_pack_lens_fw_update_word
_pack_lens_fw_update_word:			; = __cmpf
	LDI:32	#__cmpf, R12
	JMP	@R12
	.GLOBAL	_multiply_fixed_point_values_105445a2
_multiply_fixed_point_values_105445a2:			; = __divd
	LDI:32	#__divd, R12
	JMP	@R12
	.GLOBAL	_compare_version_fields
_compare_version_fields:			; = __divf
	LDI:32	#__divf, R12
	JMP	@R12
	.GLOBAL	_encode_float32_to_fixed_point
_encode_float32_to_fixed_point:			; = __dtof
	LDI:32	#__dtof, R12
	JMP	@R12
	.GLOBAL	_normalize_fixed_point_value_105448ac
_normalize_fixed_point_value_105448ac:			; = __dtoi
	LDI:32	#__dtoi, R12
	JMP	@R12
	.GLOBAL	_convert_signed_byte_to_unsigned
_convert_signed_byte_to_unsigned:			; = __ftod
	LDI:32	#__ftod, R12
	JMP	@R12
	.GLOBAL	_count_leading_zeros
_count_leading_zeros:			; = __ftoi
	LDI:32	#__ftoi, R12
	JMP	@R12
	.GLOBAL	_multiply_two_floats
_multiply_two_floats:			; = __muld
	LDI:32	#__muld, R12
	JMP	@R12
	.GLOBAL	_compute_float_division
_compute_float_division:			; = __mulf
	LDI:32	#__mulf, R12
	JMP	@R12
	.GLOBAL	_unsigned_divide
_unsigned_divide:			; = __udivi
	LDI:32	#__udivi, R12
	JMP	@R12
	.GLOBAL	_compute_lens_fw_crc32
_compute_lens_fw_crc32:			; = __uitod
	LDI:32	#__uitod, R12
	JMP	@R12
	.GLOBAL	_compute_log2_index
_compute_log2_index:			; = __uitof
	LDI:32	#__uitof, R12
	JMP	@R12
	.GLOBAL	_compute_modulo_10544c28
_compute_modulo_10544c28:			; = __umodi
	LDI:32	#__umodi, R12
	JMP	@R12
	.GLOBAL	_increment_decimal_string
_increment_decimal_string:			; = __opdconvm
	LDI:32	#__opdconvm, R12
	JMP	@R12
	.GLOBAL	_format_string_to_buffer_10545140
_format_string_to_buffer_10545140:			; = _sprintf
	LDI:32	#_sprintf, R12
	JMP	@R12
	.GLOBAL	_count_lens_fw_update_chars
_count_lens_fw_update_chars:			; = _sscanf
	LDI:32	#_sscanf, R12
	JMP	@R12
	.GLOBAL	_format_value_into_buffer
_format_value_into_buffer:			; = __opconv
	LDI:32	#__opconv, R12
	JMP	@R12
	.END
