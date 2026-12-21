#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_text_label.h"
#include "gui_leaf.h"
#include "gui_text_label_widget.h"
#include "console_uart.h"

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
void gui_text_label_widget_set_color(GuiTextLabelWidget *self, void *color, void *param_3, void *param_4)
{
  if (self->base.drawable == (void *)0x0) {
    console_printf((void *)0x105b8b84/*ROM*/, color, param_3, param_4);
  }
  gui_text_label_set_color((GuiTextLabel *)self->base.drawable, (uint16_t)(uintptr_t)color);
  self->base.dirty = 1;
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
void gui_text_label_widget_set_color_alt(GuiTextLabelWidget *self, uint32_t param_x1, uint32_t param_x2, uint32_t param_x3)
{
  gui_text_label_widget_set_color(self, (void *)(uintptr_t)param_x1, (void *)(uintptr_t)param_x2, (void *)(uintptr_t)param_x3);
  return;
}

/* @k10d call_helper_and_set_flag_104b7726 @ 0x104b7726
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * @end */
void gui_text_label_widget_set_h_layout(GuiTextLabelWidget *self, uint16_t word_a, uint16_t word_b)
{
  gui_text_label_set_h_layout((GuiTextLabel *)self->base.drawable, word_a, word_b);
  self->base.dirty = 1;
  return;
}

/* @k10d call_helper_and_set_flag_104b7744 @ 0x104b7744
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * @end */
void gui_text_label_widget_set_v_layout(GuiTextLabelWidget *self, uint16_t word_a, uint16_t word_b)
{
  gui_text_label_set_v_layout((GuiTextLabel *)self->base.drawable, word_a, word_b);
  self->base.dirty = 1;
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
GuiTextLabelWidget *gui_text_label_widget_new(GuiTextLabelWidget *self)
{
  if ((self != (GuiTextLabelWidget *)0x0) ||
     (self = (GuiTextLabelWidget *)heap_alloc((void *)0x10), self != (GuiTextLabelWidget *)0x0)) {
    gui_leaf_new(&self->base);
    self->base.vtable = (const vtbl_entry *)&DAT_105b8a9c/*ROM*/;
  }
  return self;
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
void gui_text_label_widget_delete(GuiTextLabelWidget *self, uint param_2)
{
  if (self != (GuiTextLabelWidget *)0x0) {
    self->base.vtable = (const vtbl_entry *)&DAT_105b8a9c/*ROM*/;
    gui_leaf_delete(&self->base, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
