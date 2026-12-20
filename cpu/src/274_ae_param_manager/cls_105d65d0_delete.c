/* @k10d cls_105d65d0_delete @ 0x10518176
 * name: verified (structural evidence: stores vtable 0x105d65d0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d65d0 (vtable 0x105d65d0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d65d0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_mn_tag_filler.h"
#include "exif_ifd_table.h"
#include "exif_makernote_wrapper.h"
#include "exif_builder_base.h"
#include "exif_ifd_tag_filler_base.h"

/* WARNING: Struct "cls_105d65d0": ignoring overlapping field "field_0x1e4" */

void cls_105d65d0_delete(cls_105d65d0 *param_1,uint param_2)

{
  if (param_1 != (cls_105d65d0 *)0x0) {
    param_1->field_0x8 = 0x105d65d0/*ROM*/;
    exif_mn_tag_filler_delete((ExifMakerNoteTagFiller *)(uintptr_t)((cls_105b6554 *)&((uint32_t *)&(param_1->field_0x1b4))[12]),2);
    exif_ifd_tag_filler_base_delete((ExifIfdTagFillerBase *)(uintptr_t)((cls_105b6174 *)&param_1->field_0x1b4), 2);
    cls_105d6608_delete((cls_105d6608 *)&param_1->field_0x140,2);
    exif_ifd_table_delete((ExifIfdTable *)(uintptr_t)(&param_1->field_0xfc),2);
    exif_makernote_wrapper_delete((ExifMakerNoteWrapper *)(uintptr_t)((cls_105b6aa0 *)&param_1->field_0xec),2);
    exif_ifd_table_delete((ExifIfdTable *)(uintptr_t)(&param_1->field_0xb4),2);
    exif_ifd_table_delete((ExifIfdTable *)(uintptr_t)(&param_1->field_0x7c),2);
    exif_ifd_table_delete((ExifIfdTable *)(uintptr_t)(&param_1->field_0x44),2);
    exif_ifd_table_delete((ExifIfdTable *)(uintptr_t)(&param_1->field_0xc),2);
    exif_builder_base_delete((ExifBuilderBase *)param_1,(uint)(0));
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
