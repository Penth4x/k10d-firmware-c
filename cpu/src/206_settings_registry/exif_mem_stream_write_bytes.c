/* @k10d FUN_104a74a4 @ 0x104a74a4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 92 bytes)
 * unit: 206_settings_registry (address-natural: after cls_105b68e8_delete 0x104a746e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t exif_mem_stream_write_bytes(int param_1,int param_2,int param_3,int param_4)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = 0;
  param_4 = *(int *)(param_1 + 0x10) + param_4;
  if ((uint)(param_4 + param_3) < *(uint *)(param_1 + 8)) {
    iVar2 = 0;
    param_4 = *(int *)(param_1 + 4) + param_4;
    if (param_3 != 0) {
      param_3 = param_3 + -3;
      if (2 < param_3) {
        do {
          *(uint8_t *)(iVar2 + param_4) = *(uint8_t *)(iVar2 + param_2);
          iVar3 = iVar2 + 2;
          *(uint8_t *)(iVar2 + 1 + param_4) = *(uint8_t *)(iVar2 + 1 + param_2);
          iVar2 = iVar2 + 3;
          param_3 = param_3 + -3;
          *(uint8_t *)(iVar3 + param_4) = *(uint8_t *)(iVar3 + param_2);
        } while (-1 < param_3);
      }
      for (param_3 = param_3 + 2; -1 < param_3; param_3 = param_3 + -1) {
        *(uint8_t *)(iVar2 + param_4) = *(uint8_t *)(iVar2 + param_2);
        iVar2 = iVar2 + 1;
      }
    }
    uVar1 = 1;
  }
  return uVar1;
}
