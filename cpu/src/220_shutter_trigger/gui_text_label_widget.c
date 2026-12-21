#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_text_label.h"
#include "gui_leaf.h"
#include "gui_text_label_widget.h"

/* @k10d dispatch_event_with_flag @ 0x104b76ea
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * purpose:
 *   Dispatches an event to a handler, optionally via a fallback, and sets a status flag.
 * summary:
 *   Checks if the first field of the object in param_1 is zero. If so, it calls
 *   console_printf with a fixed address and the remaining parameters. It then invokes a
 *   function pointer stored at 0x1048ef1a, passing the object and param_2. Finally, it sets
 *   the byte at offset 9 of the object to 1.
 * @end */
void gui_text_label_widget_set_color(int *param_1,void *param_2,void *param_3,void *param_4)

{
  if (*param_1 == 0) {
    console_printf((void *)0x105b8b84/*ROM*/,param_2,param_3,param_4);
  }
  gui_text_label_set_color((GuiTextLabel *)(uintptr_t)((int)(*param_1)), (uint16_t)(uintptr_t)(param_2));
  *(uint8_t *)((int)param_1 + 9) = 1;
  return;
}

/* @k10d call_single_helper_104b771e @ 0x104b771e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function and returns.
 * summary:
 *   This function is a thin wrapper that invokes dispatch_event_with_flag and returns
 *   immediately. No arguments are passed and no local state is modified. The specific role
 *   of the helper is unknown, so the wrapper's behavior is purely mechanical delegation.
 * @end */
void gui_text_label_widget_set_color_alt(uint32_t param_x0, uint32_t param_x1, uint32_t param_x2, uint32_t param_x3)
{
  gui_text_label_widget_set_color((int *)(uint32_t)param_x0,(void *)(uint32_t)param_x1,(void *)(uint32_t)param_x2,(void *)(uint32_t)param_x3);
  return;
}

/* @k10d call_helper_and_set_flag_104b7726 @ 0x104b7726
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * @end */
void gui_text_label_widget_set_h_layout(uint32_t *obj_slot_ptr, uint16_t word_a, uint16_t word_b)

{
  gui_text_label_set_h_layout((GuiTextLabel *)(uintptr_t)((void *)*obj_slot_ptr), word_a, word_b);
  ((uint8_t *)obj_slot_ptr)[9] = 1;
  return;
}

/* @k10d call_helper_and_set_flag_104b7744 @ 0x104b7744
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * @end */
void gui_text_label_widget_set_v_layout(uint32_t *obj_ptr_slot, uint16_t word_a, uint16_t word_b)

{
  gui_text_label_set_v_layout((GuiTextLabel *)(uintptr_t)((void *)*obj_ptr_slot), word_a, word_b);
  ((uint8_t *)obj_ptr_slot)[9] = 1;
  return;
}

/* @k10d cls_105b8a9c_new @ 0x104b7762
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b8a9c; returns param_1)
 * unit: 221_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b8a9c (vtable 0x105b8a9c, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105b8a9c; returns param_1
 * @end */
cls_105b49ec * gui_text_label_widget_new(cls_105b8a9c *this_ptr)

{
  if ((this_ptr != NULL) ||
     (this_ptr = (cls_105b8a9c *)heap_alloc((void *)0x10), this_ptr != NULL)) {
    gui_leaf_new((GuiLeaf *)(void *)(this_ptr));
    ((cls_105b49ec *)this_ptr)->field_0xc = (uint32_t)&DAT_105b8a9c/*ROM*/;
  }
  return (cls_105b49ec *)this_ptr;
}

/* @k10d cls_105b8a9c_delete @ 0x104b7798
 * name: verified (structural evidence: stores vtable 0x105b8a9c to *this; heap_free(this) under (param_2 & 1))
 * unit: 221_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b8a9c (vtable 0x105b8a9c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b8a9c to *this; heap_free(this) under (param_2 & 1)
 * @end */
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
