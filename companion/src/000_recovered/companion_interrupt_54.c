/* @k10d companion_interrupt_54 @ 0x000e3a2c
 * Interrupt handler, vector 54.
 * Recovered from stock: Ghidra folded this entry into the preceding function and emitted no C.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

__interrupt void companion_interrupt_54(void)
{
  BITS8(0x147).b4 = 0;
  if (IO8(0x3c050) != 0) {
    IO8(0x3c050) = IO8(0x3c050) - 1;
  }
  if (IO8(0x3c050) == 0) {
    clear_state_flags_and_notify();
  }
}
