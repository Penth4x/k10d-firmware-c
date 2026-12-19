/* @k10d gui_box_new @ 0x10494ba4
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b4cbc; returns param_1)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b4cbc (vtable 0x105b4cbc, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105b4cbc; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

cls_105b49ec * gui_box_new(cls_105b4cbc *raw_self)
{
  GuiComponent *self;

  if ((raw_self != (cls_105b4cbc *)0x0) ||
      (raw_self = (cls_105b4cbc *)heap_alloc((void *)0x10), (cls_105b49ec *)raw_self != (cls_105b49ec *)0x0)) {
    gui_leaf_new((cls_105b49ec *)raw_self);
    self = (GuiComponent *)(void *)raw_self;
    self->vtable = (const vtbl_entry *)GUI_VTABLE_BOX;
  }
  return (cls_105b49ec *)raw_self;
}
