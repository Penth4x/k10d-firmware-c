/* @k10d initialize_menu_item_state @ 0x103a96c0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 047_debug_scaling_menu (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling setup routines and configuring state based on param_2
 *   flags.
 * summary:
 *   The function calls two unknown initialization helpers, then invokes a virtual method if
 *   a specific byte in the object is zero. It stores the result of
 *   call_two_helpers_in_sequence_104f1b02 into the object and calls four setup functions
 *   (compute_and_send_two_offsets_103aa31a, toggle_virtual_state_flag_103a9a46,
 *   dispatch_state_change_event_103a9c3e, dispatch_event_by_type_103a9db4,
 *   dispatch_mode_state_transition_103a9b0a) passing bits from param_2. It then performs a
 *   series of virtual calls on a related object (obtained via menu_item_register) with
 *   various arguments, and finally calls several other helpers
 *   (ui_screen_dispatch_event, ui_screen_remove_table_entry,
 *   ui_screen_request_sync_set_active, ui_screen_request_sync_pair_b) to complete the
 *   initialization.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"
#include "console_uart.h"
#include "shooting_ctrl_ops_b.h"

void initialize_menu_item_state(cls_10565468 *param_1,uint param_2)

{
  uint32_t uVar1;
  int iVar2;
  uint uVar3;
  uint32_t *puVar4;
  
  console_trace_enter_noop(0);
  console_trace_exit_noop(0);
  if (param_1->field_0x4 == '\0') {
    (((vtbl_entry*)(param_1->field_0x0))[8].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[8].adj,0);
  }
  uVar1 = call_two_helpers_in_sequence_104f1b02(param_1->field_0x28);
  param_1->field_0x40 = (char)uVar1;
  compute_and_send_two_offsets_103aa31a(param_1);
  toggle_virtual_state_flag_103a9a46(param_1,(uint)((param_2 & 3) != 0));
  dispatch_state_change_event_103a9c3e(param_1);
  dispatch_event_by_type_103a9db4(param_1,(uint)((param_2 & 8) != 0));
  dispatch_mode_state_transition_103a9b0a(param_1,(uint)((param_2 & 4) != 0));
  puVar4 = &param_1->field5_0x8;
  iVar2 = menu_item_register((int)puVar4,0x2000026);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  if (param_1->field_0x40 == '\n') {
    iVar2 = menu_item_register((int)puVar4,0x2000026);
    (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
  }
  iVar2 = menu_item_register((int)puVar4,0x2000025);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  uVar3 = check_object_property_43(param_1->field_0x28);
  if (uVar3 != 0) {
    iVar2 = menu_item_register((int)puVar4,0x2000025);
    (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
  }
  iVar2 = menu_item_register((int)puVar4,0x2000005);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
  if (param_1->field_0x40 == '\f') {
    iVar2 = menu_item_register((int)puVar4,0x2000029);
    (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  }
  ui_screen_dispatch_event((UiScreenBase *)(uintptr_t)(cls_105b4254 *)puVar4,param_1);
  iVar2 = *(uint32_t *)(param_1->field_0x2c);
  (((vtbl_entry*)(iVar2))[2].fn)((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar2))[2].adj,0x1120069,1);
  ui_screen_remove_table_entry(puVar4,0x10);
  ui_screen_remove_table_entry(puVar4,0xf);
  ui_screen_remove_table_entry(puVar4,0xd);
  ui_screen_remove_table_entry(puVar4,0xe);
  ui_screen_request_sync_set_active((UiScreenBase *)(uintptr_t)(cls_105b4254 *)puVar4);
  ui_screen_request_sync_pair_b((UiScreenBase *)(uintptr_t)puVar4,1);
  return;
}
