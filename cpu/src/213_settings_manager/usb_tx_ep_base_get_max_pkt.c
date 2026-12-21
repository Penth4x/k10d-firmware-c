/* @k10d FUN_104ad10a @ 0x104ad10a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 213_settings_manager (address-natural: after invoke_virtual_slot_5_and_store_param 0x104ad0de)
 * purpose:
 *   Reached from the candidate only through 3 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint16_t usb_tx_ep_base_get_max_pkt(int param_1,int param_2)

{
  uint16_t uVar1;
  
  uVar1 = 0;
  if (param_2 == 0) {
    uVar1 = *(uint16_t *)(*(int *)(param_1 + 0xc) + (*(int *)(param_1 + 8) + -1) * 2);
  }
  else if (param_2 <= *(int *)(param_1 + 4)) {
    uVar1 = *(uint16_t *)(*(int *)(param_1 + 0xc) + (param_2 + -1) * 2);
  }
  return uVar1;
}
