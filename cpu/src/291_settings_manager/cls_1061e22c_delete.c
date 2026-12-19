/* @k10d cls_1061e22c_delete @ 0x10531ad4
 * name: verified (structural evidence: stores vtable 0x1061e22c to *this; heap_free(this) under (param_2 & 1))
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1061e22c (vtable 0x1061e22c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1061e22c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_makernote_visitor.h"

void cls_1061e22c_delete(cls_1061e22c *param_1,uint param_2)

{
  if (param_1 != (cls_1061e22c *)0x0) {
    param_1->field_0x0 = 0x1061e22c;
    param_1->field_0x8 = 0x1061e25c;
    reset_vtable_and_free_if_flagged_104cee74(&param_1->field_0x4,0);
    exif_tag_visitor_base_delete((ExifTagVisitorBase *)param_1, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
