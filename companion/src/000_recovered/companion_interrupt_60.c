/* @k10d companion_interrupt_60 @ 0x000cc05e
 * Interrupt handler, vector 60.
 * Recovered from stock: Ghidra folded this entry into the preceding function and emitted no C.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

__interrupt void companion_interrupt_60(void)
{
  unsigned short base;
  __set_il(0x10);
  BITS8(0xef).b7 = 0;
  if (BITS8(0x3ce03).b2) {
    if (BITS8(0x3ce01).b2) {
      sm_clear_flag_if_check_zero();
    }
    else {
      sm_clear_flag_if_check_zero();
      if (BITS8(0x3ce03).b5) {
        sm_call_with_shifted_dat_bit();
        base = IO16(0xe4);
        IO16(0x3ce2a) = (unsigned short)(base + sm_extract_shifted_nibble());
        IO16(0xe4) = IO16(0x3ce2a);
        BITS8(0xef).b1 = 1;
      }
      else {
        BITS8(0x3ce03).b3 = 0;
        if ((int)(IO8(0x3ce03) & 3) <= 1 || (!BITS8(0x3ce08).b2 && !BITS8(0x3ce01).b4)) {
          BITS8(0x3ce03).b5 = 1;
        }
      }
    }
  }
}
