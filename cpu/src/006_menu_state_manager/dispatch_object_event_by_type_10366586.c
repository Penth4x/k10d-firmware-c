/* @k10d dispatch_object_event_by_type_10366586 @ 0x10366586
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 006_menu_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_object_event_by_type_10366586(cls_105577f8 *obj, int *event)

{
  int event_type;
  uint sub_type;
  uint32_t callback_data;

  event_type = *event;
  if (event_type == 1) {
    obj->field_0x50 = event[1];
  }
  else if (event_type != 2) {
    if (event_type == 4) {
      sub_type = event[1];
      callback_data = _DAT_105bb5f4/*ROM*/;
      if (sub_type != 7) {
        if (sub_type < 8) {
          if (((sub_type != 0) && (sub_type != 1)) && (sub_type != 3)) {
            return;
          }
        }
        else if (sub_type != 10) {
          if (sub_type == 0xc) {
            if (obj->field_0x1c != 0) {
              return;
            }
            invoke_callback_at_8000439c();
            obj->field_0x14 = 1;
            obj->field_0x15 = 1;
            return;
          }
          if (sub_type != 0x29) {
            return;
          }
          if (DAT_800043a1/*SDRAM*/ != '\0') {
            callback_data = _DAT_105bb5f8/*ROM*/;
          }
        }
      }
      forward_param_to_global_offset(obj, callback_data);
    }
    else if ((event_type != 5) && (event_type == 6)) {
      obj->field_0x494 = 1;
    }
  }
  return;
}
