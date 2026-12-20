/* @k10d get_setting_index_by_id_103d188a @ 0x103d188a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 070_settings_ui_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_settings_store.h"

uint32_t get_setting_index_by_id_103d188a(cls_10595f9c *param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  uint32_t tbl[2];

  if (param_2 == 0x18b0012) {
    tbl[0] = 0x018b0014;
    tbl[1] = 0x018b0015;
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0x91);
  }
  else if (param_2 == 0x18b0018) {
    tbl[0] = 0x018b001a;
    tbl[1] = 0x018b001b;
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0x92);
  }
  else if (param_2 == 0x18b001e) {
    tbl[0] = 0x018b0020;
    tbl[1] = 0x018b0021;
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0x93);
  }
  else if (param_2 == 0x18b0024) {
    tbl[0] = 0x018b0026;
    tbl[1] = 0x018b0027;
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0x94);
  }
  else {
    if (param_2 != 0x18b002a) {
      return 0x18b000d;
    }
    tbl[0] = 0x018b002c;
    tbl[1] = 0x018b002d;
    uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0x95);
  }
  iVar1 = 0xff;
  if (bRam10595f98 == uVar2) {
    iVar1 = 0;
  }
  if (bRam10595f99 == uVar2) {
    iVar1 = 1;
  }
  return ((uint)iVar1 < 2) ? tbl[iVar1] : 0;
}
