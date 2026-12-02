/* @k10d dispatch_virtual_call_on_pair @ 0x10382d0e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on one or two objects retrieved via menu_item_register based
 *   on two flag parameters.
 * summary:
 *   The function calls menu_item_register twice with param_1 to obtain two object pointers
 *   (iVar1, iVar2). It then performs a Cfront-style virtual call on slot 2 (offset 0xc) of
 *   these objects. The specific object and arguments depend on param_2 and param_3: if
 *   param_2 is 0, it calls on both with argument 0; if param_3 is 0, it calls on the first
 *   with argument 1; otherwise, it calls on the second with no arguments. The role of
 *   menu_item_register and the objects is unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dispatch_virtual_call_on_pair(int menu_base, int flag_zero, int flag_one)

{
  int obj_first;
  int obj_second;
  int vtbl;

  obj_first  = menu_item_register(menu_base);
  obj_second = menu_item_register(menu_base);

  if (flag_zero == 0) {
    vtbl = *(int *)(obj_first + 0xc);
    (*(void (**)(int, int))(vtbl + 12))(
        *(short *)(vtbl + 8) + obj_first, 0);
    vtbl = *(int *)(obj_second + 0xc);
    (*(void (**)(int, int))(vtbl + 12))(
        *(short *)(vtbl + 8) + obj_second, 0);
  }
  else if (flag_one == 0) {
    vtbl = *(int *)(obj_first + 0xc);
    (*(void (**)(int, int))(vtbl + 12))(
        *(short *)(vtbl + 8) + obj_first, 1);
  }
  else {
    vtbl = *(int *)(obj_second + 0xc);
    (*(void (**)(int))(vtbl + 12))(
        *(short *)(vtbl + 8) + obj_second);
  }
  return;
}
