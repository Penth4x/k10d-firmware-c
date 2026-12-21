/* @k10d FUN_104af78c @ 0x104af78c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 213_settings_manager (address-natural: after allocate_buffer_if_null 0x104af774)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool usb_msc_bot_fsm_stop(int *param_1)

{
  int iVar1;
  
  iVar1 = *param_1;
  if (iVar1 == 1) {
    *param_1 = 0;
  }
  return iVar1 != 1;
}
