/* @k10d dispatch_timer_event_handler @ 0x103e4576
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 082_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Handles specific event codes by toggling virtual object states and scheduling delayed
 *   callbacks.
 * summary:
 *   The function branches on param_2 (0x10036 or 0x10034). For 0x10036, it checks byte
 *   flags at offsets 0xe and 0x3b in param_1 to determine a sequence of virtual calls (slot
 *   2) via menu_item_register, then calls set_flg_obj. For 0x10034, it branches on *param_3
 *   (0, 1, or 3) to perform similar virtual state toggles, call
 *   init_object_with_hash_and_flag with a duration, and schedule a callback via
 *   rtos_alarm_start with a timeout value (1000 or 2000).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_alarm.h"
#include "ui_screen_base.h"
#include "event_node_ops_b.h"

uint32_t dispatch_timer_event_handler(cls_10596f7c *param_1,int param_2,int *param_3)

{
  int iVar1;
  void *pvVar2;
  int bit;
  
  if (param_2 == 0x10036) {
    if (param_1->field_0x38 == '\0') {
      iVar1 = menu_item_register((int)param_1->field_0x0,0x1890009);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      iVar1 = menu_item_register((int)param_1->field_0x0,0x189000d);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
      bit = 1;
    }
    else if (param_1->field_0x3b == '\0') {
      iVar1 = menu_item_register((int)param_1->field_0x0,0x1890008);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      pvVar2 = (void *)menu_item_register((int)param_1->field_0x0,0x189000d);
      (((vtbl_entry*)(*(int *)((int)pvVar2 + 0xc)))[1].fn)
                ((int)*(short *)(*(int *)((int)pvVar2 + 0xc) + 8) + (int)pvVar2,1);
      init_object_with_hash_and_flag(pvVar2,0);
      bit = 2;
    }
    else {
      iVar1 = menu_item_register((int)param_1->field_0x0,0x189000a);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
      iVar1 = menu_item_register((int)param_1->field_0x0,0x189000d);
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
      bit = 1;
    }
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)&param_1->field_0x20), bit);
  }
  else if (param_2 == 0x10034) {
    iVar1 = *param_3;
    if (iVar1 == 3) {
      pvVar2 = (void *)menu_item_register((int)param_1->field_0x0,0x189000d);
      (((vtbl_entry*)(*(int *)((int)pvVar2 + 0xc)))[1].fn)
                ((int)*(short *)(*(int *)((int)pvVar2 + 0xc) + 8) + (int)pvVar2,1);
      init_object_with_hash_and_flag(pvVar2,100);
    }
    else {
      if (iVar1 == 0) {
        iVar1 = menu_item_register((int)param_1->field_0x0,0x1890008);
        (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
        iVar1 = menu_item_register((int)param_1->field_0x0,0x189000c);
        (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
        pvVar2 = (void *)menu_item_register((int)param_1->field_0x0,0x189000d);
        (((vtbl_entry*)(*(int *)((int)pvVar2 + 0xc)))[1].fn)
                  ((int)*(short *)(*(int *)((int)pvVar2 + 0xc) + 8) + (int)pvVar2,1);
        init_object_with_hash_and_flag(pvVar2,100);
        iVar1 = 1000;
      }
      else {
        if (iVar1 != 1) {
          return 0;
        }
        iVar1 = menu_item_register((int)param_1->field_0x0,0x1890008);
        (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
        iVar1 = menu_item_register((int)param_1->field_0x0,0x189000b);
        (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
        iVar1 = menu_item_register((int)param_1->field_0x0,0x189000d);
        (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),0);
        iVar1 = 2000;
      }
      param_1->field_0x36 = 0;
      rtos_alarm_start((RtosAlarm *)(&param_1->field_0x18),iVar1);
    }
  }
  return 0;
}
