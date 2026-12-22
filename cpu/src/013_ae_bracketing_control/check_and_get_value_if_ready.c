/* @k10d check_and_get_value_if_ready @ 0x1036883a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 013_ae_bracketing_control (unit names are model-proposed)
 * purpose:
 *   Initializes a sub-object, checks a status flag, and returns a computed value if the
 *   status is ready.
 * summary:
 *   The function operates on a sub-object located at offset 0x1c of the input parameter. It
 *   calls initialization routines (set_second_byte_of_struct and a function pointer at
 *   0x1051e8d0) on this sub-object. It then calls allocate_and_init_buffer_1036bd76 to
 *   check a status; if the status is 1, it checks a flag via
 *   read_byte_at_offset_four_1051e91e. If the flag is non-zero, it returns the result of
 *   process_exposure_sequence(param_1); otherwise, it returns 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_calc_driver.h"

uint32_t check_and_get_value_if_ready(cls_10557a18 *obj)

{
  int alloc_status;
  uint32_t result;
  uint8_t ready_flag;
  void *sub_obj;

  sub_obj = (void *)((int)obj + 0x1c);
  set_second_byte_of_struct((int)sub_obj, 6);
  FUN_1051e8d0((int)(sub_obj), (uint8_t)(2), (uint8_t)(3));
  alloc_status = allocate_and_init_buffer_1036bd76(obj, 2, sub_obj);
  if (alloc_status == 1) {
    ready_flag = read_byte_at_offset_four_1051e91e((int)sub_obj);
    if (ready_flag == 0) {
      result = 0;
    }
    else {
      result = process_exposure_sequence(obj);
    }
  }
  else {
    result = 0;
  }
  return result;
}
