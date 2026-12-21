/* @k10d FUN_104b1ec2 @ 0x104b1ec2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 214_settings_manager (address-natural: after invoke_virtual_method_on_nested_object_104b1ea6 0x104b1ea6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int usb_device_mgr_get_hdc_iface(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x48) == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = *(int *)(param_1 + 0x48) + 0x1c;
  }
  return iVar1;
}
