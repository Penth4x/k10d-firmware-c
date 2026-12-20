/* @k10d dispatch_event_to_object_slots @ 0x104a9e88
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 207_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_pkt_x.h"
#include "cpucom_status_channel.h"

uint32_t dispatch_event_to_object_slots(cls_105b6d94 *param_1,int param_2,uint32_t param_3)

{
  int *piVar1;
  uint32_t uVar2;
  cls_105a7014 cStack_14;
  
  if (param_2 == 0xb0001) {
    empty_stub_function_103b76f0(0);
    empty_noop_stub_103b76f2(0);
    piVar1 = (int *)(param_1->field_0x24);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1,0xd0001,param_3);
    }
  }
  else if (param_2 == 0xb0002) {
    empty_stub_function_103b76f0(0);
    empty_noop_stub_103b76f2(0);
    piVar1 = (int *)(param_1->field_0x28);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1,0xd0002,param_3);
    }
  }
  else if (param_2 == 0xa0014) {
    cpucom_pkt_x_new((CpucomPktX *)(uintptr_t)(&cStack_14));
    cpucom_status_get_pkt_x((CpucomStatusChannel *)(uintptr_t)((int)param_1->field_0x20),&cStack_14);
    uVar2 = cpucom_pkt_x_get_field((CpucomPktX *)(uintptr_t)((int)(&cStack_14)), 0);
    param_1->field_0x3c = uVar2;
    uVar2 = cpucom_pkt_x_get_field((CpucomPktX *)(uintptr_t)((int)(&cStack_14)), 2);
    param_1->field_0x40 = uVar2;
    uVar2 = cpucom_pkt_x_get_field((CpucomPktX *)(uintptr_t)((int)(&cStack_14)), 1);
    param_1->field_0x44 = uVar2;
    uVar2 = cpucom_pkt_x_get_field((CpucomPktX *)(uintptr_t)((int)(&cStack_14)), 3);
    param_1->field_0x48 = uVar2;
    piVar1 = (int *)(param_1->field_0x30);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1,0xd0004,0);
    }
    cpucom_pkt_x_delete((CpucomPktX *)(uintptr_t)(&cStack_14), 2);
  }
  return 1;
}
