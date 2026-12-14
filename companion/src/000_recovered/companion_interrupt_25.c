/* @k10d companion_interrupt_25 @ 0x000ed8fc
 * Interrupt handler, vector 25.
 * Recovered from stock: Ghidra folded this entry into the preceding function and emitted no C.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

__interrupt void companion_interrupt_25(void)
{
  if (!BITS8(0x3c1e7).b2) {
    BITS8(0xa).b5 = 1;
    BITS8(0x3c1eb).b4 = 1;
    IO16(0x56) = 0x1000;
  }
  else {
    IO16(0x56) = 0;
    IO16(0x50) = 0x7d0;
    IO16(0x56) = 0x41a;
    BITS8(0x57).b0 = 1;
    set_three_byte_flags_000ecde4();
    update_status_flags_and_counters_000de274(0x3e8);
  }
}
