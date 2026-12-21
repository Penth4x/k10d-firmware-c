/* @k10d cls_105a28b4_new @ 0x10457782
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105a28b4; returns param_1)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a28b4 (vtable 0x105a28b4, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105a28b4; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"

cls_1059e2e0 * cls_105a28b4_new(cls_105a28b4 *param_1)

{
  if ((param_1 != (cls_105a28b4 *)0x0) ||
     (param_1 = (cls_105a28b4 *)heap_alloc((void *)0x14), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a28b4/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a28e4/*ROM*/;
    ((cls_1059e2e0 *)param_1)->field3_0x10 = 0;
  }
  return (cls_1059e2e0 *)param_1;
}
