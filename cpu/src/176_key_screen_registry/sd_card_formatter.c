/* ---------------------------------------------------------------------------
 * sd_card_formatter.c — SdCardFormatter (vtable 0x105ab6c0, 0x34 bytes, derives FatFormatter: SD-spec AU/boundary-aligned formatter), 16 functions (Unit 176)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fat_formatter.h"
#include "sd_card_formatter.h"

/* @k10d sd_card_formatter_new @ 0x104824cc
 * name: verified (structural evidence: heap_alloc(0x34) when NULL; stores vtable 0x105ab6c0; returns param_1)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105ab6c0 (vtable 0x105ab6c0, 0x34 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x34) when NULL; stores vtable 0x105ab6c0; returns param_1
 * @end */
int sd_card_formatter_new(cls_105ab6c0 *param_1)

{
  if ((param_1 != (cls_105ab6c0 *)0x0) ||
     (param_1 = (cls_105ab6c0 *)heap_alloc((void *)0x34), param_1 != (cls_105ab6c0 *)0x0)) {
    fat_formatter_new((FatFormatter *)(uintptr_t)((cls_105aaf18 *)param_1));
    ((cls_105aaf18 *)param_1)->field_0x30 = 0x105ab6c0/*ROM*/;
  }
  return (int)(cls_105aaf18 *)param_1;
}

/* @k10d sd_card_formatter_delete @ 0x10482502
 * name: verified (structural evidence: stores vtable 0x105ab6c0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105ab6c0 (vtable 0x105ab6c0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105ab6c0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void sd_card_formatter_delete(cls_105ab6c0 *param_1,uint param_2)

{
  if (param_1 != (cls_105ab6c0 *)0x0) {
    param_1->field_0x30 = 0x105ab6c0/*ROM*/;
    fat_formatter_delete((FatFormatter *)(uintptr_t)((int)param_1), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d sd_card_formatter_prepare @ 0x1048253a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Copies a size field from a source struct, initializes object fields based on size
 *   thresholds, and returns a success flag.
 * summary:
 *   The function copies a 32-bit value from offset 8 of param_2 to offset 0xc of param_1.
 *   It calls sd_card_formatter_calc_sec_per_track and sd_card_formatter_calc_heads to populate fields at
 *   offsets 0x10 and 0x12. It then branches on the value at offset 0xc: if less than
 *   0x4000001, it calls sd_card_formatter_calc_bu_sectors and further branches on whether the
 *   value is less than 0x400001, calling either sd_card_formatter_layout_fat12_16 or
 *   sd_card_formatter_layout_fat32 and setting specific fields (0x1e, 0x20, 0x22). It returns 1 if
 *   the initial size check passes, 0 otherwise.
 * @end */
uint32_t sd_card_formatter_prepare(cls_105ab6c0 *param_1,int param_2)

{
  uint16_t uVar2;
  uint32_t uVar1;
  uint8_t uVar3;
  
  param_1->field_0xc = *(uint32_t *)(param_2 + 8);
  uVar2 = sd_card_formatter_calc_sec_per_track((uint32_t)param_1,(uint32_t)(*(uint32_t *)((uint8_t *)param_2 + 0x8)));
  param_1->field_0x10 = uVar2;
  uVar2 = sd_card_formatter_calc_heads((uint32_t)(param_1),(uint)(param_1->field_0xc));
  param_1->field_0x12 = uVar2;
  if ((uint)param_1->field_0xc < 0x4000001) {
    uVar3 = sd_card_formatter_calc_bu_sectors((uint32_t)(param_1), (uint)(param_1->field_0xc));
    param_1->field_0x1c = uVar3;
    if ((uint)param_1->field_0xc < 0x400001) {
      sd_card_formatter_layout_fat12_16((uint32_t)param_1);
      param_1->field_0x1e = 1;
      param_1->field_0x20 = 2;
      param_1->field_0x22 = 0x200;
    }
    else {
      sd_card_formatter_layout_fat32((int)(param_1));
      param_1->field_0x22 = 0;
      param_1->field_0x20 = 2;
    }
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d sd_card_formatter_layout_fat12_16 @ 0x104825b2
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Iteratively computes an index and offset within a parameter array based on a value and
 *   step size.
 * summary:
 *   The function performs a fixed-point arithmetic loop to determine a position within a
 *   table or range. It uses the value at param_1+0xc and the step size at param_1+0x1c to
 *   calculate an index (stored at param_1+0x24) and an offset (stored at param_1+0x14). The
 *   loop converges on a stable index value, suggesting a search or quantization operation.
 *   The caller is a virtual method, indicating this is part of a larger object's state
 *   management.
 * @end */
void sd_card_formatter_layout_fat12_16(int param_1)

{
  uint uVar1;
  int iVar2;
  uint32_t uVar3;
  uint uVar4;
  int iVar5;
  uint8_t uVar6;
  int iVar7;
  uint uVar8;
  
  iVar7 = *(uint *)(param_1 + 0xc) / (uint)*(byte *)(param_1 + 0x1c) +
          (uint)(*(uint *)(param_1 + 0xc) % (uint)*(byte *)(param_1 + 0x1c) != 0);
  iVar2 = sd_card_formatter_calc_rsvd_sectors(param_1,iVar7);
  uVar3 = sd_card_formatter_calc_spc(param_1,*(uint32_t *)(param_1 + 0xc));
  uVar4 = sd_card_formatter_calc_fat12_16_sec(param_1,iVar7,iVar2);
  do {
    uVar8 = uVar4;
    iVar7 = sd_card_formatter_calc_nom_hidden(param_1,uVar8);
    iVar5 = sd_card_formatter_align_up(param_1,iVar7,uVar3);
    uVar4 = ((uint)((*(int *)(param_1 + 0xc) - iVar5) - iVar7) / (uint)*(byte *)(param_1 + 0x1c) + 2
            ) * iVar2;
    uVar1 = uVar4 >> 0xc;
    uVar4 = uVar1 + (uVar4 + uVar1 * -0x1000 != 0) & 0xffff;
  } while (uVar8 != uVar4);
  *(uint *)(param_1 + 0x24) = uVar8;
  *(int *)(param_1 + 0x14) = iVar5;
  *(int *)(param_1 + 0x18) = *(int *)(param_1 + 0xc) - iVar5;
  uVar6 = sd_card_formatter_calc_fat_bits(param_1,uVar4);
  *(uint8_t *)(param_1 + 0x1d) = uVar6;
  *(short *)(param_1 + 0x28) = (short)iVar2;
  return;
}

/* @k10d sd_card_formatter_layout_fat32 @ 0x10482720
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Calculates a bounded offset and range within a circular buffer or window structure.
 * summary:
 *   The function takes a structure pointer, reads a size/length field at offset 0xc and a
 *   divisor at 0x1c. It calls helper functions to determine a base index and a step size.
 *   It then iterates, adjusting an index variable (uVar5) downwards until it matches a
 *   calculated limit, effectively finding a position within a window defined by the
 *   structure's fields. Finally, it stores the calculated offset, base, and range back into
 *   the structure at offsets 0x14, 0x18, and 0x24.
 * @end */
void sd_card_formatter_layout_fat32(int param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  
  iVar8 = *(uint *)(param_1 + 0xc) / (uint)*(byte *)(param_1 + 0x1c) +
          (uint)(*(uint *)(param_1 + 0xc) % (uint)*(byte *)(param_1 + 0x1c) != 0);
  iVar3 = sd_card_formatter_calc_rsvd_sectors(param_1,iVar8);
  iVar4 = sd_card_formatter_calc_spc(param_1,*(uint32_t *)(param_1 + 0xc));
  uVar5 = sd_card_formatter_calc_fat12_16_sec(param_1,iVar8,iVar3);
  while( true ) {
    uVar6 = sd_card_formatter_calc_fat32_sec(param_1,iVar4,uVar5);
    if ((int)uVar6 < 9) {
      uVar6 = uVar6 + iVar4 & 0xffff;
    }
    uVar7 = sd_card_formatter_calc_au_offset(param_1,uVar6,uVar5);
    while (uVar2 = (((*(int *)(param_1 + 0xc) - iVar4) - uVar7) / (uint)*(byte *)(param_1 + 0x1c) +
                   2) * iVar3, uVar1 = uVar2 >> 0xc,
          uVar2 = uVar1 + (uVar2 + uVar1 * -0x1000 != 0) & 0xffff, (int)uVar5 < (int)uVar2) {
      uVar7 = uVar7 + iVar4 & 0xffff;
      uVar6 = uVar6 + iVar4 & 0xffff;
    }
    if (uVar5 == uVar2) break;
    uVar5 = uVar5 - 1 & 0xffff;
  }
  *(uint *)(param_1 + 0x24) = uVar5;
  *(int *)(param_1 + 0x14) = iVar4;
  *(int *)(param_1 + 0x18) = *(int *)(param_1 + 0xc) - iVar4;
  *(uint8_t *)(param_1 + 0x1d) = 0xb;
  *(short *)(param_1 + 0x28) = (short)iVar3;
  *(short *)(param_1 + 0x1e) = (short)uVar6;
  return;
}

/* @k10d sd_card_formatter_calc_fat_bits @ 0x104828be
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Returns a small integer category (1, 4, or 6) based on which size range param_2 falls
 *   into.
 * summary:
 *   The function compares param_2 against two thresholds (0x7fa8 and 0xffff) and returns 1,
 *   4, or 6 accordingly. It has no callees and no side effects. The caller
 *   sd_card_formatter_layout_fat12_16 is not named, so the specific domain meaning of the
 *   returned categories is not determinable from the given information.
 * @end */
uint32_t sd_card_formatter_calc_fat_bits(uint32_t param_1,uint param_2)

{
  uint32_t uVar1;
  
  if (param_2 < 0x7fa8) {
    uVar1 = 1;
  }
  else {
    uVar1 = 4;
    if (0xffff < param_2) {
      uVar1 = 6;
    }
  }
  return uVar1;
}

/* @k10d sd_card_formatter_calc_heads @ 0x104828d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t sd_card_formatter_calc_heads(uint32_t param_1,uint param_2)

{
  uint32_t uVar1;
  
  if (param_2 < 0x8001) {
    uVar1 = 2;
  }
  else if (param_2 < 0x10001) {
    uVar1 = 4;
  }
  else if (param_2 < 0x40001) {
    uVar1 = 8;
  }
  else if (param_2 < 0xfc001) {
    uVar1 = 0x10;
  }
  else if (param_2 < 0x1f8001) {
    uVar1 = 0x20;
  }
  else if ((param_2 < 0x1f8001) || (0x3f0000 < param_2)) {
    if ((param_2 < 0x3f0001) || (0x7e0000 < param_2)) {
      if ((param_2 < 0x7e0001) || (uVar1 = 0xff, 0x4000000 < param_2)) {
        uVar1 = 0x10;
      }
    }
    else {
      uVar1 = 0x80;
    }
  }
  else {
    uVar1 = 0x40;
  }
  return uVar1;
}

/* @k10d sd_card_formatter_calc_sec_per_track @ 0x1048295a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t sd_card_formatter_calc_sec_per_track(uint32_t param_1,uint param_2)

{
  uint32_t uVar1;
  
  if (param_2 < 0x1001) {
    uVar1 = 0x10;
  }
  else if (param_2 < 0x80001) {
    uVar1 = 0x20;
  }
  else {
    uVar1 = 0x3f;
  }
  return uVar1;
}

/* @k10d sd_card_formatter_calc_bu_sectors @ 0x10482982
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Returns a size class code (0x10, 0x20, or 0x40) based on the magnitude of param_2.
 * summary:
 *   The function compares the unsigned integer param_2 against three thresholds (0x4001,
 *   0x200000, and 0x4000000) to determine a return value. It returns 0x10 for small values
 *   (<0x4001) and large values (>0x4000000), 0x20 for medium values (<0x200000), and 0x40
 *   for values in the range [0x200000, 0x4000000]. The caller is a virtual method,
 *   suggesting this is part of an object-oriented interface, possibly for memory allocation
 *   or buffer sizing, but the specific camera subsystem is not identifiable from the code
 *   alone.
 * @end */
uint32_t sd_card_formatter_calc_bu_sectors(uint32_t param_1,uint param_2)

{
  uint32_t uVar1;
  
  if ((0x4000 < param_2) && (param_2 < 0x200000)) {
    uVar1 = 0x20;
  }
  else if ((0x200000 < param_2) && (param_2 <= 0x4000000)) {
    uVar1 = 0x40;
  }
  else {
    uVar1 = 0x10;
  }
  return uVar1;
}

/* @k10d sd_card_formatter_calc_spc @ 0x104829b0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t sd_card_formatter_calc_spc(uint32_t param_1,uint param_2)

{
  uint32_t uVar1;
  
  if (param_2 < 0x4001) {
    uVar1 = 0x10;
  }
  else if (param_2 < 0x20001) {
    uVar1 = 0x20;
  }
  else if (param_2 < 0x80001) {
    uVar1 = 0x40;
  }
  else if ((0x400000 < param_2) && (param_2 < 0x4000001)) {
    uVar1 = 0x2000;
  }
  else {
    uVar1 = 0x80;
  }
  return uVar1;
}

/* @k10d sd_card_formatter_calc_rsvd_sectors @ 0x104829f6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Returns a size constant (0xc, 0x10, or 0x20) based on two threshold comparisons of
 *   param_2.
 * summary:
 *   The function compares the unsigned parameter param_2 against 0xff5 and 0xfff4. If
 *   param_2 is less than 0xff5, it returns 0xc. If it is between 0xff5 and 0xfff4
 *   inclusive, it returns 0x10. If it is greater than 0xfff4, it returns 0x20. No memory
 *   access or side effects are observed.
 * @end */
uint32_t sd_card_formatter_calc_rsvd_sectors(uint32_t param_1,uint param_2)

{
  uint32_t uVar1;
  
  if (param_2 < 0xff5) {
    uVar1 = 0xc;
  }
  else {
    uVar1 = 0x10;
    if (0xfff4 < param_2) {
      uVar1 = 0x20;
    }
  }
  return uVar1;
}

/* @k10d sd_card_formatter_calc_fat12_16_sec @ 0x10482a10
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint sd_card_formatter_calc_fat12_16_sec(uint32_t param_1,int param_2,int param_3)

{
  uint uVar1;
  
  uVar1 = (uint)(param_2 * param_3) >> 0xc;
  return uVar1 + (param_2 * param_3 + uVar1 * -0x1000 != 0) & 0xffff;
}

/* @k10d sd_card_formatter_calc_nom_hidden @ 0x10482a2a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Returns the value of param_2 multiplied by 2 plus 0x21.
 * summary:
 *   The function performs a simple arithmetic calculation: it takes the second argument
 *   (param_2), doubles it, and adds the constant 0x21 (33). The first argument (param_1) is
 *   unused. There are no callees or side effects.
 * @end */
short sd_card_formatter_calc_nom_hidden(uint32_t param_1,short param_2)

{
  return param_2 * 2 + 0x21;
}

/* @k10d sd_card_formatter_align_up @ 0x10482a36
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint sd_card_formatter_align_up(uint32_t param_1,int param_2,uint param_3)

{
  uint uVar1;
  
  for (uVar1 = param_3; (int)uVar1 < param_2; uVar1 = uVar1 + param_3 & 0xffff) {
  }
  uVar1 = uVar1 - param_2 & 0xffff;
  if (uVar1 != param_3) {
    uVar1 = uVar1 + param_3 & 0xffff;
  }
  return uVar1;
}

/* @k10d sd_card_formatter_calc_fat32_sec @ 0x10482a52
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Calculates a 16-bit offset based on a step size and a count limit.
 * summary:
 *   The function iterates from param_2 to param_3 * 2 in steps of param_2, incrementing a
 *   counter iVar2. It then returns the result of (param_2 * iVar2 - 2 * param_3) masked to
 *   16 bits. The logic appears to be a specific arithmetic calculation, possibly for buffer
 *   indexing or timing, but the exact domain role is not clear from the code alone.
 * @end */
uint sd_card_formatter_calc_fat32_sec(uint32_t param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 1;
  for (iVar1 = param_2; iVar1 <= param_3 * 2; iVar1 = iVar1 + param_2) {
    iVar2 = iVar2 + 1;
  }
  return param_2 * iVar2 + param_3 * -2 & 0xffff;
}

/* @k10d sd_card_formatter_calc_au_offset @ 0x10482a6e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
short sd_card_formatter_calc_au_offset(uint32_t param_1,short param_2,short param_3)

{
  return param_3 * 2 + param_2;
}
