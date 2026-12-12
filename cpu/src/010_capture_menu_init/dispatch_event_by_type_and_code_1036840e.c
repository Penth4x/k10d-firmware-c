/* @k10d dispatch_event_by_type_and_code_1036840e @ 0x1036840e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 010_capture_menu_init (unit names are model-proposed)
 * purpose:
 *   Dispatches an event based on a type field in param_2, handling type 1 with a counter
 *   decrement and type 4 with a code-filtered call.
 * summary:
 *   Reads the first int of param_2 as a type. If type is 1, stores param_2[1] at offset
 *   0x114 of param_1 and calls a virtual method at offset 0x6c, decrementing the result via
 *   set_index_and_dispatch_event if non-zero. If type is 4, it validates param_2[1] against
 *   a set of allowed codes (0,1,2,4,5,6,7,10,12,41) and selects a data pointer from
 *   _DAT_105bb5f4 or _DAT_105bb5f8 (based on code and DAT_800043a1), then calls
 *   forward_param_to_global_offset with param_1 and the selected pointer. For code 12, it
 *   sets bytes at offsets 0x14 and 0x15 of param_1 to 1 before returning.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_event_by_type_and_code_1036840e(cls_10557a18 *obj,int *event)

{
  int event_type;
  uint event_code;
  uint32_t data_ptr;

  event_type = *event;
  if (event_type == 1) {
    obj->field_0x114 = event[1];
    event_type = FUN_1038202a((uint32_t)(&obj->field_0x6c), (int)(*(uint32_t *)((uint8_t *)event + 0x4)));
    if (event_type != 0) {
      set_index_and_dispatch_event((cls_10558e74 *)&obj->field_0x6c,event_type - 1);
    }
  }
  else if ((event_type != 2) && (event_type == 4)) {
    event_code = event[1];
    data_ptr = _DAT_105bb5f4/*ROM*/;
    if (event_code != 7) {
      if (event_code < 8) {
        if (((event_code != 0) && (event_code != 1)) && (event_code != 3)) {
          return;
        }
      }
      else if (event_code != 10) {
        if (event_code == 0xc) {
          obj->field_0x14 = 1;
          obj->field_0x15 = 1;
          return;
        }
        if (event_code != 0x29) {
          return;
        }
        if (DAT_800043a1/*SDRAM*/ != '\0') {
          data_ptr = _DAT_105bb5f8/*ROM*/;
        }
      }
    }
    forward_param_to_global_offset(obj,data_ptr);
  }
  return;
}
