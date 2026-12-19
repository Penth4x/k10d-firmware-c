/* @k10d gui_rounded_rect_new @ 0x104955fe
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b4ef0; returns param_1)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b4ef0 (vtable 0x105b4ef0, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105b4ef0; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

cls_105b4ef0 * gui_rounded_rect_new(cls_105b4ef0 *raw_self)
{
  if ((raw_self != (cls_105b4ef0 *)0x0) ||
     (raw_self = (cls_105b4ef0 *)heap_alloc((void *)0x10), raw_self != (cls_105b4ef0 *)0x0)) {
    gui_rect_new((cls_105b4bbc *)raw_self);
    ((GuiComponent *)(void *)raw_self)->vtable = (const vtbl_entry *)GUI_VTABLE_ROUNDED_RECT;
  }
  return raw_self;
}
