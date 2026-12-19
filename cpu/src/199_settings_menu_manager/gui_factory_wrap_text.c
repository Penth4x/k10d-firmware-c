/* @k10d gui_factory_wrap_text @ 0x10496222
 * name: verified (structural evidence: gui_text_component_new; vt[16])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Wraps a drawable in a GuiTextComponent: allocates the text component, then attaches the
 *   drawable via vtable slot 16.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_factory_wrap_text(void *unused_desc, uint32_t drawable_ptr)
{
  int text_obj;

  text_obj = (uintptr_t)(gui_text_component_new((cls_105b46cc *)0x0));
  gui_comp_vcall2((GuiComponent *)(void *)text_obj, 16, (int)drawable_ptr, 0);
  return text_obj;
}
