/* @k10d write_parameter_block_to_mmio @ 0x10502484
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Writes a 16-word parameter block to a device via a series of MMIO register writes.
 * summary:
 *   The function takes a base address (param_2 + 4) and a pointer to a 16-word array
 *   (param_3). It iterates through the array, calling a sequence of 16 distinct functions
 *   (0x104550ca through 0x104554f0) to write each word to a specific register offset. One
 *   call (0x10455192) takes three words from the array as arguments. The specific device
 *   and register map are not identified in the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void write_parameter_block_to_mmio(uint32_t param_1,int param_2,uint16_t *param_3)

{
  uint16_t uVar1;
  uint16_t uVar2;
  uint16_t uVar3;
  uintptr_t sp;
  uint8_t *puVar4;
  uint8_t auStack_10 [4];
  
  puVar4 = auStack_10;
  param_2 = param_2 + 4;
  FUN_104550ca((int *)(param_2), (ushort)(*param_3));
  FUN_104550e8((int *)(param_2), (ushort)(param_3[1]));
  FUN_10455106((int *)(param_2), (ushort)(param_3[2]));
  FUN_10455120((int *)(param_2), (ushort)(param_3[3]));
  FUN_1045513a((int *)(param_2), (ushort)(param_3[4]));
  FUN_10455164((int *)(param_2), (short)(param_3[5]));
  FUN_10455200((int *)(param_2), (ushort)(param_3[6]));
  FUN_1045522e((int *)(param_2), (short)(param_3[7]));
  FUN_10455260((int *)(param_2), (ushort)(param_3[8]));
  FUN_1045528e((int *)(param_2), (short)(param_3[9]));
  uVar1 = param_3[10];
  uVar2 = param_3[0xb];
  uVar3 = param_3[0xc];
  *(uint16_t *)(puVar4 + 2) = param_3[0xd];
  FUN_10455192((int *)(param_2), (uint)(uVar1), (uint)(uVar2), (uint)(uVar3), (ushort)(param_3[0xd]));   /* stack arg: stock stores it at @(r15+2, halfword at +0x1a) */
  FUN_104554c6((int *)(param_2), (ushort)(param_3[0xe]));
  FUN_104554d4((int *)(param_2), (ushort)(param_3[0xf]));
  FUN_104554e2((int *)(param_2), (ushort)(param_3[0x10]));
  FUN_104554f0((int *)(param_2), (ushort)(param_3[0x11]));
  return;
}
