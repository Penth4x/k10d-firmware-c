/* @k10d gui_container_new @ 0x104934d4
 * name: verified (structural evidence: heap_alloc(0x68) when NULL; stores vtable 0x105b44b4; returns param_1)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b44b4 (vtable 0x105b44b4, 0x68 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x68) when NULL; stores vtable 0x105b44b4; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_component.h"

cls_105b48dc * gui_container_new(cls_105b44b4 *this_ptr)
{
  GuiContainer *self;

  if ((this_ptr != (cls_105b44b4 *)0x0) ||
      (this_ptr = (cls_105b44b4 *)heap_alloc((void *)0x68), (cls_105b48dc *)this_ptr != (cls_105b48dc *)0x0)) {
    gui_item_new((GuiItem *)(void *)(this_ptr));
    self = (GuiContainer *)(void *)this_ptr;
    self->base.base.vtable = (const vtbl_entry *)GUI_VTABLE_CONTAINER;
    cls_105a5c2c_new((cls_105a5c2c *)&self->children, 0);
    self->focused_item = (GuiComponent **)0;
    self->nav_enabled = 1;
  }
  return (cls_105b48dc *)this_ptr;
}
