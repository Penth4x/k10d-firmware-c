/* @k10d companion_interrupt_42 @ 0x000cc0de
 * Interrupt handler, vector 42.
 * Recovered from stock: Ghidra folded this entry into the preceding function and emitted no C.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

__interrupt void companion_interrupt_42(void)
{
  unsigned short lim;
  __set_il(0x10);
  sm_clear_bit_and_toggle_flag();
  if (BITS8(0x3ce03).b2) {
    IO16(0x3ce28) = IO16(0xd4);
    lim = (unsigned short)((unsigned short)(IO8(0x3f2ce) + IO8(0x3f2c5)) + IO16(0x3ce78));
    if (!BITS8(0x3ce07).b3 &&
        (int)IO16(0x3ce28) >= (int)IO8(0x3f2d1) &&
        (int)IO16(0x3ce32) >= (int)lim &&
        (int)IO16(0x5a) < (int)lim) {
      BITS8(0x3ce03).b7 = 1;
    }
    if (BITS8(0x5f).b2) {
      IO16(0x58) = 0xfffe;
      IO16(0x5e) = 0xd12;
      BITS8(0x5f).b0 = 1;
      IO16(0x58) = 0xffff;
      sm_clear_bit1_of_dat_0003ce01();
    }
    else {
      if (BITS8(0x3ce01).b2 && BITS8(0x3ce03).b1) {
        sm_compute_clamped_delta();
      }
      if (sm_advance_state_machine_counter() != 0) {
        sm_check_flags_and_dispatch();
        BITS8(0x3ce03).b5 = 0;
      }
      sm_update_buffer_state_flags();
      BITS8(0x3ce08).b2 = 0;
      sm_update_byte_flags_and_counters(0);
    }
  }
}
