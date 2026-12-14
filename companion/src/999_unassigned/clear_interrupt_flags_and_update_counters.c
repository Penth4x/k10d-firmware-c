/* @k10d clear_interrupt_flags_and_update_counters @ 0x000ea250
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears specific bits in global status registers and increments several counter
 *   variables.
 * summary:
 *   The function calls FUN_000d5820, then performs bitwise operations on multiple global
 *   variables (DAT_0003c023, bRam00000000, DAT_0000000a, etc.) to clear or set specific
 *   flags. It also moves the value from DAT_00000420 to DAT_0003c274 and resets
 *   DAT_00000420 to zero. The role of the specific flags and counters is not determinable
 *   from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* stock 0xea250: save PS to 0x3c014 (the restore is elsewhere), mask interrupts, park port 0x420, then set the
   port pins with SEPARATE bit instructions -- port 0 is driven edge by edge (0x77 -> 0x73 -> 0x71 -> ...); Ghidra
   merged them into one mask store and dropped the PS save and the interrupt mask. */
void clear_interrupt_flags_and_update_counters(void)
{
  FUN_000d5820();
  BITS8(0x3c023).b6 = 0;
  __asm("\tST\tPS, @-R15");
  __asm("\tLD\t@R15+, R0");
  __asm("\tLDI:32\t#0x0003C014, R1");
  __asm("\tST\tR0, @R1");
  __DI();
  IO8(0x3c274) = IO8(0x420);
  IO8(0x420) = 0;
  BITS8(0x0).b2 = 0;
  BITS8(0x0).b1 = 0;
  BITS8(0x0).b0 = 1;
  BITS8(0xa).b0 = 1;
  BITS8(0x40a).b0 = 1;
  BITS8(0x400).b0 = 0;
  BITS8(0x2).b2 = 1;
}
