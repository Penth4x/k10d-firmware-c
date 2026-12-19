/* @k10d gui_factory_new_spacer @ 0x104960ca
 * name: verified (structural evidence: heap_alloc(0x14); cls_1061e4c0_new)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs a spacer component (0x14 bytes).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_1061e4c0 * gui_factory_new_spacer(uint32_t unused_desc)
{
  cls_1061e4c0 *obj_ptr;

  obj_ptr = (cls_1061e4c0 *)heap_alloc((void *)0x14);
  if (obj_ptr == (cls_1061e4c0 *)0x0) {
    obj_ptr = (cls_1061e4c0 *)0x0;
  }
  else {
    cls_1061e4c0_new(obj_ptr);
  }
  return obj_ptr;
}
