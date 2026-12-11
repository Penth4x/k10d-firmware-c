/* @k10d FUN_10410360 @ 0x10410360
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 256 bytes)
 * unit: 097_display_spi_state (address-natural: after invoke_virtual_slot_twelve 0x1041032e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10410360(int param_1,uint param_2,uint param_3)

{
  short sVar1;
  short sVar2;
  
  if (0x75814 < param_2) {
    param_2 = 0x75814;
  }
  if (0x75814 < param_3) {
    param_3 = 0x75814;
  }
  sVar1 = (short)((param_3 * 0x5ff + 0x3ac0a) / 0x75814);
  sVar2 = (short)((param_2 * 0x5ff + 0x3ac0a) / 0x75814);
  if (*(char *)(param_1 + 0xbd) == '\0') {
    *(short *)(param_1 + 0x9a) = sVar2 + *(short *)(param_1 + 0xa8);
    sVar1 = sVar1 + *(short *)(param_1 + 0xaa);
  }
  else {
    *(short *)(param_1 + 0x9a) = sVar2;
  }
  *(short *)(param_1 + 0x9c) = sVar1;
  if (0x5ff < *(ushort *)(param_1 + 0x9a)) {
    *(uint16_t *)(param_1 + 0x9a) = 0x5ff;
  }
  if (0x5ff < *(ushort *)(param_1 + 0x9c)) {
    *(uint16_t *)(param_1 + 0x9c) = 0x5ff;
  }
  return;
}
