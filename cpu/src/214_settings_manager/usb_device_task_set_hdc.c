/* @k10d FUN_104b358e @ 0x104b358e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 214_settings_manager (address-natural: after call_subobject_then_set_flag 0x104b3558)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool usb_device_task_set_hdc(int param_1,int param_2)

{
  if (param_2 != 0) {
    *(int *)(param_1 + 0x48) = param_2;
  }
  return param_2 != 0;
}
