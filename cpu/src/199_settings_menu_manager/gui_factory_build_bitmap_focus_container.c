/* @k10d gui_factory_build_bitmap_focus_container @ 0x10495f06
 * name: verified (structural evidence: new_bitmap_drawable; heap_alloc(0x68); gui_focus_container_new; vt[16])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a bitmap focus container: creates the drawable, allocates and constructs a
 *   GuiFocusContainer, then attaches the drawable via vtable slot 16.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_factory_build_bitmap_focus_container(void *desc, int r5_in, void *arg3, void *arg4)
{
  int drawable_ret;
  cls_105b47b4 *obj_ptr;

  drawable_ret = gui_factory_new_bitmap_drawable(desc, r5_in, (uint32_t)(arg3), (uint32_t)(arg4));
  obj_ptr = (cls_105b47b4 *)heap_alloc((void *)0x68);
  if (obj_ptr != (cls_105b47b4 *)0x0) {
    gui_focus_container_new(obj_ptr);
    gui_comp_vcall2((GuiComponent *)(void *)obj_ptr, 16, drawable_ret, 0);
  }
  return (int)obj_ptr;
}
