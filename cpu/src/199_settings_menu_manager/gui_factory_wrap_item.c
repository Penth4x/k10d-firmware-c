/* @k10d gui_factory_wrap_item @ 0x104960f6
 * name: verified (structural evidence: gui_item_new; vt[16])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Wraps a drawable in a GuiItem: allocates the item, then attaches the drawable via
 *   vtable slot 16.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_factory_wrap_item(void *unused_desc, uint32_t drawable_ptr)
{
  int item_obj;

  item_obj = gui_item_new((cls_105b48dc *)0x0);
  gui_comp_vcall2((GuiComponent *)(void *)item_obj, 16, (int)drawable_ptr, 0);
  return item_obj;
}
