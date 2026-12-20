/* @k10d cls_1061e470_new @ 0x10534028
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x1061e470; returns param_1)
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1061e470 (vtable 0x1061e470, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x1061e470; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_factory_base.h"

cls_105b6a50 * cls_1061e470_new(cls_1061e470 *param_1)

{
  if ((param_1 != (cls_1061e470 *)0x0) ||
     (param_1 = (cls_1061e470 *)heap_alloc((void *)0x10), param_1 != (cls_1061e470 *)0x0)) {
    exif_tag_factory_base_new((ExifTagFactoryBase *)(uintptr_t)(&param_1->base_105b6a50));
    param_1->field_0x0 = (uintptr_t)((void *)0x1061e470);
    param_1->field_0x4 = (uintptr_t)((void *)0x0);
    param_1->field_0x8 = (uintptr_t)((void *)0x0);
    param_1->field_0xc = (uintptr_t)((void *)0x0);
  }
  return (param_1 != (cls_1061e470 *)0x0) ? &param_1->base_105b6a50 : (cls_105b6a50 *)0x0;
}
