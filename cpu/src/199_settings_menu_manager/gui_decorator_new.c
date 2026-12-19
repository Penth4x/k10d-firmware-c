/* @k10d gui_decorator_new @ 0x104947d2
 * name: verified (structural evidence: heap_alloc(0x4c) when NULL; stores vtable 0x105b4ad4; returns param_1)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b4ad4 (vtable 0x105b4ad4, 0x4c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4c) when NULL; stores vtable 0x105b4ad4; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

cls_105b48dc * gui_decorator_new(cls_105b4ad4 *raw_self)
{
  GuiDecoratorItem *self;

  if ((raw_self != (cls_105b4ad4 *)0x0) ||
      (raw_self = (cls_105b4ad4 *)heap_alloc((void *)0x4c), (cls_105b48dc *)raw_self != (cls_105b48dc *)0x0)) {
    gui_item_new((cls_105b48dc *)raw_self);
    self = (GuiDecoratorItem *)(void *)raw_self;
    self->base.base.vtable = (const vtbl_entry *)GUI_VTABLE_DECORATOR;
    self->wrapped = (GuiComponent *)0;
  }
  return (cls_105b48dc *)raw_self;
}
