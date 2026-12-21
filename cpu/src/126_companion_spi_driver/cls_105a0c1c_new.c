/* @k10d cls_105a0c1c_new @ 0x10441686
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105a0c1c; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a0c1c (vtable 0x105a0c1c, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105a0c1c; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"

/* WARNING: Struct "cls_105a0c1c": ignoring multiple overlapping fields */

int cls_105a0c1c_new(cls_105a0c1c *param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  
  if ((param_1 != (cls_105a0c1c *)0x0) ||
     (param_1 = (cls_105a0c1c *)heap_alloc((void *)0x1c), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a0c1c/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a0c4c/*ROM*/;
    ((cls_1059e2e0 *)param_1)->field3_0x10 = *param_2;
    ((cls_1059e2e0 *)param_1)->field4_0x14 = param_2[1];
    uVar1 = param_2[3];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field5_0x18 = uVar1;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(&param_1->base_1059e2b8),param_2[2]);
    uVar1 = *(uint32_t *)&((cls_1059e2e0 *)param_1)->field5_0x18;   /* ld @(r13,r8),r5 with r13=0x18: ONE big-endian word */
    irq_source_driver_base_bind_irq((IrqSourceDriverBase *)param_1,uVar1);
  }
  return (int)(cls_1059e2e0 *)param_1;
}
