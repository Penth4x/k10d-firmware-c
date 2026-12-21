/* @k10d cls_105b8a9c_new @ 0x104b7762
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b8a9c; returns param_1)
 * unit: 221_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b8a9c (vtable 0x105b8a9c, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105b8a9c; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_leaf.h"

cls_105b49ec * gui_text_label_widget_new(cls_105b8a9c *this_ptr)

{
  if ((this_ptr != NULL) ||
     (this_ptr = (cls_105b8a9c *)heap_alloc((void *)0x10), this_ptr != NULL)) {
    gui_leaf_new((GuiLeaf *)(void *)(this_ptr));
    ((cls_105b49ec *)this_ptr)->field_0xc = (uint32_t)&DAT_105b8a9c/*ROM*/;
  }
  return (cls_105b49ec *)this_ptr;
}
