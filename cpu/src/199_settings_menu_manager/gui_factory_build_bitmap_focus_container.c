/* @k10d gui_factory_build_bitmap_focus_container @ 0x10495f06
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x68-byte object, constructs it, and invokes a virtual method with a
 *   computed value.
 * summary:
 *   Calls gui_factory_new_bitmap_drawable with the input parameters to obtain an integer
 *   value. Allocates 0x68 bytes from the heap and initializes the object via
 *   gui_focus_container_new. Invokes virtual slot 13 (offset 0x84) on the object's vtable pointer
 *   (at offset 0x1c) with the computed integer and 0. Returns the pointer to the allocated
 *   object.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_bitmap_focus_container(void *param_1,int param_2,void *param_3,void *param_4)

{
  int iVar1;
  cls_105b47b4 *pcVar2;
  
  iVar1 = gui_factory_new_bitmap_drawable((void *)(param_1),(int)(param_2),(uint32_t)(param_3),(uint32_t)(param_4));
  pcVar2 = (cls_105b47b4 *)heap_alloc((void *)0x68);
  if (pcVar2 != (cls_105b47b4 *)0x0) {
    gui_focus_container_new(pcVar2);
    (((vtbl_entry*)(pcVar2->field_0xc))[16].fn)
              ((int)&pcVar2->field_0x0 + (int)((vtbl_entry*)(pcVar2->field_0xc))[16].adj,iVar1,0);
  }
  return (int)pcVar2;
}
