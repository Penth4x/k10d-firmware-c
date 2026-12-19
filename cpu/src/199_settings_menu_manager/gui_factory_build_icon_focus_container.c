/* @k10d gui_factory_build_icon_focus_container @ 0x10495f4e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x68-byte object, constructs it, and calls a virtual method with the result
 *   of a prior helper.
 * summary:
 *   Calls gui_factory_new_icon_drawable with the four input parameters to obtain an
 *   integer value. Allocates 0x68 bytes from the heap and, if successful, calls
 *   gui_focus_container_new to construct the object. Then invokes virtual slot 13 (offset 0x84) on
 *   the object's vtable with the constructed object, the integer from
 *   gui_factory_new_icon_drawable, and 0 as arguments. Returns the pointer to the newly
 *   allocated object.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_icon_focus_container(void *param_1,int param_2,void *param_3,void *param_4)

{
  int iVar1;
  cls_105b47b4 *pcVar2;
  
  iVar1 = gui_factory_new_icon_drawable(param_1,param_2,param_3,param_4);
  pcVar2 = (cls_105b47b4 *)heap_alloc((void *)0x68);
  if (pcVar2 != (cls_105b47b4 *)0x0) {
    gui_focus_container_new(pcVar2);
    (((vtbl_entry*)(pcVar2->field_0xc))[16].fn)
              ((int)&pcVar2->field_0x0 + (int)((vtbl_entry*)(pcVar2->field_0xc))[16].adj,iVar1,0);
  }
  return (int)pcVar2;
}
