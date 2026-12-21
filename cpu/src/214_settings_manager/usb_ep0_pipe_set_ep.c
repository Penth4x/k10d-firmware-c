/* @k10d FUN_104b29ce @ 0x104b29ce
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 214_settings_manager (address-natural: after query_child_flag_zero 0x104b298a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool usb_ep0_pipe_set_ep(int param_1,int param_2)

{
  if (param_2 != 0) {
    *(int *)(param_1 + 8) = param_2;
  }
  return param_2 != 0;
}
