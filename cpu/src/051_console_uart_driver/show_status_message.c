/* @k10d show_status_message @ 0x103b7b72
 * name: traced (first_boot: its one call, param_2 = 3, shows "No card in the camera")
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Shows status message screen param_2 (1..10, 100, 0x65): sets the message object's display
 *   timeout (param_1[0xd] = 15000, 60000 for some messages), selects the message's item
 *   0x20c0000 + k through menu_item_register and makes it visible via its vtable slot 1.
 *   Stock calls it from t28 (dispatch_state_transition_1039ed80) when the camera finds no card;
 *   the screen is then drawn by t2 through ui_screen_request_sync_set_active / ui_request_dispatch.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"
#include "console_uart.h"

/* WARNING: Instruction at (ram,0x103b7bea) overlaps instruction at (ram,0x103b7be8)
    */

void show_status_message(cls_1056ac8c *param_1,int param_2)

{
  int iVar1;
  uint32_t *puVar2;
  
  console_trace_enter_noop(0);
  console_trace_exit_noop(0);
  if (param_1->field_0x4 == '\0') {
    (((vtbl_entry*)(param_1->field_0x0))[8].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[8].adj,0);
  }
  puVar2 = &param_1->field5_0x8;
  param_1->field_0x34 = 15000;
  iVar1 = menu_item_register((int)puVar2,0x20c0001);
  (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
  if (param_2 - 1U < 0x65) {
    *(int *)&param_1->field_0x40 = param_2;
    switch(param_2) {
    case 1:
      iVar1 = menu_item_register((int)puVar2,0x20c0003);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      break;
    case 2:
      iVar1 = menu_item_register((int)puVar2,0x20c0004);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      break;
    case 3:
      iVar1 = menu_item_register((int)puVar2,0x20c0005);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      break;
    case 4:
      iVar1 = menu_item_register((int)puVar2,0x20c0006);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      break;
    case 5:
      iVar1 = menu_item_register((int)puVar2,0x20c0007);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      break;
    case 6:
      iVar1 = menu_item_register((int)puVar2,0x20c0008);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      break;
    case 7:
      iVar1 = menu_item_register((int)puVar2,0x20c0009);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      break;
    case 8:
      iVar1 = menu_item_register((int)puVar2,0x20c000a);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      break;
    case 9:
      iVar1 = menu_item_register((int)puVar2,0x20c000b);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      break;
    case 10:
      iVar1 = menu_item_register((int)puVar2,0x20c000c);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      break;
    case 100:
      param_1->field_0x34 = 60000;
      iVar1 = menu_item_register((int)puVar2,0x20c0002);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      break;
    case 0x65:
      register_menu_item_with_label_103b85e0(param_1);
    default:
code_r0x103b7de0:
    }
    ui_screen_dispatch_event((UiScreenBase *)(uintptr_t)(cls_105b4254 *)puVar2,param_1);
    ui_screen_request_sync_set_active((UiScreenBase *)(uintptr_t)(cls_105b4254 *)puVar2);
    ui_screen_request_sync_pair_b((UiScreenBase *)(uintptr_t)puVar2,1);
    if (param_2 == 10) {
      iVar1 = *(int *)(param_1->field_0x2c);
      (((vtbl_entry*)(iVar1))[2].fn)
                ((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar1))[2].adj,0x1120069,2);
      iVar1 = query_object_property_via_temp_104f2570(param_1->field_0x28);
      if (iVar1 == 0) {
        wait_for_flag_then_cleanup(param_1->field_0x38);
        iVar1 = *(int *)(param_1->field_0x2c);
        (((vtbl_entry*)(iVar1))[2].fn)
                  ((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar1))[2].adj,0x112006b,0);
      }
      else {
        iVar1 = *(int *)(param_1->field_0x2c);
        (((vtbl_entry*)(iVar1))[2].fn)
                  ((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar1))[2].adj,0x112006d,0);
      }
      iVar1 = *(int *)(param_1->field_0x2c);
      (((vtbl_entry*)(iVar1))[2].fn)
                ((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar1))[2].adj,0x1120069,0);
      (((vtbl_entry*)(param_1->field_0x0))[14].fn)
                ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[14].adj,0x1120004,0);
    }
    return;
  }
  *(int *)&param_1->field_0x40 = param_2;
  goto code_r0x103b7de0;
}
