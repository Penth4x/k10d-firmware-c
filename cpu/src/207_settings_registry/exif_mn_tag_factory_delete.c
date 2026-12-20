/* @k10d cls_105b6ac8_delete @ 0x104a9b3e
 * name: verified (structural evidence: stores vtable 0x105b6ac8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b6ac8 (vtable 0x105b6ac8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b6ac8 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_factory_base.h"

void exif_mn_tag_factory_delete(cls_105b6ac8 *param_1,uint param_2)

{
  if (param_1 != (cls_105b6ac8 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105b6ac8/*ROM*/);
    exif_tag_factory_base_delete((ExifTagFactoryBase *)(uintptr_t)(&param_1->base_105b6a50),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
