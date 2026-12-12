/* @k10d FUN_10522118 @ 0x10522118
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 280_settings_manager (address-natural: after cls_105d8ab4_delete 0x105220e0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10522118(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x10) = param_2;
  *(uint32_t *)(param_1 + 0x20) = 1;
  *(uint16_t *)(param_1 + 0xc) = 0x4009;
  return;
}
