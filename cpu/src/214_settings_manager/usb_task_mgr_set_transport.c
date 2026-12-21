/* @k10d FUN_104b041e @ 0x104b041e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 214_settings_manager (address-natural: after call_single_helper_on_object_104b0406 0x104b0406)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void usb_task_mgr_set_transport(int *param_1,uint32_t param_2)

{
  *(uint32_t *)(*param_1 + 0x2c) = param_2;
  return;
}
