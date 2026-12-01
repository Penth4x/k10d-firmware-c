/* @k10d dispatch_mode_four_event_1036a9ba @ 0x1036a9ba
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 015_sr_settings_manager (unit names are model-proposed)
 * purpose:
 *   Validates a mode/event pair and forwards a selected constant to a handler when the mode
 *   is 4.
 * summary:
 *   Reads the first two ints from param_2. If the first is 4 and the second passes a small
 *   whitelist (0,1,3,7,10,0x29), it selects a constant from _DAT_105bb5f4 or _DAT_105bb5f8
 *   (the latter chosen when DAT_800043a1 is non-zero and the second value is 0x29) and
 *   calls forward_param_to_global_offset(param_1, constant). Otherwise it returns without
 *   action. The callee forward_param_to_global_offset is unnamed, so the downstream effect
 *   is not determinable.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

cls_10557ba8 * dispatch_mode_four_event_1036a9ba(cls_10557ba8 *self, int *event_pair)

{
  int mode;
  uint event_id;
  cls_10557ba8 *call_result;
  uint32_t forward_constant;

  mode = *event_pair;
  if (((mode != 1) && (mode != 2)) && (mode == 4)) {
    event_id = event_pair[1];
    forward_constant = _DAT_105bb5f4/*ROM*/;
    if (event_id != 3) {
      if (event_id < 4) {
        if ((event_id != 0) && (event_id != 1)) {
          return self;
        }
      }
      else if ((event_id != 7) && (event_id != 10)) {
        if (event_id != 0x29) {
          return self;
        }
        if (DAT_800043a1/*SDRAM*/ != '\0') {
          forward_constant = _DAT_105bb5f8/*ROM*/;
        }
      }
    }
    forward_param_to_global_offset(self, forward_constant);
    self = call_result;
  }
  return self;
}
