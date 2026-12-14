/* @k10d clear_status_flags_and_reset_counters @ 0x000e166c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears specific bits in global status registers and resets several counter/flag
 *   variables to zero.
 * summary:
 *   The function performs a series of bitwise AND operations on global variables
 *   (DAT_00000400, bRam00000000) to clear specific bits (0x05 and 0x40 respectively). It
 *   also sets several other global variables (DAT_00000067, DAT_00000420, DAT_00000060) to
 *   0 and initializes DAT_00000063 and DAT_00000062 to specific values. It calls
 *   FUN_000e32ec and update_ram_byte_bits with constant arguments, likely to reset internal
 *   state or hardware registers. The logic involving DAT_00000484 and the stack appears to
 *   be a complex bit-manipulation or state-check sequence that writes a result to
 *   _DAT_0003c014, but the primary observable side effect is the clearing of flags in the
 *   global variables.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* stock 0xe166c: (clock mode 2: settle), save PS to 0x3c014 and mask interrupts (restored by 0xe1dda / 0xe16d8),
   select channel 0x10/0x1f, set up the serial unit at 0x60-0x67, release the port pins bit by bit */
void clear_status_flags_and_reset_counters(void)
{
  if ((IO8(0x484) & 3) == 2) {
    busy_wait_on_mode_flag(0xa5);
  }
  __asm("\tST\tPS, @-R15");
  __asm("\tLD\t@R15+, R0");
  __asm("\tLDI:32\t#0x0003C014, R1");
  __asm("\tST\tR0, @R1");
  __DI();
  FUN_000e32ec(0x10);
  update_ram_byte_bits(0x1f);
  IO8(0x67) = 0;
  IO8(0x63) = 0xb8;
  IO8(0x62) = 0x13;
  IO8(0x60) = 0;
  IO8(0x420) = 0;
  BITS8(0x400).b0 = 0;
  BITS8(0x400).b2 = 0;
  BITS8(0x0).b6 = 0;
}
