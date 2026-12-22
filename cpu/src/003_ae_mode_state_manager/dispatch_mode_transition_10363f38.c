/* @k10d dispatch_mode_transition_10363f38 @ 0x10363f38
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 003_ae_mode_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_calc_driver.h"
#include "ui_screen_base.h"

void dispatch_mode_transition_10363f38(cls_105575b0 *mode_mgr)

{
  ushort event_id;
  int mode_id;
  char active_flag;
  ushort *event_pair_ptr;
  byte event_count;
  uint event_index;
  uint32_t *event_table_base;
  int vtbl_ptr;
  int second_word_ptr;

  active_flag = ui_screen_get_active_byte((UiScreenBase *)(uintptr_t)mode_mgr->field_0x70);
  if (active_flag != '\0') {
    ui_screen_dispatch_state_update((UiScreenBase *)(uintptr_t)mode_mgr->field_0x70, 1);
  }
  mode_id = mode_mgr->field_0x208;
  if (mode_id == 0) {
    read_two_words_from_buffer((void *)mode_mgr);
  }
  else if (mode_id == 1) {
    vtbl_ptr = *(int *)mode_mgr->field_0x70;
    ((vtbl_entry *)vtbl_ptr)[29].fn(
        (int)mode_mgr->field_0x70 + (int)((vtbl_entry *)vtbl_ptr)[29].adj, 1);
  }
  else if (mode_id == 2) {
    active_flag = read_byte_at_offset_four_1051e508((int)&mode_mgr->field_0x1c);
    event_index = 0;
    if (active_flag != '\0') {
      do {
        event_table_base = &mode_mgr->field_0x1c;
        event_pair_ptr = (ushort *)read_array_element_at_offset((int)event_table_base, event_index);
        event_id = *event_pair_ptr;
        second_word_ptr = read_array_element_at_offset((int)event_table_base, event_index);
        dispatch_event_to_handler_103653a0(
            (int)mode_mgr, event_index, (uint)event_id, (uint)*(ushort *)(second_word_ptr + 2));
        event_index = event_index + 1 & 0xff;
        event_count = read_byte_at_offset_four_1051e508((int)event_table_base);
      } while (event_index < event_count);
    }
    vtbl_ptr = *(int *)mode_mgr->field_0x70;
    ((vtbl_entry *)vtbl_ptr)[29].fn(
        (int)mode_mgr->field_0x70 + (int)((vtbl_entry *)vtbl_ptr)[29].adj, 0);
  }
  else if (mode_id == 3) {
    vtbl_ptr = *(int *)mode_mgr->field_0x70;
    ((vtbl_entry *)vtbl_ptr)[29].fn(
        (int)mode_mgr->field_0x70 + (int)((vtbl_entry *)vtbl_ptr)[29].adj, 0);
  }
  active_flag = ui_screen_get_active_byte((UiScreenBase *)(uintptr_t)mode_mgr->field_0x70);
  if (active_flag != '\0') {
    ui_screen_dispatch_state_update((UiScreenBase *)(uintptr_t)mode_mgr->field_0x70, 0);
  }
  return;
}
