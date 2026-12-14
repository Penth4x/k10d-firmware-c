/* @k10d clear_flag_bits_and_call_two_routines @ 0x000f607c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Conditionally clears specific bits in three global byte variables, then calls two other
 *   functions.
 * summary:
 *   The function checks bit 0 of DAT_0003c022 and, if clear, masks off bit 0 of
 *   DAT_0003c58c, bit 2 of DAT_0003c58b, and bit 0 of DAT_0003c18e. It then checks bit 0 of
 *   DAT_0003c036 and, if clear, masks off bit 0 of DAT_0003c58c again. Finally, it calls
 *   set_bit1_of_dat_0003c4b3 and set_bit2_of_dat_0003c4bf. The roles of the DAT globals and
 *   the two callees are unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void clear_flag_bits_and_call_two_routines(void)

{
  if ((IO8(0x3c022) & 1) == 0) {
    IO8(0x3c58c) = IO8(0x3c58c) & 0xfe;
    IO8(0x3c58b) = IO8(0x3c58b) & 0xe9;
    IO8(0x3c18e) = IO8(0x3c18e) & 0xfe;
  }
  if ((IO8(0x3c036) & 1) == 0) {
    IO8(0x3c58c) = IO8(0x3c58c) & 0xfe;
  }
  set_bit1_of_dat_0003c4b3();
  set_bit2_of_dat_0003c4bf();
  return;
}
