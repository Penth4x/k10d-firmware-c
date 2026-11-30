/* @k10d cycle_state_value @ 0x10366d6a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 008_mode_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool cycle_state_value(cls_105577f8 *mode_obj, int direction)

{
  uint32_t old_state;
  uint32_t idx;
  uint32_t new_state;

  old_state = mode_obj->field_0x18;
  idx = old_state - 1;
  if (direction == 0) {
    switch (idx) {
    case 0:
      new_state = 2;
      break;
    case 1:
      new_state = 3;
      break;
    case 2:
      new_state = 4;
      break;
    case 3:
      new_state = 5;
      break;
    case 4:
      new_state = 6;
      break;
    case 5:
      new_state = 1;
      break;
    default:
      goto switchD_10366d84_default;
    }
  }
  else {
    switch (idx) {
    case 0:
      new_state = 6;
      break;
    case 1:
      new_state = 1;
      break;
    case 2:
      new_state = 2;
      break;
    case 3:
      new_state = 3;
      break;
    case 4:
      new_state = 4;
      break;
    case 5:
      new_state = 5;
      break;
    default:
      goto switchD_10366d84_default;
    }
  }
  mode_obj->field_0x18 = new_state;
switchD_10366d84_default:
  return old_state != mode_obj->field_0x18;
}
