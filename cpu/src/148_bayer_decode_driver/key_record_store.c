/* @k10d key_record_store @ 0x1046b38a
 * name: catalog (key_record_store) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 148_bayer_decode_driver (address-natural: after status_item_location 0x1046b2c0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void key_record_store(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  
  iVar1 = 0xf;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_1 + 4) = *(uint8_t *)(iVar1 + param_2);
  } while (iVar1 != 0);
  iVar1 = 0xf;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_1 + 0x13) = *(uint8_t *)(iVar1 + param_3);
  } while (iVar1 != 0);
  iVar1 = 0xf;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_1 + 0x22) = *(uint8_t *)(iVar1 + param_4);
  } while (iVar1 != 0);
  iVar1 = 0xf;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_1 + 0x31) = *(uint8_t *)(iVar1 + param_5);
  } while (iVar1 != 0);
  return;
}
