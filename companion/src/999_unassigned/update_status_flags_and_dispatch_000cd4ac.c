/* @k10d update_status_flags_and_dispatch_000cd4ac @ 0x000cd4ac
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Updates several bit flags in DAT_0003ce07 and DAT_0003ce09 based on conditions in
 *   DAT_0003c1eb and DAT_0003ce00, then calls merge_mask_bits_and_notify.
 * summary:
 *   The function manipulates bits in DAT_0003ce07 (bit 6) and DAT_0003ce09 (bit 1)
 *   depending on the state of DAT_0003c1eb, DAT_0003ce00, DAT_0003ce06, and DAT_0003c028.
 *   It also copies _DAT_0003ce6e to _DAT_0003ce6a under certain conditions. It calls
 *   dispatch_mode_transition_000dfc72 with a computed bit test on DAT_0003ce07, and finally
 *   calls merge_mask_bits_and_notify with _DAT_0003ce6a and a flag (0 or 1).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_status_flags_and_dispatch_000cd4ac(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if ((IO8(0x3c1eb) & 2) == 0) {
    if (((IO8(0x3ce06) & 0x10) == 0) || ((IO8(0x3ce00) & 0x20) != 0)) {
      if ((IO8(0x3ce09) & 2) != 0) {
        dispatch_mode_transition_000dfc72(2,-1 < (int)((uint)IO8(0x3ce07) << 0x19));
      }
    }
    else {
      if ((IO8(0x3c028) & 1) == 0) {
        IO8(0x3c4bf) = IO8(0x3c4bf) & 0xf7;
      }
      else {
        IO8(0x3c4bf) = IO8(0x3c4bf) | 8;
      }
      if ((IO8(0x3c028) & 1) == 0) {
        IO8(0x3ce07) = IO8(0x3ce07) & 0xbf;
      }
      else {
        IO8(0x3ce07) = IO8(0x3ce07) | 0x40;
      }
      IO16(0x3ce6a) = IO16(0x3ce6e);
    }
    IO8(0x3ce09) = IO8(0x3ce09) & 0xfd;
    if ((((IO8(0x3ce00) & 0x40) != 0) && ((IO8(0x3ce06) & 0x20) == 0)) &&
       ((IO8(0x3c022) & 0x10) == 0)) {
      uVar1 = 1;
    }
  }
  else {
    dispatch_mode_transition_000dfc72(2,-1 < (int)((uint)IO8(0x3ce07) << 0x19));
    if ((IO8(0x3c1eb) & 0x20) == 0) {
      IO8(0x3ce07) = IO8(0x3ce07) & 0xbf;
    }
    IO8(0x3ce09) = IO8(0x3ce09) & 0xfd;
    if (IO16(0x3ce6a) == 0) {
      IO16(0x3ce6a) = IO16(0x3ce6e);
    }
    IO16(0x3ce6c) = IO16(0x3ce6a);
  }
  merge_mask_bits_and_notify(IO16(0x3ce6a),uVar1);
  return;
}
