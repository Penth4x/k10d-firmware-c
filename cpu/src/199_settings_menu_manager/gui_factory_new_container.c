/* @k10d gui_factory_new_container @ 0x10495dc6
 * name: verified (structural evidence: heap_alloc(0x68); gui_container_new)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs a GuiContainer (0x68 bytes).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105b44b4 * gui_factory_new_container(uint32_t unused_desc)
{
  cls_105b44b4 *obj_ptr;

  obj_ptr = (cls_105b44b4 *)heap_alloc((void *)0x68);
  if (obj_ptr == (cls_105b44b4 *)0x0) {
    obj_ptr = (cls_105b44b4 *)0x0;
  }
  else {
    gui_container_new(obj_ptr);
  }
  return obj_ptr;
}
