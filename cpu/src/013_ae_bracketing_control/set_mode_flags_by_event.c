/* @k10d set_mode_flags_by_event @ 0x10369156
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 013_ae_bracketing_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void set_mode_flags_by_event(cls_10557b38 *obj, int *event)
{
  int event_code;
  uint sub_code;
  uint32_t target_ptr;

  if (*event == 5) {
    event_code = event[1];
    if (event_code == 0x10) {
      obj->field_0x2b5 = 1;
      obj->field_0x2b1 = 0;
      obj->field_0x2b9 = 1;
    }
    else if (event_code == 0xf) {
      obj->field_0x2b6 = 1;
      obj->field_0x2b2 = 0;
      obj->field_0x2ba = 1;
    }
    else if (event_code == 0xe) {
      obj->field_0x2b7 = 1;
      obj->field_0x2b3 = 0;
      obj->field_0x2bb = 1;
    }
    else if (event_code == 0xd) {
      obj->field_0x2b8 = 1;
      obj->field_0x2b4 = 0;
      obj->field_0x2bc = 1;
    }
    else if (event_code == 6) {
      obj->field_0x2bd = 0;
      obj->field_0x2bf = 1;
    }
    else if (event_code == 0x12) {
      obj->field_0x2be = 0;
      obj->field_0x2c0 = 1;
    }
  }
  else if (*event == 4) {
    sub_code = event[1];
    target_ptr = _DAT_105bb5f4/*ROM*/;
    if (sub_code != 3) {
      if (sub_code < 4) {
        if ((sub_code != 0) && (sub_code != 1)) {
          return;
        }
      }
      else if ((sub_code != 7) && (sub_code != 10)) {
        if (sub_code != 0x29) {
          return;
        }
        if (DAT_800043a1/*SDRAM*/ != '\0') {
          target_ptr = _DAT_105bb5f8/*ROM*/;
        }
      }
    }
    forward_param_to_global_offset(obj, target_ptr);
  }
}
