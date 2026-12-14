/* @k10d clear_flag_if_state_in_set @ 0x000c54f0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears two specific bits in two byte globals if a state byte holds one of four values.
 * summary:
 *   Checks if DAT_0003c492 equals 0x0e, 0x14, 0x07, or 0x13. If true, sets DAT_0003c493 to
 *   0xff, clears bit 1 (0x02) of DAT_0003c4de, and clears bit 1 (0x02) of DAT_0003c588. No
 *   callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void clear_flag_if_state_in_set(void)

{
  if ((((IO8(0x3c492) == '\x0e') || (IO8(0x3c492) == '\x14')) || (IO8(0x3c492) == '\a')) ||
     (IO8(0x3c492) == '\x13')) {
    IO8(0x3c493) = 0xff;
    IO8(0x3c4de) = IO8(0x3c4de) & 0xef;
    IO8(0x3c588) = IO8(0x3c588) & 0xdf;
  }
  return;
}
