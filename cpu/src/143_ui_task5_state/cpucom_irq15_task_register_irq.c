/* @k10d cpucom_irq15_task_register_irq @ 0x104671e6
 * CpucomIrq15Task: register IRQ listener via vtable slot 3 on +0x34 irq_drv.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t cpucom_irq15_task_register_irq(void *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(*(int *)((int)param_1 + 0x34) + 4);
  (((vtbl_entry*)(iVar1))[3].fn)
            (*(int *)((int)param_1 + 0x34) + 4 + (int)((vtbl_entry*)(iVar1))[3].adj,(int)param_1 + 0x20,0
            );
  return 1;
}
