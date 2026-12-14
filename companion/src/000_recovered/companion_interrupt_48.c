/* @k10d companion_interrupt_48 @ 0x000eccbe
 * Interrupt handler, vector 48.
 * Recovered from stock: Ghidra folded this entry into the preceding function and emitted no C.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

__interrupt void companion_interrupt_48(void)
{
  IO16(0xce) = 0;
  IO16(0xc8) = 0x7d0;
  IO16(0xce) = 0x41a;
  BITS8(0xcf).b0 = 1;
  set_three_byte_flags_000ecde4();
  update_status_flags_and_counters_000de274(0x3e8);
}
