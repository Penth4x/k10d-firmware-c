/* @k10d gui_yuv_bitmap_new @ 0x1048d774
 * name: verified (structural evidence: heap_alloc(0x28) when NULL; stores vtable 0x105b3e0c; returns param_1)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3e0c (vtable 0x105b3e0c, 0x28 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x28) when NULL; stores vtable 0x105b3e0c; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_drawable.h"

int gui_yuv_bitmap_new(cls_105b3e0c *param_1)

{
  if ((param_1 != (cls_105b3e0c *)0x0) ||
     (param_1 = (cls_105b3e0c *)heap_alloc((void *)0x28), (cls_105b3cdc *)param_1 != (cls_105b3cdc *)0x0)) {
    gui_drawable_new((GuiDrawable *)(uintptr_t)((cls_105b3cdc *)param_1));
    ((cls_105b3cdc *)param_1)->field_0x20 = (uint32_t)&DAT_105b3e0c/*ROM*/;
    param_1->field_0x24 = 0x0;
  }
  return (int)(cls_105b3cdc *)param_1;
}
