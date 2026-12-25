/* @k10d reset_status_flags @ 0x000c8b92
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears a block of status bytes and recomputes specific flag bits from other global
 *   variables.
 * summary:
 *   The function zeroes out a sequence of bytes starting at DAT_0003c370, preserving only
 *   bits 3 and 4 of DAT_0003c37d. It calls a series of unknown helper functions
 *   (compute_state_from_mode_index through cc_update_two_flag_bits). It then updates
 *   DAT_0003c373 and DAT_0003c37d based on the ae_values of DAT_0003c037, DAT_0003c464,
 *   DAT_0003c467, DAT_0003c07e, DAT_0003c4d7, and DAT_0003c4a3. The specific meaning of
 *   these flags and the helper functions is not determinable from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void reset_status_flags(void)

{
  IO8(0x3c370) = 0;
  IO8(0x3c371) = 0;
  IO8(0x3c372) = 0;
  IO8(0x3c373) = 0;
  IO16(0x3c374) = 0;
  IO8(0x3c376) = 0;
  IO8(0x3c377) = 0;
  IO8(0x3c378) = 0;
  IO8(0x3c379) = 0;
  IO8(0x3c37a) = 0;
  IO8(0x3c37b) = 0;
  IO8(0x3c37c) = 0;
  IO8(0x3c37d) = IO8(0x3c37d) & 0x18;
  IO8(0x3c37e) = 0;
  compute_state_from_mode_index();
  set_status_flags_from_conditions();
  pack_status_byte_fields();
  cc_accumulate_status_flags();
  cc_map_mode_index_to_flags();
  cc_update_status_flags();
  cc_compute_shifted_value();
  if ((IO8(0x3c037) & 0x3f) >> 4 == 1) {
    IO8(0x3c373) = 0;
  }
  else if ((BITS8(0x3c037).b4 == 0)) {
    IO8(0x3c373) = 1;
  }
  else {
    IO8(0x3c373) = 2;
  }
  if (IO8(0x3c464) != '\0') {
    if (IO8(0x3c464) == '\x01') {
      IO8(0x3c373) = IO8(0x3c373) | 0x20;
    }
    else {
      IO8(0x3c373) = IO8(0x3c373) | 0x10;
    }
  }
  if (IO8(0x3c467) == '\0') {
    IO16(0x3c374) = 0;
  }
  else {
    IO16(0x3c374) = (undefined2)(1 << (IO8(0x3c467) - 1U & 0xf));
  }
  cc_pack_two_byte_fields();
  if ((BITS8(0x3c07e).b2 == 0)) {
    IO8(0x3c37d) = IO8(0x3c37d) & 0x7f;
  }
  else {
    IO8(0x3c37d) = IO8(0x3c37d) | 0x80;
  }
  cc_update_two_flag_bits();
  if (((BITS8(0x3c4d7).b4 != 0)) || ((BITS8(0x3c4d7).b5 != 0))) {
    IO8(0x3c37d) = IO8(0x3c37d) & 0xe7 | (IO8(0x3c3a2) & 3) << 3;
  }
  IO8(0x3c37d) = IO8(0x3c37d) & 0x9f | (IO8(0x3c4a3) & 3) << 5;
  return;
}
