/* @k10d gui_numeric_new @ 0x104956d8
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b4ff0; returns param_1)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b4ff0 (vtable 0x105b4ff0, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105b4ff0; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

cls_105b49ec * gui_numeric_new(cls_105b4ff0 *raw_self)
{
  if ((raw_self != (cls_105b4ff0 *)0x0) ||
     (raw_self = (cls_105b4ff0 *)heap_alloc((void *)0x10), (cls_105b49ec *)raw_self != (cls_105b49ec *)0x0)) {
    gui_leaf_new((cls_105b49ec *)raw_self);
    ((GuiComponent *)(void *)raw_self)->vtable = (const vtbl_entry *)GUI_VTABLE_NUMERIC;
  }
  return (cls_105b49ec *)raw_self;
}
