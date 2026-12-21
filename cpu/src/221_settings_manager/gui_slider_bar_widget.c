#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_slider_bar.h"
#include "gui_leaf.h"
#include "gui_slider_bar_widget.h"

/* @k10d call_helper_and_set_byte_flag @ 0x104b77d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 221_settings_manager (unit names are model-proposed)
 * @end */
void gui_slider_bar_widget_set_range(int *param_1,uint16_t param_2,uint16_t param_3)

{
  gui_slider_bar_set_range((GuiSliderBar *)(uintptr_t)(*param_1),param_2,param_3);
  *(uint8_t *)((int)param_1 + 9) = 1;
  return;
}

/* @k10d cls_105b8bc4_new @ 0x104b77ec
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b8bc4; returns param_1)
 * unit: 221_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b8bc4 (vtable 0x105b8bc4, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105b8bc4; returns param_1
 * @end */
cls_105b49ec * gui_slider_bar_widget_new(cls_105b8bc4 *param_1)

{
  if ((param_1 != (cls_105b8bc4 *)0x0) ||
     (param_1 = (cls_105b8bc4 *)heap_alloc((void *)0x10), (cls_105b49ec *)param_1 != (cls_105b49ec *)0x0)) {
    gui_leaf_new((GuiLeaf *)(void *)(param_1));
    ((cls_105b49ec *)param_1)->field_0xc = (uint32_t)&DAT_105b8bc4/*ROM*/;
  }
  return (cls_105b49ec *)param_1;
}

/* @k10d cls_105b8bc4_delete @ 0x104b7822
 * name: verified (structural evidence: stores vtable 0x105b8bc4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 221_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b8bc4 (vtable 0x105b8bc4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b8bc4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void gui_slider_bar_widget_delete(cls_105b8bc4 *param_1,uint param_2)

{
  if (param_1 != (cls_105b8bc4 *)0x0) {
    param_1->field_0xc = (uint)(uintptr_t)&DAT_105b8bc4/*ROM*/;
    gui_leaf_delete((GuiLeaf *)(void *)(param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
