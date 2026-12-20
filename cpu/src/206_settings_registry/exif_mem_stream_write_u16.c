/* @k10d FUN_104a7500 @ 0x104a7500
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 244 bytes)
 * unit: 206_settings_registry (address-natural: after cls_105b68e8_delete 0x104a746e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t exif_mem_stream_write_u16(int param_1,int param_2,int param_3,int param_4)

{
  uint32_t uVar1;
  uint8_t *puVar2;
  int iVar3;
  
  param_4 = *(int *)(param_1 + 0x10) + param_4;
  uVar1 = 0;
  if ((uint)(param_3 * 2 + param_4) < *(uint *)(param_1 + 8)) {
    puVar2 = (uint8_t *)(*(int *)(param_1 + 4) + param_4);
    if (*(char *)(param_1 + 0xc) == '\0') {
      if (param_3 != 0) {
        param_3 = param_3 + -3;
        iVar3 = 0;
        if (2 < param_3) {
          do {
            *puVar2 = (char)*(uint16_t *)(iVar3 + param_2);
            puVar2[1] = (char)((ushort)*(uint16_t *)(iVar3 + param_2) >> 8);
            puVar2[2] = (char)*(uint16_t *)(iVar3 + 2 + param_2);
            puVar2[3] = (char)((ushort)*(uint16_t *)(iVar3 + 2 + param_2) >> 8);
            puVar2[4] = (char)*(uint16_t *)(iVar3 + 4 + param_2);
            puVar2[5] = (char)((ushort)*(uint16_t *)(iVar3 + 4 + param_2) >> 8);
            puVar2 = puVar2 + 6;
            param_3 = param_3 + -3;
            iVar3 = iVar3 + 6;
          } while (-1 < param_3);
        }
        for (param_3 = param_3 + 2; -1 < param_3; param_3 = param_3 + -1) {
          *puVar2 = (char)*(uint16_t *)(iVar3 + param_2);
          puVar2[1] = (char)((ushort)*(uint16_t *)(iVar3 + param_2) >> 8);
          puVar2 = puVar2 + 2;
          iVar3 = iVar3 + 2;
        }
      }
    }
    else if (param_3 != 0) {
      param_3 = param_3 + -3;
      iVar3 = 0;
      if (2 < param_3) {
        do {
          *puVar2 = (char)((ushort)*(uint16_t *)(iVar3 + param_2) >> 8);
          puVar2[1] = (char)*(uint16_t *)(iVar3 + param_2);
          puVar2[2] = (char)((ushort)*(uint16_t *)(iVar3 + 2 + param_2) >> 8);
          puVar2[3] = (char)*(uint16_t *)(iVar3 + 2 + param_2);
          puVar2[4] = (char)((ushort)*(uint16_t *)(iVar3 + 4 + param_2) >> 8);
          puVar2[5] = (char)*(uint16_t *)(iVar3 + 4 + param_2);
          puVar2 = puVar2 + 6;
          param_3 = param_3 + -3;
          iVar3 = iVar3 + 6;
        } while (-1 < param_3);
      }
      param_3 = param_3 + 2;
      if (-1 < param_3) {
        do {
          *puVar2 = (char)((ushort)*(uint16_t *)(iVar3 + param_2) >> 8);
          puVar2[1] = (char)*(uint16_t *)(iVar3 + param_2);
          puVar2 = puVar2 + 2;
          param_3 = param_3 + -1;
          iVar3 = iVar3 + 2;
        } while (-1 < param_3);
        return 1;
      }
    }
    uVar1 = 1;
  }
  return uVar1;
}
