/* @k10d FUN_104ac68e @ 0x104ac68e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 211_settings_manager (address-natural: after dispatch_on_param_two 0x104ac66e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t usb_rx_ep_take_status(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = *(uint32_t *)(param_1 + 0x34);
  *(uint32_t *)(param_1 + 0x34) = 0;
  return uVar1;
}
