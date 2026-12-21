/* @k10d cls_105b8a9c_delete @ 0x104b7798
 * name: verified (structural evidence: stores vtable 0x105b8a9c to *this; heap_free(this) under (param_2 & 1))
 * unit: 221_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b8a9c (vtable 0x105b8a9c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b8a9c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_leaf.h"

void gui_text_label_widget_delete(cls_105b8a9c *param_1,uint param_2)

{
  if (param_1 != (cls_105b8a9c *)0x0) {
    *(uint32_t *)&param_1->field_0xc = (uint32_t)&DAT_105b8a9c/*ROM*/;
    gui_leaf_delete((GuiLeaf *)(void *)(param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
