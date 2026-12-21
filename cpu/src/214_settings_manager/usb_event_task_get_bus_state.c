/* @k10d FUN_104afe4e @ 0x104afe4e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 42 bytes)
 * unit: 214_settings_manager (address-natural: after store_result_and_set_flag_104afe1e 0x104afe1e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t usb_event_task_get_bus_state(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = 0;
  if (*(int *)(param_1 + 0x48) != 0) {
    iVar2 = *(int *)(*(int *)(param_1 + 0x48) + 4);
    if (iVar2 == 1) {
      uVar1 = 1;
    }
    else if ((iVar2 == 2) || (iVar2 == 3)) {
      uVar1 = 2;
    }
    else {
      uVar1 = 0;
    }
  }
  return uVar1;
}
