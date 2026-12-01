/* @k10d handle_event_code_and_subcode @ 0x1036e84c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 025_settings_event_handler (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void handle_event_code_and_subcode(cls_10557f3c *obj, int *event_pair)
{
  int event_code;
  uint subcode;
  uint32_t rom_data_ptr;

  event_code = *event_pair;
  if ((event_code != 1) && (event_code != 2)) {
    if (event_code == 4) {
      subcode = event_pair[1];
      rom_data_ptr = _DAT_105bb5f4/*ROM*/;
      if (subcode != 7) {
        if (subcode < 8) {
          if (((subcode != 0) && (subcode != 1)) && (subcode != 3)) {
            return;
          }
        }
        else if (subcode != 10) {
          if (subcode == 0xd) {
            obj->field_0xc6 = 1;
            return;
          }
          if (subcode == 0xe) {
            obj->field_0xc5 = 1;
            return;
          }
          if (subcode != 0x29) {
            return;
          }
          if (DAT_800043a1/*SDRAM*/ != '\0') {
            rom_data_ptr = _DAT_105bb5f8/*ROM*/;
          }
        }
      }
      forward_param_to_global_offset(obj, rom_data_ptr);
    }
    else if (event_code == 5) {
      if (event_pair[1] == 0xe) {
        obj->field_0xc5 = 0;
      }
      else if (event_pair[1] == 0xd) {
        obj->field_0xc6 = 0;
      }
    }
  }
  return;
}
