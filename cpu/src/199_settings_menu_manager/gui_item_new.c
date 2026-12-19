/* @k10d gui_item_new @ 0x10494224
 * name: verified (structural evidence: heap_alloc(0x48) when NULL; stores vtable 0x105b48dc; returns param_1)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b48dc (vtable 0x105b48dc, 0x48 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x48) when NULL; stores vtable 0x105b48dc; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_item_new(cls_105b48dc *raw_self)
{
  GuiItem *self;

  if (raw_self != 0 ||
      (raw_self = (cls_105b48dc *)heap_alloc((void *)0x48), raw_self != 0)) {
    gui_component_new((cls_105b45e4 *)raw_self);
    self = (GuiItem *)(void *)raw_self;
    self->base.vtable = (const vtbl_entry *)GUI_VTABLE_ITEM;
    self->listener = 0;
    self->focusable = 1;
    self->active_state = 1;
    cls_105a5c2c_new((cls_105a5c2c *)&self->sub_items, 0);
    cls_105a5c2c_new((cls_105a5c2c *)&self->next_links, 0);
  }
  return (int)raw_self;
}
