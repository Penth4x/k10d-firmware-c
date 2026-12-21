/* @k10d cls_105a0648_new @ 0x1043c88c
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105a0648; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a0648 (vtable 0x105a0648, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105a0648; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"

cls_1059e2e0 * cls_105a0648_new(cls_105a0648 *param_1)

{
  if ((param_1 != (cls_105a0648 *)0x0) ||
     (param_1 = (cls_105a0648 *)heap_alloc((void *)0x10), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a0648/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a06c0/*ROM*/;
  }
  return (cls_1059e2e0 *)param_1;
}
