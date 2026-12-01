/* @k10d dispatch_event_by_two_codes @ 0x1036b0a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 017_settings_parser (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

cls_10557c18 * dispatch_event_by_two_codes(cls_10557c18 *self, int *event_pair)

{
  int event_code;
  uint sub_code;
  cls_10557c18 *call_ret;
  uint32_t global_offset;

  event_code = *event_pair;
  if (((event_code != 1) && (event_code != 2)) && (event_code == 4)) {
    sub_code = event_pair[1];
    global_offset = _DAT_105bb5f4/*ROM*/;
    if (sub_code != 3) {
      if (sub_code < 4) {
        if ((sub_code != 0) && (sub_code != 1)) {
          return self;
        }
      }
      else if ((sub_code != 7) && (sub_code != 10)) {
        if (sub_code != 0x29) {
          return self;
        }
        if (DAT_800043a1/*SDRAM*/ != '\0') {
          global_offset = _DAT_105bb5f8/*ROM*/;
        }
      }
    }
    forward_param_to_global_offset(self, global_offset);
    self = call_ret;
  }
  return self;
}
