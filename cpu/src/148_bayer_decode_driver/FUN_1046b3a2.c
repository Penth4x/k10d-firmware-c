/* @k10d FUN_1046b3a2 @ 0x1046b3a2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 148_bayer_decode_driver (address-natural: after status_item_location 0x1046b2c0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1046b3a2(int param_1,uint32_t param_2,int param_3,int param_4)

{
  int r2_in;
  int r13_in;
  int iVar1;
  int iVar2;
  int caller_r14;
  char in_ZF;
  
  while (*(uint8_t *)(r13_in + r2_in) = *(uint8_t *)(r13_in + param_3), in_ZF == '\0') {
    r13_in = r13_in + -1;
    in_ZF = r13_in == 0;
  }
  iVar1 = 0xf;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_1 + 0x22) = *(uint8_t *)(iVar1 + param_4);
  } while (iVar1 != 0);
  iVar1 = *(int *)(caller_r14 + 4);
  iVar2 = 0xf;
  do {
    iVar2 = iVar2 + -1;
    *(uint8_t *)(iVar2 + param_1 + 0x31) = *(uint8_t *)(iVar2 + iVar1);
  } while (iVar2 != 0);
  return;
}
