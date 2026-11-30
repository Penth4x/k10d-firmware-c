/* @k10d handle_mode_change_event_1036784e @ 0x1036784e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 008_mode_settings_manager (unit names are model-proposed)
 * purpose:
 *   Processes a mode change event by updating object state fields at offsets 0xa3-0xa8
 *   based on event type and ID.
 * summary:
 *   The function dispatches on the first word of param_2 (event type). For types 1 and 2,
 *   it sets bytes at offsets 0xa3 or 0xa4 to 1 or 0 depending on whether the event ID is
 *   0x3070008 or 0x307000f. For type 6, it sets byte 0xa5 to 1. For type 4, it validates
 *   the event ID against a set of allowed values (0, 1, 2, 4, 7, 8, 10, 12, 41) and either
 *   updates the 4-byte field at offset 0xa8 or calls helper functions
 *   invoke_callback_at_8000439c and forward_param_to_global_offset, potentially using
 *   global data from 0x105bb5f4 or 0x105bb5f8. The object size is 0xac bytes, consistent
 *   with the writes.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void handle_mode_change_event_1036784e(cls_105579a8 *obj, int *event)

{
  int event_type;
  int byte_offset;
  uint event_id;
  uint8_t byte_val;
  uint32_t rom_data_ptr;

  event_type = *event;
  if (event_type == 1) {
    if (event[1] == 0x3070008) {
      byte_val = 1;
      byte_offset = 0xa3;
    }
    else {
      if (event[1] != 0x307000f) {
        return;
      }
      byte_val = 1;
      byte_offset = 0xa4;
    }
LAB_1036794e:
    *(uint8_t *)((int)obj + byte_offset) = byte_val;
    return;
  }
  if (event_type == 2) {
    if (event[1] == 0x3070008) {
      byte_val = 0;
      byte_offset = 0xa3;
    }
    else {
      if (event[1] != 0x307000f) {
        return;
      }
      byte_val = 0;
      byte_offset = 0xa4;
    }
    goto LAB_1036794e;
  }
  if (event_type != 4) {
    if (event_type == 5) {
      return;
    }
    if (event_type != 6) {
      return;
    }
    byte_val = 1;
    byte_offset = 0xa5;
    goto LAB_1036794e;
  }
  event_id = event[1];
  rom_data_ptr = _DAT_105bb5f4/*ROM*/;
  if (event_id != 7) {
    if (event_id < 8) {
      if (((event_id != 0) && (event_id != 1)) && (event_id != 3)) {
        return;
      }
    }
    else if (event_id != 10) {
      if (event_id == 0xc) {
        if (obj->field_0xa6 == '\0') {
          return;
        }
        obj->field_0xa8 = 0xc;
        invoke_callback_at_8000439c();
        return;
      }
      if (event_id != 0x29) {
        return;
      }
      if (obj->field_0xa6 != '\0') {
        obj->field_0xa8 = 0x29;
        return;
      }
      if (DAT_800043a1/*SDRAM*/ != '\0') {
        rom_data_ptr = _DAT_105bb5f8/*ROM*/;
      }
      goto LAB_10367938;
    }
  }
  if (obj->field_0xa6 != '\0') {
    obj->field_0xa8 = event_id;
    return;
  }
LAB_10367938:
  forward_param_to_global_offset(obj, rom_data_ptr);
  return;
}
