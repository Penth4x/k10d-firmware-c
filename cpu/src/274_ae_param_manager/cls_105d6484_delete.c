/* @k10d cls_105d6484_delete @ 0x105174dc
 * name: verified (structural evidence: stores vtable 0x105d6484 to *this; heap_free(this) under (param_2 & 1))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d6484 (vtable 0x105d6484): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d6484 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_factory_base.h"

void cls_105d6484_delete(cls_105d6484 *param_1,uint param_2)

{
  if (param_1 != (cls_105d6484 *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_105d6484/*ROM*/;
    exif_tag_factory_base_delete((ExifTagFactoryBase *)(uintptr_t)(&param_1->base_105b6a50),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
