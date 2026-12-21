/* @k10d configure_menu_item_states_103d0366 @ 0x103d0366
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 066_settings_menu (unit names are model-proposed)
 * purpose:
 *   Sets the state of UI elements based on a specific setting value and mode.
 * summary:
 *   The function retrieves a setting value (ID 0x9d) and uses it to index into a local
 *   array of element IDs (0x192000f-0x1920022). It calls a virtual method (slot 1) on
 *   objects obtained via menu_item_register, passing 0 or 1 as the second argument, which
 *   likely toggles visibility or active state. The specific elements updated depend on the
 *   setting value and the current mode (param_2).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "battery_monitor.h"
#include "top_lcd_subsystem.h"
#include "camera_settings_store.h"
#include "ui_screen_base.h"

uint configure_menu_item_states_103d0366(cls_10595e74 *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  uint uVar4;
  uint32_t uVar5;
  uint auStack_3c [13];
  
  iVar1 = (int)(uintptr_t)top_lcd_subsystem_get_instance();
  uVar5 = *(uint32_t *)(iVar1 + 8);
  iVar2 = menu_item_register((int)param_1->field_0x0,0x192000b);
  uVar4 = 0x192000f;
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register((int)param_1->field_0x0,0x192000c);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  if (param_2 == 0x192001a) {
    auStack_3c[0] = 0x1920012;
    auStack_3c[1] = 0x1920014;
    auStack_3c[2] = 0x1920016;
    uVar4 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0x9d);
    if (uVar4 == 0) {
      iVar2 = menu_item_register((int)param_1->field_0x0,0x1920025);
      (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
      iVar2 = menu_item_register((int)param_1->field_0x0,0x1920024);
      (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
    }
    else if (uVar4 == 1) {
      iVar2 = menu_item_register((int)param_1->field_0x0,0x1920025);
      (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
      iVar2 = menu_item_register((int)param_1->field_0x0,0x1920024);
      (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
    }
    else if (uVar4 == 2) {
      iVar2 = menu_item_register((int)param_1->field_0x0,0x1920025);
      (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
      iVar2 = menu_item_register((int)param_1->field_0x0,0x1920024);
      (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
    }
    iVar2 = 0xff;
    if (bRam10595e70 == uVar4) {
      iVar2 = 0;
    }
    if (bRam10595e71 == uVar4) {
      iVar2 = 1;
    }
    if (bRam10595e72 == uVar4) {
      iVar2 = 2;
    }
    if (iVar2 != 0xff) { uVar4 = auStack_3c[iVar2]; }
    iVar2 = menu_item_register((int)param_1->field_0x0,0x192001e);
    (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
    iVar2 = menu_item_register((int)param_1->field_0x0,0x192001d);
    (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
    iVar2 = menu_item_register((int)param_1->field_0x0,0x192001c);
    (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
    iVar2 = menu_item_register((int)param_1->field_0x0,0x192001b);
    (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
    auStack_3c[3] = 0x192001e;
    auStack_3c[4] = 0x192001e;
    auStack_3c[5] = 0x192001d;
    auStack_3c[6] = 0x192001c;
    auStack_3c[7] = 0x192001b;
    pvVar3 = (void *)(param_1->field_0x0);
    iVar2 = battery_monitor_get_body_level((BatteryMonitor *)(uintptr_t)(uVar5));
    iVar2 = menu_item_register((int)pvVar3,auStack_3c[iVar2 + 3]);
    (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
    iVar2 = menu_item_register((int)param_1->field_0x0,0x1920022);
    (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
    iVar2 = menu_item_register((int)param_1->field_0x0,0x1920021);
    (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
    iVar2 = menu_item_register((int)param_1->field_0x0,0x1920020);
    (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
    iVar2 = menu_item_register((int)param_1->field_0x0,0x192001f);
    (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
    auStack_3c[8] = 0x1920022;
    auStack_3c[9] = 0x1920022;
    auStack_3c[10] = 0x1920021;
    auStack_3c[0xb] = 0x1920020;
    auStack_3c[0xc] = 0x192001f;
    pvVar3 = (void *)(param_1->field_0x0);
    iVar1 = battery_monitor_get_grip_level((BatteryMonitor *)(uintptr_t)(*(uint32_t *)(iVar1 + 8)));
    iVar1 = menu_item_register((int)pvVar3,auStack_3c[iVar1 + 8]);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8),1);
  }
  return uVar4;
}
