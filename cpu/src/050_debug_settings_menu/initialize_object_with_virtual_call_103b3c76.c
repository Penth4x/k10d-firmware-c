/* @k10d initialize_object_with_virtual_call_103b3c76 @ 0x103b3c76
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 050_debug_settings_menu (unit names are model-proposed)
 * purpose:
 *   Resets object fields, calls a virtual method, and invokes a series of helper functions
 *   on a sub-object.
 * summary:
 *   The function checks a flag at offset 4 and conditionally invokes a virtual method (slot
 *   8) with argument 0. It then zeroes several fields, calls ui_screen_remove_table_entry
 *   four times with different constants on a sub-object at offset 8, and calls
 *   ui_screen_upsert_key_value. It queries two values from param_1[10] via
 *   query_object_property_via_temp_104f15c4 and get_setting_0xb2, stores them in fields,
 *   and sets a 2-byte value at offset 0x46 based on the second query result. Finally, it
 *   copies two 2-byte fields and calls four more helper functions
 *   (compute_and_send_two_offsets_103b45f4, dispatch_object_event_103b456c,
 *   dispatch_mode_state_update_103b4092, ui_screen_dispatch_event,
 *   ui_screen_request_sync_set_active, ui_screen_request_sync_pair_b).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"
#include "shooting_ctrl_ops_b.h"

void initialize_object_with_virtual_call_103b3c76(cls_10566478 *param_1)

{
  uint16_t uVar1;
  uint8_t uVar3;
  uint32_t uVar2;
  uint32_t *puVar4;
  
  if (param_1->field_0x4 == '\0') {
    (((vtbl_entry*)(param_1->field_0x0))[8].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[8].adj,0);
  }
  *(uint32_t *)&param_1->field_0x68 = 0;
  puVar4 = &param_1->field5_0x8;
  param_1->field_0x67 = '\0';
  ui_screen_remove_table_entry(puVar4,0x10);
  ui_screen_remove_table_entry(puVar4,0xf);
  ui_screen_remove_table_entry(puVar4,0xd);
  ui_screen_remove_table_entry(puVar4,0xe);
  ui_screen_upsert_key_value(puVar4,6,1);
  param_1->field_0x66 = 0;
  uVar3 = query_object_property_via_temp_104f15c4(param_1->field_0x28);
  param_1->field_0x44 = uVar3;
  uVar2 = get_setting_0xb2(param_1->field_0x28);
  param_1->field_0x45 = (byte)uVar2;
  compute_and_send_two_offsets_103b45f4(param_1);
  uVar1 = 3;
  if (param_1->field_0x45 != 0) {
    uVar1 = 2;
  }
  *(uint16_t *)&param_1->field_0x46 = uVar1;
  param_1->field_0x48 = param_1->field_0x64;
  param_1->field_0x4a = param_1->field_0x4c;
  dispatch_object_event_103b456c(param_1);
  dispatch_mode_state_update_103b4092(param_1);
  ui_screen_dispatch_event((UiScreenBase *)(uintptr_t)(cls_105b4254 *)puVar4,param_1);
  ui_screen_request_sync_set_active((UiScreenBase *)(uintptr_t)(cls_105b4254 *)puVar4);
  ui_screen_request_sync_pair_b((UiScreenBase *)(uintptr_t)puVar4,1);
  return;
}
