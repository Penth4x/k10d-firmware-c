/* @k10d dispatch_event_by_type_and_code_1036cb20 @ 0x1036cb20
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 020_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_event_by_type_and_code_1036cb20(cls_10557d80 *obj,int *event)

{
  int event_type;
  uint event_code;
  uint32_t global_offset;
  int vtable_ptr;
  
  event_type = *event;
  if (event_type == 1) {
    if (obj->field_0x70 != 0) {
      obj->field_0x248 = event[1];
      vtable_ptr = *(int *)obj->field_0x70;
      event_type = ((vtbl_entry *)(vtable_ptr))[25].fn((int)obj->field_0x70 + (int)*(short *)(vtable_ptr + 200));
      if (event_type != 0) {
        vtable_ptr = *(int *)obj->field_0x70;
        ((vtbl_entry *)(vtable_ptr))[24].fn((int)obj->field_0x70 + (int)((vtbl_entry *)(vtable_ptr))[24].adj,
                                             event_type + -1);
      }
    }
  }
  else if ((event_type != 2) && (event_type == 4)) {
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
          if (obj->field_0x244 != 0) {
            return;
          }
          obj->field_0x14 = 1;
          obj->field_0x15 = 1;
          return;
        }
        if (event_code != 0x29) {
          return;
        }
        if (DAT_800043a1/*SDRAM*/ != '\0') {
          global_offset = _DAT_105bb5f8/*ROM*/;
        }
      }
    }
    forward_param_to_global_offset(obj,global_offset);
  }
  return;
}
