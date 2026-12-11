/* @k10d FUN_1050a788 @ 0x1050a788
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 58 bytes)
 * unit: 269_display_channel_manager (address-natural: after clone_struct_with_heap_alloc 0x1050a70e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1050a788(uint32_t *param_1,uint32_t *param_2)

{
  if (param_1 != param_2) {
    *param_1 = *param_2;
    param_1[1] = param_2[1];
    param_1[2] = param_2[2];
    param_1[3] = param_2[3];
    *(uint16_t *)(param_1 + 4) = *(uint16_t *)(param_2 + 4);
    *(uint16_t *)((int)param_1 + 0x12) = *(uint16_t *)((int)param_2 + 0x12);
    *(uint16_t *)(param_1 + 5) = *(uint16_t *)(param_2 + 5);
    *(uint16_t *)((int)param_1 + 0x16) = *(uint16_t *)((int)param_2 + 0x16);
    *(uint16_t *)(param_1 + 6) = *(uint16_t *)(param_2 + 6);
  }
  return;
}
