/* @k10d check_two_short_pairs_equal @ 0x1037389a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Compares two pairs of 16-bit values from an object and returns 1 if they differ, else
 *   calls a helper.
 * summary:
 *   Reads two shorts from the object at offsets 0x30 and 0x32, and two more from the
 *   pointer stored at offset 0x34 (at +4 and +6). If both pairs are equal, it calls
 *   poll_and_update_state_entry with the object and r5; otherwise it returns 1. The result
 *   of the helper call is returned in the equal case.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t check_two_short_pairs_equal(cls_105584bc *obj)

{
  uint32_t result;
  uint32_t caller_r5;

  if ((*(short *)((int)obj->field_0x34 + 4) == *(short *)((int)obj + 0x30)) &&
      (*(short *)((int)obj->field_0x34 + 6) == *(short *)((int)obj + 0x32))) {
    result = poll_and_update_state_entry(obj, caller_r5);
  }
  else {
    result = 1;
  }
  return result;
}
