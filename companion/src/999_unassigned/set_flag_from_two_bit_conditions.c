/* @k10d set_flag_from_two_bit_conditions @ 0x000c37b8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets DAT_0003c564 to 0x80, 0x74, or calls select_and_store_value_000c3b8e based on bits
 *   of DAT_0003c4de and DAT_0003c4df.
 * summary:
 *   Checks bit 0 of DAT_0003c4de and bit 3 of DAT_0003c4df. If bit 0 of DAT_0003c4de is
 *   set, writes 0x74 to DAT_0003c564. If bit 0 is clear and bit 3 of DAT_0003c4df is clear,
 *   calls select_and_store_value_000c3b8e. If bit 0 is clear and bit 3 of DAT_0003c4df is
 *   set, writes 0x80 to DAT_0003c564. The role of the DAT globals and the callee is not
 *   determinable from the provided information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void set_flag_from_two_bit_conditions(void)

{
  if ((BITS8(0x3c4de).b0 == 0)) {
    if ((BITS8(0x3c4df).b3 == 0)) {
      select_and_store_value_000c3b8e();
    }
    else {
      IO8(0x3c564) = 0x80;
    }
  }
  else {
    IO8(0x3c564) = 0x74;
  }
  return;
}
