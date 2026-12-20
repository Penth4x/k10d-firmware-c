/* @k10d dispatch_virtual_slot_two_10375ff6 @ 0x10375ff6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 2 of an object obtained via a helper, passing a constant argument of
 *   1.
 * summary:
 *   The function checks a byte at an offset in param_1 but executes identical code in both
 *   branches. It calls menu_item_register to obtain an object pointer, then performs a
 *   virtual call to slot 2 (offset 0xc in the vtable) with the object as 'this' and 1 as
 *   the first argument. The byte check appears to be dead code or a placeholder since both
 *   branches are identical.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void dispatch_virtual_slot_two_10375ff6(cls_10558568 *menu_ctx, int index)

{
  int item;
  vtbl_entry *vtbl;
  int16_t this_adj;

  if (((uint8_t *)&menu_ctx->field_0x34)[index] == '\0') {
    item = menu_item_register((int)menu_ctx,0x3020072 + (uint32_t)index);
    vtbl = (vtbl_entry *)*(int *)(item + 0xc);
    this_adj = *(int16_t *)((int)vtbl + 8);
    vtbl[1].fn(item + this_adj, 1);
  }
  else {
    item = menu_item_register((int)menu_ctx,0x3020022 + (uint32_t)index);
    vtbl = (vtbl_entry *)*(int *)(item + 0xc);
    this_adj = *(int16_t *)((int)vtbl + 8);
    vtbl[1].fn(item + this_adj, 1);
  }
  return;
}
