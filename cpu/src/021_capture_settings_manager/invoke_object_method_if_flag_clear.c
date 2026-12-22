/* @k10d invoke_object_method_if_flag_clear @ 0x1036cc80
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 021_capture_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object if a specific flag is clear and a pointer is valid.
 * summary:
 *   Checks if the integer at offset 0x244 in the object is zero and if the pointer at
 *   offset 0x70 is non-null. If both conditions are met, it reads a short value from the
 *   target object at offset 0xd0 and calls a function pointer at offset 0xd4 with the
 *   adjusted pointer and a value from read_byte_at_offset_five_1051e50e. The return value
 *   of the called function is returned.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_calc_driver.h"

uint32_t invoke_object_method_if_flag_clear(cls_10557d80 *obj)

{
  short target_offset;
  uint32_t result;
  int *target_ptr;
  uint8_t byte_val;
  int target_obj;

  result = 0;
  if ((obj->field_0x244 == 0) && (target_ptr = (int *)obj->field_0x70, target_ptr != (int *)0x0)) {
    target_obj = *target_ptr;
    target_offset = *(short *)(target_obj + 0xd0);
    byte_val = read_byte_at_offset_five_1051e50e((int)&obj->field_0x1c);
    result = (((vtbl_entry *)(target_obj))[26].fn)((int)target_offset + (int)target_ptr, byte_val);
  }
  return result;
}
