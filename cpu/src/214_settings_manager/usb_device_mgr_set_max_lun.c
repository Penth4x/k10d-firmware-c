/* @k10d FUN_104b1ed4 @ 0x104b1ed4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 214_settings_manager (address-natural: after invoke_virtual_method_on_nested_object_104b1ea6 0x104b1ea6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void usb_device_mgr_set_max_lun(int param_1,char param_2)

{
  **(char **)(*(int *)(param_1 + 0x24) + 0xc) = param_2 + -1;
  return;
}
