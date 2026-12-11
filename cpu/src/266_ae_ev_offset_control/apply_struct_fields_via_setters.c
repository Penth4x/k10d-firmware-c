/* @k10d apply_struct_fields_via_setters @ 0x10501fce
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Reads fields from a struct and passes them to a series of setter functions at
 *   0x10456xxx.
 * summary:
 *   The function extracts values from the struct pointed to by param_3, including specific
 *   mappings for fields at offsets 0xc and 8, and calls a sequence of functions in the
 *   0x10456xxx range. It passes 16-bit and 32-bit values from various struct offsets to
 *   these individual setter functions. The target of these setters is not identified in the
 *   provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void apply_struct_fields_via_setters(uint32_t param_1,uint32_t param_2,uint8_t *param_3)

{
  uint8_t uVar1;
  int iVar2;
  uint32_t uVar3;
  
  iVar2 = *(int *)(param_3 + 0xc);
  if (iVar2 == 0) {
    uVar3 = 0;
LAB_10501ffc:
    FUN_104568a6((int *)(param_2), (short)(uVar3));
  }
  else {
    if (iVar2 == 1) {
      uVar3 = 1;
      goto LAB_10501ffc;
    }
    if (iVar2 == 2) {
      uVar3 = 2;
      goto LAB_10501ffc;
    }
    if (iVar2 == 3) {
      uVar3 = 3;
      goto LAB_10501ffc;
    }
  }
  iVar2 = *(int *)(param_3 + 8);
  if (iVar2 == 0) {
    uVar3 = 0;
  }
  else if (iVar2 == 4) {
    uVar3 = 4;
  }
  else if (iVar2 == 8) {
    uVar3 = 8;
  }
  else {
    if (iVar2 != 0xc) {
      uVar1 = *param_3;
      goto LAB_10502038;
    }
    uVar3 = 0xc;
  }
  FUN_104569e0((int *)(param_2), (ushort)(uVar3));
  uVar1 = *param_3;
LAB_10502038:
  FUN_10456860((int *)(param_2), (int)(uVar1));
  FUN_104568dc((int *)(param_2), (int)(param_3[1]));
  FUN_1045691c((int *)(param_2), (int)(param_3[2]));
  FUN_1045695c((int *)(param_2), (int)(param_3[3]));
  FUN_1045699e((int *)(param_2), (int)(param_3[4]));
  FUN_10456a10((int *)(param_2), (int)(param_3[0x2c]));
  FUN_10456a52((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x12)));
  FUN_10456a70((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x10)));
  FUN_10456a8e((int *)(param_2), (uint)(*(uint32_t *)(param_3 + 0x20)));
  FUN_10456aae((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x16)));
  FUN_10456acc((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x14)));
  FUN_10456aea((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x18)));
  FUN_10456b08((int *)(param_2), (uint)(*(uint32_t *)(param_3 + 0x1c)));
  FUN_10456b24((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x2e)), (ushort)(*(uint16_t *)(param_3 + 0x30)));
  FUN_10456b64((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x32)), (ushort)(*(uint16_t *)(param_3 + 0x34)));
  FUN_10456b96((int *)(param_2), (ushort)(*(uint16_t *)(param_3 + 0x36)), (ushort)(*(uint16_t *)(param_3 + 0x38)));
  FUN_10456bd6((int *)(param_2), (uint32_t *)(param_3 + 0x3c), (uint32_t)(*(uint32_t *)(param_3 + 0x44)));
  FUN_10456c10((int *)(param_2), (uint)(*(uint32_t *)(param_3 + 0x24)));
  FUN_10456c30((int *)(param_2), (uint)(*(uint32_t *)(param_3 + 0x28)));
  return;
}
