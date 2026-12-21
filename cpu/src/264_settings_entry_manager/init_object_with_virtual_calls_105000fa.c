/* @k10d init_object_with_virtual_calls_105000fa @ 0x105000fa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 264_settings_entry_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_semaphore.h"
#include "rtos_alarm.h"
#include "service_registry.h"

/* WARNING: Struct "cls_105d4c70": ignoring multiple overlapping fields */

uint32_t init_object_with_virtual_calls_105000fa(cls_105d4c70 *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  cls_1059e408 *pcVar3;
  int iVar4;
  
  pvVar1 = (void *)service_registry_get_instance();
  uVar2 = service_registry_lookup(pvVar1,0xc0);
  param_1->field_0x14 = uVar2;
  iVar4 = *(int *)(param_1->field_0x18 + 4);
  pcVar3 = (cls_1059e408 *)&param_1->field_0x4;
  (((vtbl_entry*)(iVar4))[3].fn)
            (param_1->field_0x18 + 4 + (int)((vtbl_entry*)(iVar4))[3].adj,pcVar3,0x8000000e/*SDRAM*/);
  iVar4 = *(int *)(param_1->field_0x18 + 4);
  (((vtbl_entry*)(iVar4))[3].fn)
            (param_1->field_0x18 + 4 + (int)((vtbl_entry*)(iVar4))[3].adj,pcVar3,0x8000000f/*SDRAM*/);
  iVar4 = *(int *)(param_1->field_0x18 + 4);
  (((vtbl_entry*)(iVar4))[3].fn)
            (param_1->field_0x18 + 4 + (int)((vtbl_entry*)(iVar4))[3].adj,pcVar3,0x80000010/*SDRAM*/);
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)(&((uint32_t *)&(param_1->field_0x1c))[1]), 1, 1);
  rtos_alarm_create((RtosAlarm *)(&((uint32_t *)&(param_1->field_0x4))[2]));
  return 1;
}
