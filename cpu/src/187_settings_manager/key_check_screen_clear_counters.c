/* @k10d key_check_screen_clear_counters @ 0x1048c3f4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 70 bytes)
 * unit: 187_settings_manager (address-natural: after key_check_screen_render 0x1048b532)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void key_check_screen_clear_counters(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = 0;
  *(uint8_t *)(param_1 + 0x11d) = 0;
  *(uint8_t *)(param_1 + 0x11e) = 0;
  *(uint8_t *)(param_1 + 0x11c) = 0;
  *(uint8_t *)(param_1 + 0x11f) = 0;
  *(uint8_t *)(param_1 + 0x120) = 0;
  *(uint8_t *)(param_1 + 0x121) = 0;
  *(uint8_t *)(param_1 + 0x122) = 0;
  *(uint8_t *)(param_1 + 0x123) = 0;
  iVar2 = 0x10;
  do {
    iVar3 = param_1 + 0x50;
    *(uint32_t *)(iVar1 + iVar3) = 0;
    *(uint32_t *)(iVar1 + 4 + iVar3) = 0;
    *(uint32_t *)(iVar3 + iVar1 + 8) = 0;
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 0xc;
  } while (-1 < iVar2);
  return;
}
