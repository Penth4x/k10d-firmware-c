/* @k10d key_record_copy_newly_asserted @ 0x1046b2ee
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 148_bayer_decode_driver (address-natural: after status_item_location 0x1046b2c0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void key_record_copy_newly_asserted(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0xf;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_2) = *(uint8_t *)(iVar1 + param_1 + 0x13);
  } while (iVar1 != 0);
  return;
}
