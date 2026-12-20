/* @k10d dispatch_virtual_call_via_vtable @ 0x1048d250
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 189_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object stored at offset 0x30 of the input structure.
 * summary:
 *   The function first calls a helper at 0x1048cc66 with the object pointer and three
 *   parameters. It then dereferences the object's vtable pointer at offset 0x20, retrieves
 *   the function pointer at vtable offset 0x24, and performs a virtual call with a this-
 *   adjustment. Finally, it calls call_helper_if_field_nonzero_1048d4b2 with the object
 *   pointer and the constant 1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_drawable.h"

void dispatch_virtual_call_via_vtable(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint16_t param_5,uint16_t param_6)

{
  int iVar1;
  
  gui_drawable_set_geom((GuiDrawable *)(uintptr_t)((uint16_t *)(*(uint32_t *)(param_1 + 0x30))), (int)(param_1 + 4), (uint16_t)(param_2), (uint16_t)(param_3), (uint8_t)(*(uint8_t *)(param_1 + 0x18)), (uint8_t)(*(uint8_t *)(param_1 + 0x19)));   /* stack args: stock stb @(r15+3/+7) */
  iVar1 = *(int *)(*(int *)(param_1 + 0x30) + 0x20);
  (((vtbl_entry*)(iVar1))[4].fn)
            (*(int *)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[4].adj,param_4,param_5,param_6);
  call_helper_if_field_nonzero_1048d4b2(*(uint32_t *)(param_1 + 0x30),1);
  return;
}
