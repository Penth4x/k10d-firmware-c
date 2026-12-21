/* @k10d handle_event_0x1020002 @ 0x104aa654
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 209_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_batt_channel.h"
#include "cpucom_batt_info.h"

uint32_t battery_monitor_on_batt_reply(cls_105b6e5c *param_1,int param_2)

{
  short sVar1;
  int *piVar2;
  uint32_t uVar3;
  int iVar4;
  cls_105a5d5c acStack_14 [3];
  
  if (param_2 == 0x1020002) {
    cpucom_batt_info_new((CpucomBattInfo *)(uintptr_t)(acStack_14));
    cpucom_batt_get_info((CpucomBattChannel *)(uintptr_t)((int)param_1->field_0x10),acStack_14);
    cpucom_batt_info_copy_out((CpucomBattInfo *)(uintptr_t)((int)(acStack_14)), (void *)(uintptr_t)((int)(param_1->field_0xc)));
    set_flg_obj(&param_1->field_0x1c, 0x1);
    piVar2 = (int *)((uintptr_t)(param_1->field_0x14));
    if ((piVar2 != (int *)0x0) && (param_1->field_0x18 == '\0')) {
      iVar4 = *piVar2;
      sVar1 = *(short *)(iVar4 + 0x18);
      uVar3 = battery_monitor_get_active_level((int)(param_1));
      (((vtbl_entry*)(iVar4))[3].fn)((int)sVar1 + (int)piVar2,0xe0001,uVar3);
    }
    cpucom_batt_info_delete((CpucomBattInfo *)(uintptr_t)(acStack_14),2);
  }
  return 0;
}
