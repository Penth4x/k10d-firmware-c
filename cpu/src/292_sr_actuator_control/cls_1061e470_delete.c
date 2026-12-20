/* @k10d cls_1061e470_delete @ 0x1053406a
 * name: verified (structural evidence: stores vtable 0x1061e470 to *this; heap_free(this) under (param_2 & 1))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1061e470 (vtable 0x1061e470): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1061e470 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_factory_base.h"

void cls_1061e470_delete(cls_1061e470 *param_1,uint param_2)

{
  if (param_1 != (cls_1061e470 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x1061e470);
    exif_tag_factory_base_delete((ExifTagFactoryBase *)(uintptr_t)(&param_1->base_105b6a50),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
