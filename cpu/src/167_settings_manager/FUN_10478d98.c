/* @k10d FUN_10478d98 @ 0x10478d98
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 74 bytes)
 * unit: 167_settings_manager (address-natural: after dispatch_on_short_flag 0x10478d78)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10478d98(int param_1,ushort *param_2)

{
  ushort *puVar1;
  ushort uVar2;
  
  *param_2 = 0;
  *(uint8_t *)(param_2 + 1) = 0;
  puVar1 = *(ushort **)(param_1 + 0xea4c);
  if (puVar1 != (ushort *)0x0) {
    do {
      if ((*puVar1 == param_2[0x2c]) && (puVar1[1] == param_2[0x2d])) {
        uVar2 = puVar1[2];
        if (99 < uVar2) {
          uVar2 = 0;
        }
        *param_2 = uVar2;
        *(uint8_t *)(param_2 + 1) = *(uint8_t *)(puVar1 + 3);
        return;
      }
      puVar1 = *(ushort **)(puVar1 + 0x1c);
    } while (puVar1 != (ushort *)0x0);
  }
  return;
}
