/* @k10d update_three_values_in_subobject @ 0x1036aef8
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 016_settings_menu_init (unit names are model-proposed)
 * purpose:
 *   Reads three values from param_1 and writes them into a sub-object at offset 0x14,
 *   bracketed by a flag check.
 * summary:
 *   The function operates on a sub-object located at param_1 + 0x14. It first checks a flag
 *   via ui_screen_get_active_byte and sets it to 1 via ui_screen_dispatch_state_update
 *   if non-zero. It then retrieves three values from param_1 using
 *   test_low_two_bits_of_helper (twice) and test_bits_2_and_3_of_status, and passes them to
 *   register_menu_item_and_invoke_slot_10387f8c,
 *   register_menu_item_and_invoke_slot_10387fba, and
 *   invoke_virtual_method_on_object_10387fe8 respectively. It calls
 *   read_two_shorts_and_store_1036af70, then re-checks the flag and sets it to 0 if it was
 *   non-zero. The specific subsystem is not identifiable from the available information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void update_three_values_in_subobject(cls_10557ba8 *param_1)

{
  uint8_t flag;
  uint32_t value;
  uint8_t *sub_obj = (uint8_t *)&param_1->field_0x14;

  flag = ui_screen_get_active_byte((UiScreenBase *)(uintptr_t)(int)sub_obj);
  if (flag != 0) {
    ui_screen_dispatch_state_update((UiScreenBase *)(uintptr_t)(int)sub_obj, 1);
  }
  value = test_low_two_bits_of_helper(param_1);
  register_menu_item_and_invoke_slot_10387f8c((int)sub_obj, value);
  value = test_bits_2_and_3_of_status(param_1);
  register_menu_item_and_invoke_slot_10387fba((int)sub_obj, value);
  value = test_low_two_bits_of_helper(param_1);
  invoke_virtual_method_on_object_10387fe8((int)sub_obj, value);
  read_two_shorts_and_store_1036af70(param_1);
  flag = ui_screen_get_active_byte((UiScreenBase *)(uintptr_t)(int)sub_obj);
  if (flag != 0) {
    ui_screen_dispatch_state_update((UiScreenBase *)(uintptr_t)(int)sub_obj, 0);
  }
  return;
}
