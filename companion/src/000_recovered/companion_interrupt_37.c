/* @k10d companion_interrupt_37 @ 0x000d58b2
 * Interrupt handler, vector 37.
 * Recovered from stock: Ghidra folded this entry into the preceding function and emitted no C.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

__interrupt void companion_interrupt_37(void)
{
  if (IO8(0x5) & 0x01) {
    BITS8(0x3c321).b0 = 1;
    check_state_and_dispatch();
    toggle_bit_and_call_two_routines(0);
    clear_two_flag_bits_and_call();
    if (BITS8(0x3c05d).b3) {
      infinite_loop_000e7a46();
    }
    BITS8(0x3c321).b0 = 0;
  }
  else {
    BITS8(0xd0).b0 = 0;
  }
}
