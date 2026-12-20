/* @k10d exif_jpeg_adobergb_builder_delete @ 0x1049cbec
 * name: verified (structural evidence: stores vtable 0x105b5b0c to *this; heap_free(this) under (param_2 & 1))
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b5b0c (vtable 0x105b5b0c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b5b0c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void exif_jpeg_adobergb_builder_delete(cls_105b5b0c *param_1,uint param_2)

{
  if (param_1 != (cls_105b5b0c *)0x0) {
    param_1->field_0x8 = 0x105b5b0c/*ROM*/;
    cls_105b6554_delete((cls_105b6554 *)&param_1->field_0x1dc,2);
    cls_105d6c88_delete((cls_105d6c88 *)&param_1->field_0x1a8,2);
    cls_105d6ce0_delete((cls_105d6ce0 *)&param_1->field_0x144,2);
    destroy_cls_105b6a00_members(&param_1->field_0xfc,2);
    cls_105b6aa0_delete((cls_105b6aa0 *)&param_1->field_0xec,2);
    destroy_cls_105b6a00_members(&param_1->field_0xb4,2);
    destroy_cls_105b6a00_members(&param_1->field_0x7c,2);
    destroy_cls_105b6a00_members(&param_1->field_0x44,2);
    destroy_cls_105b6a00_members(&param_1->field_0xc,2);
    cls_105b68b0_delete((int)(param_1),(uint)(0));
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
