/* @k10d gui_container_get_drawable @ 0x104939d8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object if a preceding check returns zero and the object's
 *   first field is non-zero.
 * summary:
 *   Invokes an unnamed function at 0x10493dac; if it returns 0, retrieves a pointer via
 *   gui_container_find_default_focus. If the first integer of that pointer is non-zero, it performs
 *   a virtual call using the vtable pointer at offset 0xc, specifically invoking the
 *   function at vtable offset 0x94 with a this-adjustment from offset 0x90. Returns the
 *   result of the initial check or the virtual call.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_container_get_drawable(cls_105b4dac *param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  iVar2 = gui_component_get_drawable((uint32_t *)param_1);
  if (iVar2 == 0) {
    piVar3 = (int *)gui_container_find_default_focus((uint32_t)(param_1));
    iVar1 = *piVar3;
    if (iVar1 != 0) {
      iVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[18].fn)
                        (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[18].adj + iVar1);
    }
  }
  return iVar2;
}
