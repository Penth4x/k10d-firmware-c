/* @k10d update_state_flags_and_call_helpers @ 0x000d5052
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Sets bits in DAT_0003cd2c and DAT_0003cbb7 based on flags in DAT_0003f258/f25a, and
 *   conditionally calls helper functions with _DAT_0003cc88/cc8c.
 * summary:
 *   The function reads low bits of DAT_0003f258 and checks various bit flags in
 *   DAT_0003f25a, DAT_0003cbd3, and DAT_0003ce06. It conditionally calls
 *   reverse_ushort_array_in_place, shift_and_accumulate_short_array, and
 *   shift_and_average_ushort_array with parameters derived from _DAT_0003cc88 and
 *   _DAT_0003cc8c, setting specific bits in DAT_0003cd2c and DAT_0003cbb7. Finally, it
 *   calls copy_two_byte_words_from_offset if bit 0 of DAT_0003cd2c is clear.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_state_flags_and_call_helpers(void)

{
  byte bVar1;
  byte bVar2;
  
  bVar1 = IO8(0x3f258) & 3;
  bVar2 = IO8(0x3f258) & 3;
  BITS8(0x3cb9b).b7 = 0;
  IO8(0x3cd2c) = IO8(0x3cd2c) & 0xf8;
  if (((((BITS8(0x3f25a).b3 != 0)) && ((IO8(0x3cbd3) & 0xf) != 0)) &&
      (((BITS8(0x3ce06).b3 == 0) || ((BITS8(0x3ce06).b2 == 0))))) || ((BITS8(0x3f25a).b4 != 0))) {
    reverse_ushort_array_in_place(1,IO32(0x3cc88),0x6f8);
    reverse_ushort_array_in_place(1,IO32(0x3cc8c),0x6f8);
    IO8(0x3cd2c) = IO8(0x3cd2c) | 3;
  }
  if (bVar1 != 0) {
    BITS8(0x3cbb7).b0 = 1;
    if ((((2 < (IO8(0x3cbd3) & 0xf)) && ((BITS8(0x3ce01).b5 == 0))) &&
        ((BITS8(0x3f25a).b6 != 0))) || ((BITS8(0x3f25a).b7 != 0))) {
      shift_and_accumulate_short_array((int)(1),(ushort *)(IO32(0x3cc88)));
      shift_and_accumulate_short_array((int)(1),(ushort *)(IO32(0x3cc8c)));
      IO8(0x3cd2c) = IO8(0x3cd2c) | 5;
    }
    shift_and_average_ushort_array((int)(1),(ushort *)(IO32(0x3cc88)));
    shift_and_average_ushort_array((int)(1),(ushort *)(IO32(0x3cc8c)));
    IO8(0x3cd2c) = IO8(0x3cd2c) | 5;
  }
  if (((BITS8(0x3ce01).b5 == 0)) && (1 < (IO8(0x3cbd3) & 0xf))) {
    if (1 < bVar2) {
      BITS8(0x3cbb7).b1 = 1;
      shift_and_average_ushort_array((int)(2),(ushort *)(IO32(0x3cc88)));
      shift_and_average_ushort_array((int)(2),(ushort *)(IO32(0x3cc8c)));
    }
    if ((((BITS8(0x3ce06).b3 == 0)) && (2 < (IO8(0x3cbd3) & 0xf))) && (2 < bVar2)) {
      BITS8(0x3cbb7).b2 = 1;
      shift_and_average_ushort_array((int)(4),(ushort *)(IO32(0x3cc88)));
      shift_and_average_ushort_array((int)(4),(ushort *)(IO32(0x3cc8c)));
    }
  }
  if ((IO8(0x3cd2c) & 1) == 0) {
    copy_two_byte_words_from_offset(IO32(0x3cc88),IO32(0x3cc8c));
  }
  return;
}
