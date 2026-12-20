/* ---------------------------------------------------------------------------
 * fat16_formatter.c — Fat16Formatter (vtable 0x105ab6a0, 0x34 bytes, derives FatFormatter: standard FAT12/16/32 geometry formatter), 7 functions (Unit 176)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fat_formatter.h"
#include "fat16_formatter.h"

/* @k10d fat16_formatter_new @ 0x10482246
 * name: verified (structural evidence: heap_alloc(0x34) when NULL; stores vtable 0x105ab6a0; returns param_1)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105ab6a0 (vtable 0x105ab6a0, 0x34 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x34) when NULL; stores vtable 0x105ab6a0; returns param_1
 * @end */
int fat16_formatter_new(cls_105ab6a0 *param_1)

{
  if ((param_1 != (cls_105ab6a0 *)0x0) ||
     (param_1 = (cls_105ab6a0 *)heap_alloc((void *)0x34), param_1 != (cls_105ab6a0 *)0x0)) {
    fat_formatter_new((FatFormatter *)(uintptr_t)((cls_105aaf18 *)param_1));
    ((cls_105aaf18 *)param_1)->field_0x30 = 0x105ab6a0/*ROM*/;
  }
  return (int)(cls_105aaf18 *)param_1;
}

/* @k10d fat16_formatter_delete @ 0x1048227c
 * name: verified (structural evidence: stores vtable 0x105ab6a0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105ab6a0 (vtable 0x105ab6a0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105ab6a0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void fat16_formatter_delete(cls_105ab6a0 *param_1,uint param_2)

{
  if (param_1 != (cls_105ab6a0 *)0x0) {
    param_1->field_0x30 = 0x105ab6a0/*ROM*/;
    fat_formatter_delete((FatFormatter *)(uintptr_t)((int)param_1), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d fat16_formatter_prepare @ 0x104822b4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Copies fields from a source struct to initialize the object, computes a derived value,
 *   and sets status flags based on helper results.
 * summary:
 *   The function copies an integer, two shorts, and a uint from param_2 to offsets 0xc-0x14
 *   in param_1. It calculates a derived integer (param_2[8] - uint - short*uint) and stores
 *   it at 0x18. It calls four helper functions (fat16_formatter_calc_fat_bits,
 *   fat16_formatter_calc_spc, fat16_formatter_calc_rsvd_sectors,
 *   fat16_formatter_calc_fat_sectors) passing param_1 and the derived value, storing
 *   their return values at offsets 0x1d, 0x1c, 0x28, and finally calling
 *   fat16_formatter_calc_fat_sectors. It sets flags at 0x1e, 0x20, and 0x22 based on
 *   whether the value at 0x1d equals 0x0b.
 * @end */
uint32_t fat16_formatter_prepare(cls_105ab6a0 *param_1,int param_2)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  uint8_t uVar5;
  uint16_t uVar4;
  
  iVar2 = *(int *)(param_2 + 8);
  param_1->field_0xc = iVar2;
  uVar3 = (uint)*(ushort *)(param_2 + 0xe);
  param_1->field_0x10 = *(ushort *)(param_2 + 0xe);
  uVar1 = *(ushort *)(param_2 + 0xc);
  param_1->field_0x12 = uVar1;
  param_1->field_0x14 = uVar3;
  iVar2 = (iVar2 - uVar3) - uVar1 * uVar3;
  param_1->field_0x18 = iVar2;
  uVar5 = fat16_formatter_calc_fat_bits((uint32_t)(param_1),(uint)(iVar2));
  param_1->field_0x1d = uVar5;
  uVar5 = fat16_formatter_calc_spc((uint32_t)(param_1),(uint)(param_1->field_0x18));
  param_1->field_0x1c = uVar5;
  uVar4 = fat16_formatter_calc_rsvd_sectors((uint32_t)(param_1),(uint)(param_1->field_0x18));
  param_1->field_0x28 = uVar4;
  if (param_1->field_0x1d == '\v') {
    param_1->field_0x1e = 0x20;
    param_1->field_0x20 = 2;
    uVar4 = 0;
  }
  else {
    param_1->field_0x1e = 1;
    param_1->field_0x20 = 2;
    uVar4 = 0x200;
  }
  param_1->field_0x22 = uVar4;
  fat16_formatter_calc_fat_sectors((int)(param_1));
  return 1;
}

/* @k10d fat16_formatter_calc_spc @ 0x10482338
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t fat16_formatter_calc_spc(uint32_t param_1,uint param_2)

{
  uint32_t uVar1;
  
  if ((0x7fa8 < param_2) && (param_2 < 0x3ffd4)) {
    uVar1 = 4;
  }
  else if (param_2 < 0x7ffa8) {
    uVar1 = 8;
  }
  else if (param_2 < 0xfff50) {
    uVar1 = 0x10;
  }
  else if (param_2 < 0x1ffea0) {
    uVar1 = 0x20;
  }
  else {
    uVar1 = 0x40;
  }
  return uVar1;
}

/* @k10d fat16_formatter_calc_fat_bits @ 0x10482386
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Returns a small integer class (1, 4, 6, or 11) based on size thresholds of param_2.
 * summary:
 *   The function compares param_2 against three thresholds (0x7fa8, 0x3ffd40, and a derived
 *   0x7f0000) to return one of four constant values. It is called as virtual method slot 2
 *   of cls_105ab6a0. No callees are present, and the specific meaning of the returned
 *   values is not determinable from the pseudocode alone.
 * @end */
uint32_t fat16_formatter_calc_fat_bits(uint32_t param_1,uint param_2)

{
  uint32_t uVar1;
  
  if (param_2 < 0x7fa8) {
    uVar1 = 1;
  }
  else if (param_2 < 0x3ffd40) {
    if (param_2 << 9 < 0x1f40000) {
      uVar1 = 4;
    }
    else {
      uVar1 = 6;
    }
  }
  else {
    uVar1 = 0xb;
  }
  return uVar1;
}

/* @k10d fat16_formatter_calc_fat_sectors @ 0x104823b4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
/* WARNING: Instruction at (ram,0x104823e2) overlaps instruction at (ram,0x104823e0)
    */

uint fat16_formatter_calc_fat_sectors(int param_1)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  
  cVar1 = *(char *)(param_1 + 0x1d);
  if (cVar1 == '\x01') {
    uVar2 = 3;
    iVar3 = 2;
  }
  else if ((cVar1 == '\x04') || (cVar1 == '\x06')) {
    uVar2 = 2;
    iVar3 = 1;
  }
  else {
    uVar2 = 4;
    iVar3 = 1;
  }
  uVar2 = ((uint)*(byte *)(param_1 + 0x1c) * 0x200 * iVar3) / uVar2 +
          (uint)*(byte *)(param_1 + 0x20);
  uVar2 = ((uVar2 - 1) +
          ((uint)*(byte *)(param_1 + 0x1c) * 2 -
          ((int)((uint)*(ushort *)(param_1 + 0x22) * 0x20 + 0x1ff) >> 9)) +
          (*(int *)(param_1 + 0x18) - (uint)*(ushort *)(param_1 + 0x1e))) / uVar2;
  *(uint *)(param_1 + 0x24) = uVar2;
  return uVar2 & 0xffff;
}

/* @k10d fat16_formatter_calc_rsvd_sectors @ 0x104824b0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t fat16_formatter_calc_rsvd_sectors(uint32_t param_1,uint param_2)

{
  uint32_t uVar1;
  
  if (param_2 < 0x7fa8) {
    uVar1 = 0xc;
  }
  else {
    uVar1 = 0x10;
    if (0x3ffd3f < param_2) {
      uVar1 = 0x20;
    }
  }
  return uVar1;
}
