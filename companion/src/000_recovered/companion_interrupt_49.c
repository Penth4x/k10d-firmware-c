/* @k10d companion_interrupt_49 @ 0x000cc260
 * Interrupt handler, vector 49: when bit 0 of 0x3c022 is set it re-initialises and RESTARTS the main loop (stock: SP = 0x3fffc, jmp 0xe3c7c), abandoning the interrupt frame like stock does.
 * Recovered from stock: Ghidra folded this entry into the preceding function and emitted no C.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

__interrupt void companion_interrupt_49(void)
{
  __set_il(0x10);
  if (BITS8(0x3c022).b0) {
    set_two_globals_to_constants();
    clear_state_flags_and_call_initializers();
    reset_state_flags_and_call_initializers_000cd9de();
    __asm("\tLDI:32\t#0x0003FFFC, R15");
    __asm("\tLDI:32\t#_companion_main_resume, R0");
    __asm("\tJMP\t@R0");
  }
}
