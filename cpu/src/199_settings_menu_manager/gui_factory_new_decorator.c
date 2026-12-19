/* @k10d gui_factory_new_decorator @ 0x1049609e
 * name: verified (structural evidence: heap_alloc(0x4c); gui_decorator_new)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs a GuiDecoratorItem (0x4c bytes).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105b4ad4 * gui_factory_new_decorator(uint32_t unused_desc)
{
  cls_105b4ad4 *obj_ptr;

  obj_ptr = (cls_105b4ad4 *)heap_alloc((void *)0x4c);
  if (obj_ptr == (cls_105b4ad4 *)0x0) {
    obj_ptr = (cls_105b4ad4 *)0x0;
  }
  else {
    gui_decorator_new(obj_ptr);
  }
  return obj_ptr;
}
