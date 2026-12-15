/* @k10d update_status_flags_000f41ac @ 0x000f41ac
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates multiple byte-level status flags based on current state conditions.
 * summary:
 *   The function clears two flags, then conditionally sets or clears specific bits in
 *   several status bytes (DAT_0003c4d7, DAT_0003c4df, DAT_0003c4d6, DAT_0003c491,
 *   DAT_0003c48b) based on the values of other status registers. It calls
 *   compute_state_and_update_flags and four other functions
 *   (select_table_by_masked_index_000c6d7a, select_table_entry_by_mask,
 *   select_table_by_masked_index_000c6d4a, select_indexed_value) at the end.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_status_flags_000f41ac(void)

{
  byte bVar1;
  
  IO8(0x3c4de) = 0;
  IO8(0x3c4df) = 0;
  if (((BITS8(0x3c4d6).b0 != 0)) && ((BITS8(0x3c412).b0 != 0))) {
    if (IO8(0x3c3a2) == '\0') {
      IO8(0x3c4d7) = IO8(0x3c4d7) & 0xef | 0x20;
    }
    else {
      IO8(0x3c4d7) = IO8(0x3c4d7) & 0xdf | 0x10;
    }
  }
  compute_state_and_update_flags();
  if (((BITS8(0x3c036).b7 == 0)) && ((IO8(0x3c393) & 0x10) == 0)) {
    if (IO8(0x3c440) == '\x01') {
      bVar1 = IO8(0x3c4df) & 0xdf;
    }
    else if ((BITS8(0x3c4de).b0 == 0)) {
      bVar1 = IO8(0x3c4df) | 0x20;
      if ((IO8(0x3c440) == '\x11') && ((IO8(0x3c4df) & 8) != 0)) {
        bVar1 = IO8(0x3c4df) & 0xdf;
      }
    }
    else {
      bVar1 = IO8(0x3c4df) & 0xdf;
    }
    IO8(0x3c4df) = bVar1;
    if (((((IO8(0x3f326) & 0x10) != 0) && ((IO8(0x3c4df) & 0x20) != 0)) &&
        (((BITS8(0x3c000).b1 == 0) || ((BITS8(0x3c410).b2 == 0))))) && ((BITS8(0x3c4d0).b0 == 0))) {
      IO8(0x3c44c) = 0;
      IO8(0x3c450) = 0;
    }
  }
  if ((((((IO8(0x3c4df) & 0x20) == 0) && ((IO8(0x3c393) & 0x10) == 0)) &&
       ((BITS8(0x3c000).b7 == 0))) &&
      (((BITS8(0x3c4de).b5 == 0) && (((BITS8(0x3c000).b1 == 0) || ((BITS8(0x3c410).b2 == 0))))))) &&
     ((IO8(0x3c393) & 0x10) == 0)) {
    IO8(0x3c48b) = 0x40;
  }
  if ((((IO8(0x3f326) & 1) == 0) || ((BITS8(0x3c000).b0 != 0))) || ((BITS8(0x3c035).b3 != 0))) {
    if ((((IO8(0x3f326) & 1) != 0) && ((BITS8(0x3c000).b7 == 0))) && ((BITS8(0x3c035).b2 == 0))) {
      BITS8(0x3c4d6).b3 = 1;
    }
  }
  else {
    BITS8(0x3c491).b0 = 1;
  }
  select_table_by_masked_index_000c6d7a();
  select_table_entry_by_mask();
  select_table_by_masked_index_000c6d4a();
  select_indexed_value();
  return;
}
