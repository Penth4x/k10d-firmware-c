/* @k10d allocate_and_construct_object @ 0x10495dc6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105b44b4 * allocate_and_construct_object(uint32_t unused_desc)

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
