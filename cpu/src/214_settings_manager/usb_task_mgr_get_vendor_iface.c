/* @k10d FUN_104b0436 @ 0x104b0436
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 214_settings_manager (address-natural: after call_single_helper_on_object_104b0406 0x104b0406)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int usb_task_mgr_get_vendor_iface(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 8) == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = *(int *)(param_1 + 8) + 4;
  }
  return iVar1;
}
