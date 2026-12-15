/* @k10d select_indexed_value @ 0x000c6d92
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Selects a value from one of two 16-entry tables based on two flag bits and stores it in
 *   a global variable.
 * summary:
 *   The function checks bit 0 of DAT_0003c022 and bit 1 of DAT_0003f327. If the first flag
 *   is clear, it writes 0 to DAT_0003c4a3. Otherwise, it uses the lower 4 bits of
 *   DAT_0003c080 as an index to select a value from either the table at 0x000fa110 or
 *   0x000fa120, depending on the second flag, and stores the result in DAT_0003c4a3. No
 *   other side effects are visible.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void select_indexed_value(void)

{
  if ((BITS8(0x3c022).b0 == 0)) {
    IO8(0x3c4a3) = 0;
  }
  else if ((BITS8(0x3f327).b1 == 0)) {
    IO8(0x3c4a3) = ((uint8_t *)&DAT_000fa120)[IO8(0x3c080) & 0xf];
  }
  else {
    IO8(0x3c4a3) = ((uint8_t *)&DAT_000fa110)[IO8(0x3c080) & 0xf];
  }
  return;
}
