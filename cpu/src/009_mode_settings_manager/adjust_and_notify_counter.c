/* @k10d adjust_and_notify_counter @ 0x10367e9a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 009_mode_settings_manager (unit names are model-proposed)
 * purpose:
 *   Increments or decrements a clamped counter in a struct and calls three notification
 *   functions with the new value.
 * summary:
 *   The function modifies a 16-bit value at offset 0xa0 of the object pointed to by
 *   param_1. If param_2 is non-zero, it increments the value (wrapping to 0 if it exceeds
 *   99); if param_2 is zero, it decrements the value (clamping to 99 if it drops below 0,
 *   though the logic suggests a specific range check). It also manages a flag at offset
 *   0xa2 based on the counter state. Finally, it calls three functions
 *   (register_menu_item_and_set_flag_1037faf4, register_and_set_two_menu_items,
 *   ui_screen_request_sync_code4) passing the object pointer (offset 0x18) and the updated
 *   counter/flag values, likely to update a UI element or hardware state.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void adjust_and_notify_counter(cls_105579a8 *mode_mgr, int increment)

{
  ushort new_counter;
  void *sub_obj_ptr;

  if (*(char *)((int)mode_mgr + 0xa3) == '\0') {
    if (*(char *)((int)mode_mgr + 0xa4) != '\0') {
      if (*(char *)((int)mode_mgr + 0xa2) == '\0') {
        *(uint8_t *)((int)mode_mgr + 0xa2) = 1;
        if (*(short *)((int)mode_mgr + 0xa0) == 0) {
          *(uint16_t *)((int)mode_mgr + 0xa0) = 1;
        }
      }
      else {
        *(uint8_t *)((int)mode_mgr + 0xa2) = 0;
      }
    }
  }
  else {
    if (increment == 0) {
      new_counter = *(short *)((int)mode_mgr + 0xa0) - 1;
      *(ushort *)((int)mode_mgr + 0xa0) = new_counter;
      if (99 < new_counter) {
        *(uint16_t *)((int)mode_mgr + 0xa0) = 99;
      }
    }
    else {
      new_counter = *(short *)((int)mode_mgr + 0xa0) + 1;
      *(ushort *)((int)mode_mgr + 0xa0) = new_counter;
      if (99 < new_counter) {
        *(uint16_t *)((int)mode_mgr + 0xa0) = 0;
      }
    }
    if (*(short *)((int)mode_mgr + 0xa0) == 0) {
      *(uint8_t *)((int)mode_mgr + 0xa2) = 0;
    }
  }
  sub_obj_ptr = (void *)((int)mode_mgr + 0x18);
  register_menu_item_and_set_flag_1037faf4((int)sub_obj_ptr, *(short *)((int)mode_mgr + 0xa0));
  register_and_set_two_menu_items((int)sub_obj_ptr, (uint)*(byte *)((int)mode_mgr + 0xa2));
  ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)sub_obj_ptr);
  return;
}
