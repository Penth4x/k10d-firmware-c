/* @k10d gui_factory_wrap_box @ 0x10496286
 * name: verified (structural evidence: gui_box_new; vt[16])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Wraps a drawable in a GuiBox: allocates the box, then attaches the drawable via
 *   vtable slot 16.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_factory_wrap_box(void *unused_desc, uint32_t drawable_ptr)
{
  int box_obj;

  box_obj = (uintptr_t)(gui_box_new((cls_105b4cbc *)0x0));
  gui_comp_vcall2((GuiComponent *)(void *)box_obj, 16, (int)drawable_ptr, 0);
  return box_obj;
}
