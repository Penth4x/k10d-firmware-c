/* @k10d map_source_value_to_index_and_write @ 0x1036b26e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 018_settings_block_manager (unit names are model-proposed)
 * purpose:
 *   Reads a source value, maps it to an index 0-4, and writes it to an object field while
 *   toggling a flag.
 * summary:
 *   The function operates on an object at param_1 + 0x14. It first checks a flag via
 *   ui_screen_get_active_byte and sets it to 1 if non-zero. It then reads a global
 *   iRam800043a4; if zero, it calls read_field_from_param_offset to get a value and maps it
 *   to an index (0-4) based on specific return codes (2, 6, 3, 5, 4). This index is passed
 *   to reset_and_select_one_of_six_objects along with the object offset. Finally, it checks
 *   the flag again and sets it to 0 if non-zero. The pattern suggests updating a state
 *   field based on a source value.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void map_source_value_to_index_and_write(cls_10557c18 *obj)

{
  uint8_t flag_byte;
  int source_code;
  uint32_t *field_ptr;
  int select_idx;

  field_ptr = &obj->field_0x14;
  flag_byte = ui_screen_get_active_byte((UiScreenBase *)(uintptr_t)(int)field_ptr);
  if (flag_byte != 0) {
    ui_screen_dispatch_state_update((UiScreenBase *)(uintptr_t)(int)field_ptr, 1);
  }
  select_idx = iRam800043a4;
  if (iRam800043a4 == 0) {
    source_code = read_field_from_param_offset(&obj->base_10557c88);
    if (source_code == 2) {
      select_idx = 0;
    }
    else if (source_code == 6) {
      select_idx = 1;
    }
    else if (source_code == 3) {
      select_idx = 2;
    }
    else if (source_code == 5) {
      select_idx = 3;
    }
    else {
      select_idx = 3;
      if (source_code == 4) {
        select_idx = 4;
      }
    }
  }
  reset_and_select_one_of_six_objects((int)field_ptr, (uint32_t)select_idx);
  flag_byte = ui_screen_get_active_byte((UiScreenBase *)(uintptr_t)(int)field_ptr);
  if (flag_byte != 0) {
    ui_screen_dispatch_state_update((UiScreenBase *)(uintptr_t)(int)field_ptr, 0);
  }
  return;
}
