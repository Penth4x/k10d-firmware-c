/* @k10d cls_105d6484_new @ 0x1051749a
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105d6484; returns param_1)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d6484 (vtable 0x105d6484, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105d6484; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_factory_base.h"

cls_105b6a50 * cls_105d6484_new(cls_105d6484 *obj)

{
  if ((obj != (cls_105d6484 *)0x0) ||
     (obj = (cls_105d6484 *)heap_alloc((void *)0x10), obj != (cls_105d6484 *)0x0)) {
    
    exif_tag_factory_base_new((ExifTagFactoryBase *)(uintptr_t)(&obj->base_105b6a50));
    obj->field_0x0 = (uint32_t)&DAT_105d6484/*ROM*/;
    obj->field_0x4 = 0;
    obj->field_0x8 = 0;
    obj->field_0xc = 0;
  }
  return (obj != (cls_105d6484 *)0x0) ? &obj->base_105b6a50 : (cls_105b6a50 *)0x0;
}
