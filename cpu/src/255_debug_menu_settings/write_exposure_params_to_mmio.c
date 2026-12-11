/* @k10d write_exposure_params_to_mmio @ 0x104ef4cc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Writes a series of exposure and sensor parameters from a struct to an MMIO device via a
 *   sequence of setter calls.
 * summary:
 *   The function takes a pointer to a device context (param_1) and a parameter struct
 *   (param_2). It extracts the device handle from param_1+0x10 and calls a series of
 *   functions at addresses 0x1044cf6e through 0x1044d49c, passing individual fields from
 *   param_2. It specifically maps an integer field at param_2+4 to specific values (0,
 *   0x400, 0x600, 0x200) before writing it, and splits several 32-bit fields into high and
 *   low 16-bit parts. The specific subsystem (e.g., AE, sensor) is not identifiable from
 *   the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void write_exposure_params_to_mmio(int param_1,uint8_t *param_2)

{
  uint8_t uVar1;
  uint8_t uVar2;
  uint8_t uVar3;
  uint32_t uVar4;
  int iVar5;
  uintptr_t sp;
  uint8_t *puVar6;
  uint8_t auStack_14 [4];
  
  puVar6 = auStack_14;
  FUN_1044cf6e((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (int)(*param_2));
  FUN_1044cfb4((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (int)(param_2[1]));
  FUN_1044d02a((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (int)(param_2[2]));
  FUN_1044d06a((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (int)(param_2[3]));
  iVar5 = *(int *)(param_2 + 4);
  if (iVar5 == 0) {
    uVar4 = 0;
  }
  else if (iVar5 == 1) {
    uVar4 = 0x400;
  }
  else if (iVar5 == 2) {
    uVar4 = 0x600;
  }
  else {
    if (iVar5 != 3) goto LAB_104ef552;
    uVar4 = 0x200;
  }
  FUN_1044cffa((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(uVar4));
LAB_104ef552:
  FUN_1044d0ec((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 8)));
  FUN_1044d10a((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 10)));
  FUN_1044d128((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint)(*(uint32_t *)(param_2 + 0xc)));
  FUN_1044d14c((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint)(*(uint32_t *)(param_2 + 0x10)));
  FUN_1044d170((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x14)));
  FUN_1044d192((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint)(*(uint32_t *)(param_2 + 0x18)));
  FUN_1044d1b6((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint)(*(uint32_t *)(param_2 + 0x1c)));
  FUN_1044d1da((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint)(*(uint32_t *)(param_2 + 0x20)));
  FUN_1044d1fe((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x24)));
  FUN_1044d20e((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x26)));
  FUN_1044d21e((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x28)));
  FUN_1044d22e((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x2a)));
  FUN_1044d286((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x2c)));
  FUN_1044d296((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x2e)));
  FUN_1044d2a6((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x30)));
  FUN_1044d2b6((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x32)));
  uVar4 = *(uint32_t *)(param_1 + 0x10);
  uVar1 = param_2[0x34];
  uVar2 = param_2[0x35];
  uVar3 = param_2[0x36];
  puVar6[3] = param_2[0x37];
  ((void (*)())FUN_1044d3de)((uint32_t)(uVar4), (ushort)(uVar1), (short)(uVar2), (short)(uVar3));
  FUN_1044d316((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x38) >> 0x10));
  FUN_1044d320((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x38) & 0xffff));
  FUN_1044d33e((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x3c) >> 0x10));
  FUN_1044d348((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x3c) & 0xffff));
  FUN_1044d352((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x40) >> 0x10));
  FUN_1044d35c((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x40) & 0xffff));
  FUN_1044d366((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x44) >> 0x10));
  FUN_1044d370((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x44) & 0xffff));
  FUN_1044d37a((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x48) >> 0x10));
  FUN_1044d384((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x48) & 0xffff));
  FUN_1044d456((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x4c]));
  FUN_1044d46a((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x4e]));
  FUN_1044d47e((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x50]));
  FUN_1044d492((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x52]));
  FUN_1044d460((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x4d]));
  FUN_1044d474((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x4f]));
  FUN_1044d488((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x51]));
  FUN_1044d49c((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x53]));
  return;
}
