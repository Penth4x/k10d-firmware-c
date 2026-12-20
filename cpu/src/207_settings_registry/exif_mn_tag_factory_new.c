/* @k10d cls_105b6ac8_new @ 0x104a9b00
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105b6ac8; returns param_1)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b6ac8 (vtable 0x105b6ac8, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105b6ac8; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_factory_base.h"

cls_105b6a50 * exif_mn_tag_factory_new(cls_105b6ac8 *param_1)

{
  if ((param_1 != (cls_105b6ac8 *)0x0) ||
     (param_1 = (cls_105b6ac8 *)heap_alloc((void *)0xc), param_1 != (cls_105b6ac8 *)0x0)) {
    exif_tag_factory_base_new((ExifTagFactoryBase *)(uintptr_t)(&param_1->base_105b6a50));
    param_1->field_0x0 = (uintptr_t)((void *)0x105b6ac8/*ROM*/);
    param_1->field_0x4 = (uintptr_t)((void *)0x0);
    param_1->field_0x8 = (uintptr_t)((void *)0x0);
  }
  return (param_1 != (cls_105b6ac8 *)0x0) ? &param_1->base_105b6a50 : (cls_105b6a50 *)0x0;
}
