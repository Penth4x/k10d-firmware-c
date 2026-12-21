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
#include "img_engine_400d_driver.h"

void write_exposure_params_to_mmio(int param_1,uint8_t *param_2)

{
  uint8_t uVar1;
  uint8_t uVar2;
  uint8_t uVar3;
  uint32_t uVar4;
  int iVar5;
  
  img_engine_400d_set_ctrl02_field_a((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (int)(*param_2));
  img_engine_400d_set_ctrl02_field_b((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (int)(param_2[1]));
  img_engine_400d_set_ctrl02_field_c((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (int)(param_2[2]));
  img_engine_400d_set_ctrl02_field_d((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (int)(param_2[3]));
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
  img_engine_400d_set_ctrl02_mode((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(uVar4));
LAB_104ef552:
  img_engine_400d_set_reg_0010((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 8)));
  img_engine_400d_set_reg_0012((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 10)));
  img_engine_400d_set_reg_0014((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint)(*(uint32_t *)(param_2 + 0xc)));
  img_engine_400d_set_reg_0018((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint)(*(uint32_t *)(param_2 + 0x10)));
  img_engine_400d_set_reg_0020((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x14)));
  img_engine_400d_set_reg_0024((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint)(*(uint32_t *)(param_2 + 0x18)));
  img_engine_400d_set_reg_0028((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint)(*(uint32_t *)(param_2 + 0x1c)));
  img_engine_400d_set_reg_002c((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint)(*(uint32_t *)(param_2 + 0x20)));
  img_engine_400d_set_reg_0040((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x24)));
  img_engine_400d_set_reg_0042((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x26)));
  img_engine_400d_set_reg_0044((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x28)));
  img_engine_400d_set_reg_0046((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x2a)));
  img_engine_400d_set_reg_0048((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x2c)));
  img_engine_400d_set_reg_004a((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x2e)));
  img_engine_400d_set_reg_004c((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x30)));
  img_engine_400d_set_reg_004e((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (ushort)(*(uint16_t *)(param_2 + 0x32)));
  uVar4 = *(uint32_t *)(param_1 + 0x10);
  uVar1 = param_2[0x34];
  uVar2 = param_2[0x35];
  uVar3 = param_2[0x36];
  img_engine_400d_set_regs_0070_0072((uint32_t)(uVar4), (ushort)(uVar1), (short)(uVar2), (short)(uVar3), (byte)(param_2[0x37]));
  img_engine_400d_set_reg_0050((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x38) >> 0x10));
  img_engine_400d_set_reg_0052((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x38) & 0xffff));
  img_engine_400d_set_reg_0060((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x3c) >> 0x10));
  img_engine_400d_set_reg_0062((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x3c) & 0xffff));
  img_engine_400d_set_reg_0064((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x40) >> 0x10));
  img_engine_400d_set_reg_0066((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x40) & 0xffff));
  img_engine_400d_set_reg_0068((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x44) >> 0x10));
  img_engine_400d_set_reg_006a((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x44) & 0xffff));
  img_engine_400d_set_reg_006c((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x48) >> 0x10));
  img_engine_400d_set_reg_006e((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint16_t)(*(uint *)(param_2 + 0x48) & 0xffff));
  img_engine_400d_set_reg_0074((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x4c]));
  img_engine_400d_set_reg_0075((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x4e]));
  img_engine_400d_set_reg_0076((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x50]));
  img_engine_400d_set_reg_0077((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x52]));
  img_engine_400d_set_reg_0078((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x4d]));
  img_engine_400d_set_reg_0079((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x4f]));
  img_engine_400d_set_reg_007a((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x51]));
  img_engine_400d_set_reg_007b((uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint8_t)(param_2[0x53]));
  return;
}
