/* @k10d invoke_virtual_slot_8_1036c3ba @ 0x1036c3ba
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 019_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 8 of an object at iRam80018060 with a fixed this-adjustment and
 *   argument 0.
 * summary:
 *   The function performs a Cfront-style virtual call on the object pointer stored at
 *   iRam80018060. It reads the vtable pointer at offset 0x44 (slot 8) and the this-
 *   adjustment short at offset 0x40, then calls the method with the adjusted this pointer
 *   and a single argument of 0. No other side effects or callees are visible.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_8_1036c3ba(void)

{
  /* vtable base: the object pointer stored at global 0x80018060 */
  vtbl_entry *vtbl = (vtbl_entry *)iRam80018060;
  /* Cfront this-adjustment: signed 16-bit offset added to the object's address */
  int this_adj = (int)vtbl[8].adj + 0x80018060;
  vtbl[8].fn(this_adj, 0);
  return;
}
