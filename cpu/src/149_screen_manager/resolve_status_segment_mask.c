/* @k10d resolve_status_segment_mask @ 0x1046bc7e
 * name: model (proposed by the local model from the decompile, confidence 0.82)
 * unit: 149_screen_manager (unit names are model-proposed)
 * purpose:
 *   Computes the active segment mask for a status-LCD item by ANDing the input with a
 *   global mask and, if needed, reading the item's stored byte.
 * summary:
 *   Reads the global mask bRam105a6938 and ANDs it with arg2. Calls
 *   check_even_value_in_set; if it returns 0, fetches the descriptor for status item 0x2e
 *   via status_item_location, reads the byte at raw_self + 0x1c + offset, ANDs with the
 *   mask, and calls check_even_value_in_set again. Maps specific mask values (2->10,
 *   0x1a->0x18) and defaults to 8 on failure. Used by screen_mgr_render to build per-byte
 *   segment masks for the status LCD.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "screen_manager.h"

byte resolve_status_segment_mask(int raw_self, byte arg2)
{
  ScreenManager *self = (ScreenManager *)(void *)raw_self;
  byte bval1;
  int val2;
  int *iptr3;

  bval1 = bRam105a6938;
  arg2 = arg2 & bval1;
  val2 = check_even_value_in_set((uint32_t)raw_self, (uint32_t)arg2);
  if (val2 == 0) {
    iptr3 = (int *)status_item_location(0x2e);
    arg2 = self->seg_prev[*iptr3] & bval1;
    val2 = check_even_value_in_set(raw_self, arg2);
    if (val2 == 0) {
      arg2 = 8;
    }
    else if (arg2 == 2) {
      arg2 = 10;
    }
    else if (arg2 == 0x1a) {
      arg2 = 0x18;
    }
  }
  else if (arg2 == 2) {
    arg2 = 10;
  }
  else if (arg2 == 0x1a) {
    arg2 = 0x18;
  }
  return arg2;
}
