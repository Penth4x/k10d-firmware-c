/* @k10d dispatch_event_by_type_and_code_103730b0 @ 0x103730b0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 033_sr_menu_handler (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_event_by_type_and_code_103730b0(cls_105584bc *obj, int *event)
{
  int event_type;
  uint event_code;
  uint32_t global_offset;
  int field_offset;

  event_type = *event;
  if (event_type == 1) {
    return;
  }
  if (event_type == 2) {
    return;
  }
  if (event_type == 4) {
    event_code = event[1];
    global_offset = _DAT_105bb5f4/*ROM*/;
    if (event_code != 7) {
      if (event_code < 8) {
        if (((event_code != 0) && (event_code != 1)) && (event_code != 3)) {
          return;
        }
      }
      else if (event_code != 10) {
        if (event_code == 0xc) {
          invoke_callback_at_8000439c();
          obj->field_0x14 = 1;
          field_offset = 0x15;
          goto store_field;
        }
        if (event_code != 0x29) {
          return;
        }
        if (DAT_800043a1/*SDRAM*/ != '\0') {
          global_offset = _DAT_105bb5f8/*ROM*/;
        }
      }
    }
    forward_param_to_global_offset(obj, global_offset);
  }
  else {
    if (event_type == 5) {
      if (event[1] == 0xe) {
        field_offset = 0x1d;
      }
      else {
        if (event[1] != 0xd) {
          return;
        }
        field_offset = 0x1e;
      }
    }
    else {
      if (event_type != 6) {
        return;
      }
      field_offset = 0x28;
    }
store_field:
    ((uint8_t *)obj)[field_offset] = 1;
  }
  return;
}
