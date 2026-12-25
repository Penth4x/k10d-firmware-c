/* @k10d companion_interrupt_59 @ 0x000cbfe4
 * Interrupt handler, vector 59.
 * Recovered from stock: Ghidra folded this entry into the preceding function and emitted no C.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

__interrupt void companion_interrupt_59(void)
{
  int v;
  __set_il(0x10);
  BITS8(0xef).b6 = 0;
  BITS8(0x3ce03).b3 = 0;
  sm_update_state_flags_and_counters();
  if (BITS8(0x3ce03).b2) {
    if (BITS8(0x3ce03).b4) {
      IO16(0x5e) = 0xd12;
      BITS8(0x5f).b0 = 1;
      IO16(0x58) = 0xffff;
      sm_clear_bit1_of_dat_0003ce01();
    }
    else {
      if (BITS8(0x3ce01).b1) {
        sm_call_with_shifted_dat_bit();
        v = sm_extract_shifted_nibble();
        IO16(0x3ce2a) = (unsigned short)(v + IO16(0xe6));
      }
      sm_update_byte_flags_and_counters(IO16(0xe6));
    }
  }
}
