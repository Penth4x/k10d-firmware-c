/* @k10d dispatch_mode_change_request_10370416 @ 0x10370416
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 029_menu_setting_update (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_mode_change_request_10370416(cls_10557fec *mode_obj, int *mode_params)
{
  int mode_id;
  uint sub_mode;
  uint32_t global_offset_value;

  mode_id = *mode_params;
  if (mode_id == 1) {
    mode_obj->field_0x68 = mode_params[1];
    return;
  }
  if (mode_id == 2) {
    return;
  }
  if (mode_id != 4) {
    if (mode_id == 5) {
      return;
    }
    if (mode_id != 6) {
      return;
    }
    mode_obj->field_0x75 = 1;
    return;
  }
  sub_mode = (uint)mode_params[1];
  global_offset_value = _DAT_105bb5f4/*ROM*/;
  if (sub_mode != 7) {
    if (sub_mode < 8) {
      if (((sub_mode != 0) && (sub_mode != 1)) && (sub_mode != 3)) {
        return;
      }
    }
    else if (sub_mode != 10) {
      if (sub_mode == 0xc) {
        if (mode_obj->field_0xd4 == '\0') {
          return;
        }
        mode_obj->field_0x6c = 0xc;
        invoke_callback_at_8000439c();
        return;
      }
      if (sub_mode != 0x29) {
        return;
      }
      if (mode_obj->field_0xd4 != '\0') {
        mode_obj->field_0x6c = 0x29;
        return;
      }
      if (DAT_800043a1/*SDRAM*/ != '\0') {
        global_offset_value = _DAT_105bb5f8/*ROM*/;
      }
      goto LAB_103704c2;
    }
  }
  if (mode_obj->field_0xd4 != '\0') {
    mode_obj->field_0x6c = sub_mode;
    return;
  }
LAB_103704c2:
  forward_param_to_global_offset(mode_obj, global_offset_value);
  return;
}
