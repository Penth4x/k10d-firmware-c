/* @k10d FUN_104a75f4 @ 0x104a75f4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 206_settings_registry (address-natural: after cls_105b68e8_delete 0x104a746e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Instruction at (ram,0x104a7610) overlaps instruction at (ram,0x104a760e)
    */

uint32_t exif_mem_stream_write_u32(int param_1,int param_2,int param_3,int param_4)

{
  uint32_t uVar1;
  uint8_t *puVar2;
  int iVar3;
  int iVar4;
  
  param_4 = *(int *)(param_1 + 0x10) + param_4;
  if ((uint)(param_3 * 4 + param_4) < *(uint *)(param_1 + 8)) {
    puVar2 = (uint8_t *)(*(int *)(param_1 + 4) + param_4);
    if (*(char *)(param_1 + 0xc) == '\0') {
      if (param_3 != 0) {
        param_3 = param_3 + -3;
        iVar3 = 0;
        if (2 < param_3) {
          do {
            *puVar2 = (char)*(uint32_t *)(iVar3 + param_2);
            puVar2[1] = (char)((uint)*(uint32_t *)(iVar3 + param_2) >> 8);
            puVar2[2] = (char)((uint)*(uint32_t *)(param_2 + iVar3) >> 0x10);
            puVar2[3] = (char)((uint)*(uint32_t *)(param_2 + iVar3) >> 0x18);
            iVar4 = iVar3 + 4;
            puVar2[4] = (char)*(uint32_t *)(param_2 + iVar4);
            puVar2[5] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 8);
            puVar2[6] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 0x10);
            puVar2[7] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 0x18);
            iVar4 = iVar3 + 8;
            puVar2[8] = (char)*(uint32_t *)(param_2 + iVar4);
            puVar2[9] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 8);
            puVar2[10] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 0x10);
            puVar2[0xb] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 0x18);
            puVar2 = puVar2 + 0xc;
            param_3 = param_3 + -3;
            iVar3 = iVar3 + 0xc;
          } while (-1 < param_3);
        }
        for (param_3 = param_3 + 2; -1 < param_3; param_3 = param_3 + -1) {
          *puVar2 = (char)*(uint32_t *)(iVar3 + param_2);
          puVar2[1] = (char)((uint)*(uint32_t *)(iVar3 + param_2) >> 8);
          puVar2[2] = (char)((uint)*(uint32_t *)(param_2 + iVar3) >> 0x10);
          puVar2[3] = (char)((uint)*(uint32_t *)(param_2 + iVar3) >> 0x18);
          puVar2 = puVar2 + 4;
          iVar3 = iVar3 + 4;
        }
      }
    }
    else if (param_3 != 0) {
      param_3 = param_3 + -3;
      iVar3 = 0;
      if (2 < param_3) {
        do {
          *puVar2 = (char)((uint)*(uint32_t *)(iVar3 + param_2) >> 0x18);
          puVar2[1] = (char)((uint)*(uint32_t *)(iVar3 + param_2) >> 0x10);
          puVar2[2] = (char)((uint)*(uint32_t *)(param_2 + iVar3) >> 8);
          puVar2[3] = (char)*(uint32_t *)(param_2 + iVar3);
          iVar4 = iVar3 + 4;
          puVar2[4] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 0x18);
          puVar2[5] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 0x10);
          puVar2[6] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 8);
          puVar2[7] = (char)*(uint32_t *)(param_2 + iVar4);
          iVar4 = iVar3 + 8;
          puVar2[8] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 0x18);
          puVar2[9] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 0x10);
          puVar2[10] = (char)((uint)*(uint32_t *)(param_2 + iVar4) >> 8);
          puVar2[0xb] = (char)*(uint32_t *)(param_2 + iVar4);
          puVar2 = puVar2 + 0xc;
          param_3 = param_3 + -3;
          iVar3 = iVar3 + 0xc;
        } while (-1 < param_3);
      }
      param_3 = param_3 + 2;
      if (-1 < param_3) {
        do {
          *puVar2 = (char)((uint)*(uint32_t *)(iVar3 + param_2) >> 0x18);
          puVar2[1] = (char)((uint)*(uint32_t *)(iVar3 + param_2) >> 0x10);
          puVar2[2] = (char)((uint)*(uint32_t *)(param_2 + iVar3) >> 8);
          puVar2[3] = (char)*(uint32_t *)(param_2 + iVar3);
          puVar2 = puVar2 + 4;
          param_3 = param_3 + -1;
          iVar3 = iVar3 + 4;
        } while (-1 < param_3);
        return 1;
      }
    }
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}
