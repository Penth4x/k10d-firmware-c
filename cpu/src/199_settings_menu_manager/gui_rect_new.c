/* @k10d gui_rect_new @ 0x10494b04
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b4bbc; returns param_1)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b4bbc (vtable 0x105b4bbc, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105b4bbc; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_rect_new(cls_105b4bbc *raw_self)
{
  GuiComponent *self;

  if ((raw_self != (cls_105b4bbc *)0x0) ||
      (raw_self = (cls_105b4bbc *)heap_alloc((void *)0x10), (cls_105b49ec *)raw_self != (cls_105b49ec *)0x0)) {
    gui_leaf_new((cls_105b49ec *)raw_self);
    self = (GuiComponent *)(void *)raw_self;
    self->vtable = (const vtbl_entry *)GUI_VTABLE_RECT;
  }
  return (int)(cls_105b49ec *)raw_self;
}
