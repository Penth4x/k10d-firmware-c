/* @k10d gui_factory_wrap_progress_bar @ 0x1049618c
 * name: verified (structural evidence: cls_105b989c_new; vt[16])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Wraps a drawable in a GuiProgressBar: allocates the progress bar, then attaches the
 *   drawable via vtable slot 16.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_factory_wrap_progress_bar(void *unused_desc, uint32_t drawable_ptr)
{
  int progress_obj;

  progress_obj = cls_105b989c_new((cls_105b989c *)0x0);
  gui_comp_vcall2((GuiComponent *)(void *)progress_obj, 16, (int)drawable_ptr, 0);
  return progress_obj;
}
