/* @k10d poll_until_flag_clear_10369650 @ 0x10369650
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 014_io_settings_control (unit names are model-proposed)
 * purpose:
 *   Sets a flag at offset 0x2bd and repeatedly calls a helper until a condition at offset
 *   0x2c2 is met or the flag clears.
 * summary:
 *   The function sets byte 0x2bd of the object to 1. If byte 0x2bf is initially zero, it
 *   enters a loop calling check_and_dispatch_virtual_call as long as byte 0x2bd is non-
 *   zero, the helper returns non-zero, and byte 0x2c2 is zero. If byte 0x2bf is non-zero,
 *   it calls the helper once and clears byte 0x2bf. Returns the last result from the
 *   helper.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int poll_until_flag_clear_10369650(cls_10557b38 *obj, uint32_t sub_id)

{
  volatile cls_10557b38 *vobj = obj;
  char flag_byte;
  int dispatch_result;

  vobj->field_0x2bd = 1;
  dispatch_result = 0;
  if (vobj->field_0x2bf == '\0') {
    flag_byte = vobj->field_0x2bd;
    while (((flag_byte != '\0' &&
            (dispatch_result = check_and_dispatch_virtual_call(obj, sub_id),
             dispatch_result != 0)) &&
           (*(char *)((int)vobj + 0x2c2) == '\0'))) {
      flag_byte = vobj->field_0x2bd;
    }
  }
  else {
    dispatch_result = check_and_dispatch_virtual_call(obj, sub_id);
    vobj->field_0x2bf = 0;
  }
  return dispatch_result;
}
