/* @k10d pef_raw_exif_builder_delete @ 0x1049fa42
 * name: verified (structural evidence: stores vtable 0x105b5c34 to *this; heap_free(this) under (param_2 & 1))
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b5c34 (vtable 0x105b5c34): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b5c34 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void pef_raw_exif_builder_delete(cls_105b5c34 *param_1,uint param_2)

{
  if (param_1 != (cls_105b5c34 *)0x0) {
    param_1->field_0x8 = 0x105b5c34/*ROM*/;
    cls_105b6554_delete((cls_105b6554 *)&param_1->field_0x1d0,2);
    pef_exif_ifd_tag_filler_delete((cls_105b5cbc *)&param_1->field_0x1a0,2);
    pef_ifd0_tag_filler_delete((cls_105b5c6c *)&param_1->field_0x13c,2);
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
