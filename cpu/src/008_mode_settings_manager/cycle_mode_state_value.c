/* @k10d cycle_mode_state_value @ 0x10366dd6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 008_mode_settings_manager (unit names are model-proposed)
 * purpose:
 *   Advances a state byte at offset 0x56 through a defined sequence and notifies a handler.
 * summary:
 *   Checks if the integer at offset 0x18 of the object is 3. If so, it maps the current
 *   value at offset 0x56 to a new value based on param_2 (0 or non-zero), writes the new
 *   value back, and calls set_setting_0x7a with a fixed SDRAM address and the new value.
 *   Returns 1 on success, 0 otherwise.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t cycle_mode_state_value(cls_105577f8 *mode_obj, int direction)

{
  uint32_t result;

  result = 0;
  if (direction == 0) {
    if (mode_obj->field_0x18 == 3) {
      switch (*(uint8_t *)((int)mode_obj + 0x56)) {
      case 0:
        result = 3;
        break;
      case 1:
        result = 2;
        break;
      case 2:
        result = 5;
        break;
      case 3:
        result = 1;
        break;
      case 5:
        result = 4;
      }
      *(char *)((int)mode_obj + 0x56) = (char)result;
      set_setting_0x7a((int *)(0x800158d4 /* SDRAM */), (uint32_t)(*(uint8_t *)((int)mode_obj + 0x56)));
      result = 1;
    }
  }
  else if (mode_obj->field_0x18 == 3) {
    switch (*(uint8_t *)((int)mode_obj + 0x56)) {
    case 0:
      result = 4;
      break;
    case 1:
      result = 3;
      break;
    case 2:
      result = 1;
      break;
    case 4:
      result = 5;
      break;
    case 5:
      result = 2;
    }
    *(char *)((int)mode_obj + 0x56) = (char)result;
    set_setting_0x7a((int *)(0x800158d4 /* SDRAM */), (uint32_t)(*(uint8_t *)((int)mode_obj + 0x56)));
    result = 1;
  }
  return result;
}
