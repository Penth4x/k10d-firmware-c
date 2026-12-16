/* @k10d write_parameter_block_to_target @ 0x104eb9ee
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Writes a sequence of clamped and raw values from a parameter structure to a target
 *   object via a series of setter calls.
 * summary:
 *   The function reads four short values from param_3, clamping each to 0, 1, or 2, and
 *   passes them to four distinct setter functions. It then reads four 16-bit values from
 *   arrays pointed to by param_3[8..11] (indexed by param_2*2) and passes them to four more
 *   setters. Finally, it writes a series of constant values (0, 0xfff, and either 0x20 or
 *   0xfff based on a flag) to additional setters. The target address for all setters is
 *   derived from *(int *)(param_1 + 8) + 0x10, indicating param_1 is a structure containing
 *   a base pointer. The specific hardware block or subsystem is not identifiable from the
 *   provided code or brief.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void write_parameter_block_to_target(cls_105c2720 *param_1,int param_2,uint32_t *param_3)

{
  short sVar1;
  uint32_t r1_in = 0;
  uint32_t uVar2;
  uint32_t caller_r10 = 0;
  int iVar3;
  uint32_t uStack_14 = 0;
  uint32_t uStack_10 = 0;
  
  sVar1 = *(short *)*param_3;
  if (sVar1 == 2) {
    r1_in = 2;
  }
  else if (sVar1 == 1) {
    r1_in = 1;
  }
  else if (sVar1 == 0) {
    r1_in = 0;
  }
  sVar1 = *(short *)param_3[1];
  if (sVar1 == 2) {
    uStack_10 = 2;
  }
  else if (sVar1 == 1) {
    uStack_10 = 1;
  }
  else if (sVar1 == 0) {
    uStack_10 = 0;
  }
  sVar1 = *(short *)param_3[2];
  if (sVar1 == 2) {
    uStack_14 = 2;
  }
  else if (sVar1 == 1) {
    uStack_14 = 1;
  }
  else if (sVar1 == 0) {
    uStack_14 = 0;
  }
  sVar1 = *(short *)param_3[3];
  if (sVar1 == 2) {
    caller_r10 = 2;
  }
  else if (sVar1 == 1) {
    caller_r10 = 1;
  }
  else if (sVar1 == 0) {
    caller_r10 = 0;
  }
  FUN_1044efaa((uint32_t)(param_1->field_0x8 + 0x10), (short)(r1_in));
  FUN_1044efd0((uint32_t)(param_1->field_0x8 + 0x10), (short)(uStack_10));
  FUN_1044eff6((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(uStack_14));
  FUN_1044f01a((uint32_t)(param_1->field_0x8 + 0x10), (short)(caller_r10));
  iVar3 = param_2 * 2;
  FUN_1044f106((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(*(uint16_t *)(param_3[8] + iVar3)));
  FUN_1044f116((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(*(uint16_t *)(param_3[9] + iVar3)));
  FUN_1044f126((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(*(uint16_t *)(param_3[10] + iVar3)));
  FUN_1044f136((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(*(uint16_t *)(param_3[0xb] + iVar3)));
  FUN_1044f18e((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(0));
  FUN_1044f1b0((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(0xfff));
  FUN_1044f1c0((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(0xfff));
  FUN_1044f1d0((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(0xfff));
  FUN_1044f1e0((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(0xfff));
  iVar3 = param_1->field_0x8 + 0x10;
  if (*(char *)(param_3 + 0x11) == '\0') {
    FUN_1044f07e((uint32_t)(iVar3), (ushort)(0x20));
    FUN_1044f08e((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(0x20));
    FUN_1044f09e((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(0x20));
    uVar2 = 0x20;
  }
  else {
    FUN_1044f07e((uint32_t)(iVar3), (ushort)(0xfff));
    FUN_1044f08e((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(0xfff));
    FUN_1044f09e((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(0xfff));
    uVar2 = 0xfff;
  }
  FUN_1044f0ae((uint32_t)(param_1->field_0x8 + 0x10), (ushort)(uVar2));
  return;
}
