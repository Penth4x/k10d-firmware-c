/* @k10d gui_factory_wrap_rounded_rect @ 0x104961f0
 * name: verified (structural evidence: gui_rounded_rect_new; vt[16])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Wraps a drawable in a GuiRoundedRect: allocates the rounded rect, then attaches the
 *   drawable via vtable slot 16.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_rounded_rect.h"
#include "gui_component.h"

int gui_factory_wrap_rounded_rect(void *unused_desc, uint32_t drawable_ptr)
{
  int rounded_obj;

  rounded_obj = (uintptr_t)(gui_rounded_rect_new((GuiRoundedRect *)0x0));
  gui_comp_vcall2((GuiComponent *)(void *)rounded_obj, 16, (int)drawable_ptr, 0);
  return rounded_obj;
}
