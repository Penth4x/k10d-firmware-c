/* @k10d FUN_1053109c @ 0x1053109c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 218 bytes)
 * unit: 291_settings_manager (address-natural: after call_subroutine_and_return_0x2026 0x1053108a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1053109c(uint32_t param_1,uint8_t *param_2,int param_3)

{
  uint8_t *puVar1;
  int iVar2;
  
  puVar1 = (uint8_t *)(param_3 + 0x2038);
  *param_2 = 0;
  param_2[1] = 2;
  param_2[2] = 0x10;
  param_2[3] = 0x10;
  param_2[4] = 0x10;
  param_2[5] = 0x10;
  param_2 = param_2 + 6;
  iVar2 = 3;
  do {
    *param_2 = *puVar1;
    param_2[1] = puVar1[1];
    param_2[2] = puVar1[2];
    param_2[3] = puVar1[3];
    param_2 = param_2 + 4;
    iVar2 = iVar2 + -1;
    puVar1 = puVar1 + 4;
  } while (-1 < iVar2);
  puVar1 = (uint8_t *)(param_3 + 0x2c);
  iVar2 = 0x3ff;
  do {
    *param_2 = *puVar1;
    param_2[1] = puVar1[1];
    param_2[2] = puVar1[2];
    param_2[3] = puVar1[3];
    param_2 = param_2 + 4;
    iVar2 = iVar2 + -1;
    puVar1 = puVar1 + 4;
  } while (-1 < iVar2);
  puVar1 = (uint8_t *)(param_3 + 0x2038);
  iVar2 = 3;
  do {
    *param_2 = *puVar1;
    param_2[1] = puVar1[1];
    param_2[2] = puVar1[2];
    param_2[3] = puVar1[3];
    param_2 = param_2 + 4;
    iVar2 = iVar2 + -1;
    puVar1 = puVar1 + 4;
  } while (-1 < iVar2);
  puVar1 = (uint8_t *)(param_3 + 0x102c);
  iVar2 = 0x3ff;
  do {
    *param_2 = *puVar1;
    param_2[1] = puVar1[1];
    param_2[2] = puVar1[2];
    param_2[3] = puVar1[3];
    param_2 = param_2 + 4;
    iVar2 = iVar2 + -1;
    puVar1 = puVar1 + 4;
  } while (-1 < iVar2);
  return;
}
