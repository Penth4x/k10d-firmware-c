/* @k10d invoke_virtual_slot_10_1036b74c @ 0x1036b74c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 019_menu_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_10_1036b74c(int *obj)

{
  vtbl_entry *vtable = (vtbl_entry *)(*obj);
  vtbl_entry *slot = &vtable[10];
  slot->fn((int)slot->adj + (int)obj);
  return;
}
