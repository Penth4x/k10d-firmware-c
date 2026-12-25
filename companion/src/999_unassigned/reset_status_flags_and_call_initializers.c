/* @k10d reset_status_flags_and_call_initializers @ 0x000c8a7c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears a block of status bytes at 0x3c370, calls ten unknown initializers, and updates
 *   bitfields in 0x3c37d based on other globals.
 * summary:
 *   The function zeroes 14 bytes starting at DAT_0003c370, preserving bits 3 and 4 of
 *   DAT_0003c37d. It then calls a sequence of ten functions (compute_state_from_mode_index
 *   through cc_update_two_flag_bits) with no arguments. It sets a bit in _DAT_0003c374 based
 *   on DAT_0003c467, and modifies bits in DAT_0003c37d based on DAT_0003c07e, DAT_0003c4d7,
 *   DAT_0003c3a2, and DAT_0003c4a3. The specific roles of the callees and the meaning of
 *   the status bits are not determinable from the provided information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void reset_status_flags_and_call_initializers(void)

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
  cc_compute_status_flag_bits();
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
  if (((IO8(0x3c4d7) & 0x10) != 0) || ((IO8(0x3c4d7) & 0x20) != 0)) {
    IO8(0x3c37d) = IO8(0x3c37d) & 0xe7 | (IO8(0x3c3a2) & 3) << 3;
  }
  IO8(0x3c37d) = IO8(0x3c37d) & 0x9f | (IO8(0x3c4a3) & 3) << 5;
  return;
}
