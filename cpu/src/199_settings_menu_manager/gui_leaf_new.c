/* @k10d gui_leaf_new @ 0x104946ea
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b49ec; returns param_1)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b49ec (vtable 0x105b49ec, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105b49ec; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_leaf_new(cls_105b49ec *raw_self)
{
  GuiComponent *self;

  if ((raw_self != NULL) ||
      (raw_self = (cls_105b49ec *)heap_alloc((void *)0x10), raw_self != NULL)) {
    gui_component_new((cls_105b45e4 *)raw_self);
    self = (GuiComponent *)(void *)raw_self;
    self->vtable = (const vtbl_entry *)GUI_VTABLE_LEAF;
  }
  return (int)raw_self;
}
