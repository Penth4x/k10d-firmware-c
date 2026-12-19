/* @k10d gui_factory_wrap_numeric @ 0x1049615a
 * name: verified (structural evidence: gui_numeric_new; vt[16])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Wraps a drawable in a GuiNumeric: allocates the numeric, then attaches the drawable via
 *   vtable slot 16.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_numeric.h"
#include "gui_component.h"

int gui_factory_wrap_numeric(void *unused_desc, uint32_t drawable_ptr)
{
  int numeric_obj;

  numeric_obj = (uintptr_t)(gui_numeric_new((GuiNumeric *)0x0));
  gui_comp_vcall2((GuiComponent *)(void *)numeric_obj, 16, (int)drawable_ptr, 0);
  return numeric_obj;
}
