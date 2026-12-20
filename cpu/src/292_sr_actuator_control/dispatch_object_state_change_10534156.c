/* @k10d dispatch_object_state_change_10534156 @ 0x10534156
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Checks a flag at offset 9 and dispatches to a virtual method on an associated object or
 *   the object itself.
 * summary:
 *   The function branches on the byte at param_1 + 9. If zero, it retrieves a pointer from
 *   param_1 + 0x10 and calls a virtual method (slot 9) on the object at that pointer's
 *   offset 0xc. If non-zero, it calls gui_component_is_visible, and if successful, calls a
 *   virtual method (slot 18) on the object at param_1 + 0x10 + 0xc, followed by
 *   gui_drawable_bind_surface. Finally, it calls a virtual method (slot 21) on the
 *   object at param_1 + 0xc with argument 0. The return value is 0 in the non-zero branch,
 *   otherwise undefined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_drawable.h"
#include "gui_component.h"

uint32_t dispatch_object_state_change_10534156(cls_1061e4c0 *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  if (param_1->field_0x9 == '\0') {
    iVar1 = *(int *)(param_1->field_0x10 + 0xc);
    uVar2 = (((vtbl_entry*)(iVar1))[9].fn)(param_1->field_0x10 + (int)((vtbl_entry*)(iVar1))[9].adj);
  }
  else {
    iVar1 = gui_component_is_visible((GuiComponent *)(uintptr_t)(param_1));
    if ((iVar1 != 0) && (iVar1 = param_1->field_0x10, iVar1 != 0)) {
      uVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[18].fn)(((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[18].adj + iVar1);
      gui_drawable_bind_surface((GuiDrawable *)(uintptr_t)(uVar2));
    }
    (((vtbl_entry*)(param_1->field_0xc))[21].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0xc))[21].adj,0);
    uVar2 = 0;
  }
  return uVar2;
}
