/* @k10d cpucom_irq15_task_new @ 0x1046701a
 * CpucomIrq15Task: ctor — heap_alloc(0x54), store vtable, init sub-objects.
 * VERIFIED: heap_alloc(0x54) when NULL; stores vtable 0x105a7ea0; returns param_1
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t * cpucom_irq15_task_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x54), param_1 != (uint32_t *)0x0)) {
    cls_1059e4e0_new(param_1);
    cls_1059e478_new(param_1 + 1);
    cls_1059e458_new((cls_1059e458 *)((param_1 + 2)));
    cls_105a2c1c_new((cls_105a2c1c *)((param_1 + 3)));
    cls_1059e408_new((cls_1059e408 *)((param_1 + 8)));
    *param_1 = 0x105a7ea0/*ROM*/;
    param_1[1] = 0x105a7ef0/*ROM*/;
    param_1[2] = 0x105a7f08/*ROM*/;
    param_1[7] = 0x105a7f28/*ROM*/;
    param_1[8] = 0x105a7f40/*ROM*/;
    cls_105a2af8_new((cls_105a2af8 *)((param_1 + 10)));
    param_1[0xc] = 0;
    param_1[0xd] = 0;
    param_1[0xe] = 0;
    cpucom_request_clone((char *)(param_1 + 0xf), 0);
  }
  return param_1;
}
