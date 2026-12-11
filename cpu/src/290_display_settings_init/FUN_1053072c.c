/* @k10d FUN_1053072c @ 0x1053072c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 290_display_settings_init (address-natural: after free_object_if_flag_set_1053070a 0x1053070a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1053072c(int param_1,int param_2,int param_3)

{
  int iVar1;
  uint8_t *puVar2;
  int iVar3;
  
  puVar2 = *(uint8_t **)(*(int *)(param_1 + 8) + param_2 * 4);
  iVar1 = 0;
  iVar3 = 0x3ff;
  do {
    *(uint8_t *)(iVar1 + param_3) = *puVar2;
    *(uint8_t *)(iVar1 + 1 + param_3) = puVar2[1];
    *(uint8_t *)(iVar1 + 2 + param_3) = puVar2[2];
    *(uint8_t *)(param_3 + iVar1 + 3) = puVar2[3];
    puVar2 = puVar2 + 4;
    iVar3 = iVar3 + -1;
    iVar1 = iVar1 + 4;
  } while (-1 < iVar3);
  return;
}
