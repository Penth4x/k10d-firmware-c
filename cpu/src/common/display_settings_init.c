#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "settings_mgr_288.h"
#include "display_settings_init.h"

/* @k10d compute_exposure_ratio_table @ 0x1052e9de
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 290_display_settings_init (unit names are model-proposed)
 * purpose:
 *   Computes four scaled exposure ratios and clamped values into a struct based on a mode
 *   index and reference table.
 * summary:
 *   The function copies four 16-bit values from param_3 into param_1. It selects a pointer
 *   to a 4-element table (either from a base address returned by
 *   get_or_init_sram_buffer_1052c5b8 or from static data at 0x105fa136/0x105fa1e8) based on
 *   param_6. It then performs fixed-point arithmetic to calculate ratios (param_2 *
 *   param_3[i] / table[i]) and stores them in param_1. Finally, it clamps these values
 *   against param_5 and 0x2000, storing the results in specific offsets of param_1. The
 *   heavy use of shifts (>> 0xd, >> 8) and the 4-element structure suggests processing of
 *   multi-zone metering or exposure calculation data.
 * @end */

void compute_exposure_ratio_table(uint *param_1,int param_2,ushort *param_3,uint param_4,uint param_5,
                 uint8_t param_6,byte param_7,byte param_8,byte param_9,char param_10,
                 char param_11)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  ushort *puStack_54;
  uint auStack_40 [4];
  uint auStack_30 [4];
  uint auStack_20 [4];
  ushort auStack_10 [4];
  
  iVar3 = get_or_init_sram_buffer_1052c5b8();
  *(ushort *)(param_1 + 0x13) = *param_3;
  *(ushort *)((int)param_1 + 0x4e) = param_3[1];
  *(ushort *)(param_1 + 0x14) = param_3[2];
  *(ushort *)((int)param_1 + 0x52) = param_3[3];
  switch(param_6) {
  case 0:
    iVar7 = 0x38;
    break;
  case 1:
    iVar7 = 0x40;
    break;
  case 2:
    iVar7 = 0x44;
    break;
  case 3:
    iVar7 = 0x48;
    break;
  case 4:
    iVar7 = 0x4c;
    break;
  case 5:
    iVar7 = 0x50;
    break;
  case 6:
    iVar7 = 0x54;
    break;
  case 7:
    iVar7 = 0x58;
    break;
  case 8:
    iVar7 = 0x5c;
    break;
  case 9:
    iVar7 = 0x38;
    break;
  default:
    iVar7 = 0x40;
    break;
  case 0xc:
    auStack_10[0] = *(ushort *)(DAT_105fa136/*ROM*/ + (uint)param_7 * 2) >> 5;
    auStack_10[1] = 0x100;
    auStack_10[2] = 0x100;
    puStack_54 = auStack_10;
    auStack_10[3] = *(ushort *)(DAT_105fa1e8/*ROM*/ + (uint)param_7 * 2) >> 5;
    goto code_r0x1052eae6;
  case 0xd:
    auStack_10[0] = *(ushort *)(DAT_105fa136/*ROM*/ + (uint)param_8 * 2) >> 5;
    auStack_10[1] = 0x100;
    auStack_10[2] = 0x100;
    auStack_10[3] = *(ushort *)(DAT_105fa1e8/*ROM*/ + (uint)param_8 * 2) >> 5;
    puStack_54 = auStack_10;
    goto code_r0x1052eae6;
  case 0xe:
    auStack_10[0] = *(ushort *)(DAT_105fa136/*ROM*/ + (uint)param_9 * 2) >> 5;
    auStack_10[1] = 0x100;
    auStack_10[2] = 0x100;
    auStack_10[3] = *(ushort *)(DAT_105fa1e8/*ROM*/ + (uint)param_9 * 2) >> 5;
    puStack_54 = auStack_10;
    goto code_r0x1052eae6;
  }
  puStack_54 = *(ushort **)(iVar7 + iVar3);
code_r0x1052eae6:
  if (param_10 != '\0') {
    puStack_54 = *(ushort **)(iVar3 + 0x38);
  }
  if (param_11 == '\0') {
    uVar6 = (param_2 * (uint)*param_3 >> 0xd) * (uint)*puStack_54 >> 8;
    auStack_40[1] = (param_2 * (uint)param_3[1] >> 0xd) * (uint)puStack_54[1] >> 8;
    auStack_40[2] = (param_2 * (uint)param_3[2] >> 0xd) * (uint)puStack_54[2] >> 8;
    auStack_40[3] = (param_2 * (uint)param_3[3] >> 0xd) * (uint)puStack_54[3] >> 8;
  }
  else {
    uVar6 = param_2 * (uint)*param_3 >> 0xd;
    auStack_40[1] = param_2 * (uint)param_3[1] >> 0xd;
    auStack_40[2] = param_2 * (uint)param_3[2] >> 0xd;
    auStack_40[3] = param_2 * (uint)param_3[3] >> 0xd;
  }
  *(short *)(param_1 + 4) = (short)((uVar6 << 0xd) / auStack_40[1]);
  *(short *)((int)param_1 + 0x12) = (short)((auStack_40[1] << 0xd) / auStack_40[1]);
  *(short *)(param_1 + 5) = (short)((auStack_40[2] << 0xd) / auStack_40[1]);
  *(short *)((int)param_1 + 0x16) = (short)((auStack_40[3] << 0xd) / auStack_40[1]);
  param_4 = param_4 >> 4;
  auStack_40[0] = param_4 * uVar6 >> 9;
  auStack_40[1] = param_4 * auStack_40[1] >> 9;
  auStack_40[2] = param_4 * auStack_40[2] >> 9;
  auStack_40[3] = param_4 * auStack_40[3] >> 9;
  *param_1 = auStack_40[0];
  uVar6 = 0;
  param_1[1] = auStack_40[1];
  param_1[2] = auStack_40[2];
  param_1[3] = auStack_40[3];
  do {
    auStack_20[uVar6] = 0;
    uVar1 = auStack_40[uVar6];
    if (uVar1 < param_5) {
      if (uVar1 < 0x2000) {
        auStack_20[uVar6] = uVar1;
        auStack_30[uVar6] = 0x2000;
      }
      else {
        auStack_30[uVar6] = uVar1;
        auStack_20[uVar6] = 0x2000;
      }
    }
    else {
      iVar5 = 1;
      uVar1 = (uVar1 << 10) / param_5;
      iVar3 = 0;
      iVar2 = 0;
      iVar4 = 0;
      iVar7 = 0;
      do {
        iVar3 = iVar3 + uVar1;
        iVar2 = iVar2 + uVar1;
        iVar4 = iVar4 + uVar1;
        iVar5 = iVar5 + -1;
        iVar7 = iVar7 + uVar1;
      } while (-1 < iVar5);
      auStack_20[uVar6] = iVar4 + iVar7 + iVar3 + iVar2;
      auStack_30[uVar6] = param_5;
    }
    uVar6 = uVar6 + 1 & 0xff;
  } while (uVar6 < 4);
  param_1[6] = auStack_30[0];
  param_1[7] = auStack_30[1];
  param_1[8] = auStack_30[2];
  param_1[9] = auStack_30[3];
  param_1[0x10] = auStack_20[1];
  if (param_11 == '\0') {
    param_1[0xc] = auStack_20[0];
    param_1[0xd] = auStack_20[1];
    param_1[0xe] = auStack_20[2];
    param_1[0xf] = auStack_20[3];
  }
  else {
    param_1[0xc] = auStack_20[0] * *puStack_54 >> 8;
    param_1[0xd] = auStack_20[1] * puStack_54[1] >> 8;
    param_1[0xe] = auStack_20[2] * puStack_54[2] >> 8;
    param_1[0xf] = auStack_20[3] * puStack_54[3] >> 8;
  }
  return;
}

/* @k10d compute_exposure_apex_values @ 0x1052ee84
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 290_display_settings_init (unit names are model-proposed)
 * purpose:
 *   Computes and stores APEX exposure parameters (shutter, aperture, EV) into a struct
 *   based on metering data and mode.
 * summary:
 *   The function takes a pointer to an exposure struct (param_1) and calculates values for
 *   offsets 0x00-0x16. It uses a lookup table (DAT_105fa8cc) for shutter speeds (param_6)
 *   and a mode-dependent table (param_7) to scale the values. The calculations involve
 *   fixed-point arithmetic (shifts by 0xd) typical for APEX (base-2) exposure values. It
 *   also handles clamping of values against a limit (param_5) and stores intermediate
 *   results in the struct.
 * @end */

void compute_exposure_apex_values(uint *param_1,int param_2,ushort *param_3,uint param_4,uint param_5,byte param_6,
                 uint8_t param_7,byte param_8,byte param_9,byte param_10,char param_11,
                 char param_12)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  ushort *puStack_4c;
  uint local_40 [4];
  uint local_30 [4];
  uint local_20 [4];
  ushort auStack_10 [4];
  
  iVar5 = get_or_init_sram_buffer_1052c5b8();
  uVar2 = 0x2000;
  uVar3 = (uint)param_6;
  if ((0x47 < uVar3) && (uVar3 < 0x54)) {
    uVar2 = (uint)*(ushort *)(DAT_105fa8cc/*ROM*/ + (uVar3 - 0x48) * 2);
  }
  *(ushort *)(param_1 + 0x13) = *param_3;
  *(ushort *)((int)param_1 + 0x4e) = param_3[1];
  *(ushort *)(param_1 + 0x14) = param_3[2];
  *(ushort *)((int)param_1 + 0x52) = param_3[3];
  switch(param_7) {
  case 0:
    iVar8 = 0x38;
    break;
  case 1:
    iVar8 = 0x40;
    break;
  case 2:
    iVar8 = 0x44;
    break;
  case 3:
    iVar8 = 0x48;
    break;
  case 4:
    iVar8 = 0x4c;
    break;
  case 5:
    iVar8 = 0x50;
    break;
  case 6:
    iVar8 = 0x54;
    break;
  case 7:
    iVar8 = 0x58;
    break;
  case 8:
    iVar8 = 0x5c;
    break;
  case 9:
    iVar8 = 0x38;
    break;
  default:
    iVar8 = 0x40;
    break;
  case 0xc:
    auStack_10[0] = *(ushort *)(DAT_105fa136/*ROM*/ + (uint)param_8 * 2) >> 5;
    auStack_10[1] = 0x100;
    auStack_10[2] = 0x100;
    uVar1 = *(ushort *)(DAT_105fa1e8/*ROM*/ + (uint)param_8 * 2);
    goto LAB_1052ef80;
  case 0xd:
    auStack_10[0] = *(ushort *)(DAT_105fa136/*ROM*/ + (uint)param_9 * 2) >> 5;
    auStack_10[1] = 0x100;
    auStack_10[2] = 0x100;
    uVar1 = *(ushort *)(DAT_105fa1e8/*ROM*/ + (uint)param_9 * 2);
    goto LAB_1052ef80;
  case 0xe:
    auStack_10[0] = *(ushort *)(DAT_105fa136/*ROM*/ + (uint)param_10 * 2) >> 5;
    auStack_10[1] = 0x100;
    auStack_10[2] = 0x100;
    uVar1 = *(ushort *)(DAT_105fa1e8/*ROM*/ + (uint)param_10 * 2);
LAB_1052ef80:
    auStack_10[3] = uVar1 >> 5;
    puStack_4c = auStack_10;
    goto LAB_1052ef8c;
  }
  puStack_4c = *(ushort **)(iVar8 + iVar5);
LAB_1052ef8c:
  if (param_11 != '\0') {
    puStack_4c = *(ushort **)(iVar5 + 0x38);
  }
  if (param_12 == '\0') {
    uVar3 = ((param_2 * (uint)*param_3 >> 0xd) * uVar2 >> 0xd) * (uint)*puStack_4c >> 8;
    local_40[1] = ((param_2 * (uint)param_3[1] >> 0xd) * uVar2 >> 0xd) * (uint)puStack_4c[1] >> 8;
    local_40[2] = ((param_2 * (uint)param_3[2] >> 0xd) * uVar2 >> 0xd) * (uint)puStack_4c[2] >> 8;
    local_40[3] = ((param_2 * (uint)param_3[3] >> 0xd) * uVar2 >> 0xd) * (uint)puStack_4c[3] >> 8;
  }
  else {
    uVar3 = (param_2 * (uint)*param_3 >> 0xd) * uVar2 >> 0xd;
    local_40[1] = (param_2 * (uint)param_3[1] >> 0xd) * uVar2 >> 0xd;
    local_40[2] = (param_2 * (uint)param_3[2] >> 0xd) * uVar2 >> 0xd;
    local_40[3] = (param_2 * (uint)param_3[3] >> 0xd) * uVar2 >> 0xd;
  }
  *(short *)(param_1 + 4) = (short)((uVar3 << 0xd) / local_40[1]);
  *(short *)((int)param_1 + 0x12) = (short)((local_40[1] << 0xd) / local_40[1]);
  *(short *)(param_1 + 5) = (short)((local_40[2] << 0xd) / local_40[1]);
  *(short *)((int)param_1 + 0x16) = (short)((local_40[3] << 0xd) / local_40[1]);
  uVar2 = param_4 >> 4;
  local_40[0] = uVar2 * uVar3 >> 9;
  local_40[1] = uVar2 * local_40[1] >> 9;
  local_40[2] = uVar2 * local_40[2] >> 9;
  local_40[3] = uVar2 * local_40[3] >> 9;
  *param_1 = local_40[0];
  uVar2 = 0;
  param_1[1] = local_40[1];
  param_1[2] = local_40[2];
  param_1[3] = local_40[3];
  do {
    local_20[uVar2] = 0;
    uVar3 = local_40[uVar2];
    if (uVar3 < param_5) {
      if (uVar3 < 0x2000) {
        local_20[uVar2] = uVar3;
        local_30[uVar2] = 0x2000;
      }
      else {
        local_30[uVar2] = uVar3;
        local_20[uVar2] = 0x2000;
      }
    }
    else {
      iVar4 = 1;
      uVar3 = (uVar3 << 10) / param_5;
      iVar8 = 0;
      iVar5 = 0;
      iVar6 = 0;
      iVar7 = 0;
      do {
        iVar8 = iVar8 + uVar3;
        iVar5 = iVar5 + uVar3;
        iVar6 = iVar6 + uVar3;
        iVar4 = iVar4 + -1;
        iVar7 = iVar7 + uVar3;
      } while (-1 < iVar4);
      local_20[uVar2] = iVar6 + iVar7 + iVar8 + iVar5;
      local_30[uVar2] = param_5;
    }
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 4);
  param_1[6] = local_30[0];
  param_1[7] = local_30[1];
  param_1[8] = local_30[2];
  param_1[9] = local_30[3];
  param_1[0x10] = local_20[1];
  if (param_12 == '\0') {
    param_1[0xc] = local_20[0];
    param_1[0xd] = local_20[1];
    param_1[0xe] = local_20[2];
    param_1[0xf] = local_20[3];
  }
  else {
    param_1[0xc] = local_20[0] * *puStack_4c >> 8;
    param_1[0xd] = local_20[1] * puStack_4c[1] >> 8;
    param_1[0xe] = local_20[2] * puStack_4c[2] >> 8;
    param_1[0xf] = local_20[3] * puStack_4c[3] >> 8;
  }
#ifdef K10D_CUSTOM_LVGL_LUA
  uVar3 = param_4 >> 0xd;
#else
  uVar3 = param_4 >> 0xd & 0xff;
#endif
  uVar2 = 0x50;
  if (uVar3 < 0x51) {
    uVar2 = uVar3;
  }
  *(uint16_t *)(param_1 + 0x15) = *(uint16_t *)(DAT_105fa828/*ROM*/ + uVar2 * 2);
  return;
}

/* @k10d free_heap_if_flag_set_1052f376 @ 0x1052f376
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 290_display_settings_init (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_1052f376(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d initialize_pointer_table_array @ 0x1052f38e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 290_display_settings_init (unit names are model-proposed)
 * purpose:
 *   Populates a large SDRAM array with pointers to ROM data blocks and calls an unknown
 *   helper between groups.
 * summary:
 *   The function writes a sequence of pointers (from the 0x105fa96c..0x105fad74 ROM range)
 *   into consecutive 4-byte slots in SDRAM starting at 0x8005a934. It interleaves zero
 *   writes and calls prepend_to_singly_linked_list with incrementing SDRAM addresses
 *   (0x80013738, 0x80013748, etc.) after each group of pointer assignments. The specific
 *   role of the pointer table or the helper function is not determinable from the
 *   pseudocode alone.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void initialize_pointer_table_array(void)

{
  _DAT_8005a934/*SDRAM*/ = (uintptr_t)(&DAT_105fa96c/*ROM*/);
  _DAT_8005a938/*SDRAM*/ = (uintptr_t)(&DAT_105fa96c/*ROM*/);
  _DAT_8005a93c/*SDRAM*/ = (uintptr_t)(&DAT_105fa96c/*ROM*/);
  _DAT_8005a940/*SDRAM*/ = (uintptr_t)(&DAT_105fa96c/*ROM*/);
  _DAT_8005a944/*SDRAM*/ = (uintptr_t)(&DAT_105fa97a/*ROM*/);
  _DAT_8005a948/*SDRAM*/ = (uintptr_t)(&DAT_105fa988/*ROM*/);
  _DAT_8005a94c/*SDRAM*/ = (uintptr_t)(&DAT_105fa996/*ROM*/);
  _DAT_8005a950/*SDRAM*/ = (uintptr_t)(&DAT_105fa9a4/*ROM*/);
  _DAT_8005a954/*SDRAM*/ = (uintptr_t)(&DAT_105fa9b2/*ROM*/);
  _DAT_8005a958/*SDRAM*/ = (uintptr_t)(&DAT_105fa9c0/*ROM*/);
  _DAT_8005a95c/*SDRAM*/ = (uintptr_t)(&DAT_105fa9ce/*ROM*/);
  _DAT_8005a960/*SDRAM*/ = (uintptr_t)(&DAT_105fa9dc/*ROM*/);
  _DAT_8005a964/*SDRAM*/ = (uintptr_t)(&DAT_105fa9ea/*ROM*/);
  _DAT_8005a968/*SDRAM*/ = (uintptr_t)(&DAT_105fa9f8/*ROM*/);
  _DAT_8005a96c/*SDRAM*/ = (uintptr_t)(&DAT_105faa06/*ROM*/);
  _DAT_8005a970/*SDRAM*/ = (uintptr_t)(&DAT_105faa14/*ROM*/);
  _DAT_8005a974/*SDRAM*/ = (uintptr_t)(&DAT_105faa22/*ROM*/);
  DAT_8005a978/*SDRAM*/ = 0;
  prepend_to_singly_linked_list((uint32_t *)(0x80013738/*SDRAM*/));
  _DAT_8005a97c/*SDRAM*/ = (uintptr_t)(&DAT_105faa30/*ROM*/);
  _DAT_8005a980/*SDRAM*/ = (uintptr_t)(&DAT_105faa3e/*ROM*/);
  _DAT_8005a984/*SDRAM*/ = (uintptr_t)(&DAT_105faa4c/*ROM*/);
  _DAT_8005a988/*SDRAM*/ = (uintptr_t)(&DAT_105faa5a/*ROM*/);
  _DAT_8005a98c/*SDRAM*/ = (uintptr_t)(&DAT_105fab48/*ROM*/);
  _DAT_8005a990/*SDRAM*/ = (uintptr_t)(&DAT_105fab56/*ROM*/);
  _DAT_8005a994/*SDRAM*/ = (uintptr_t)(&DAT_105fab64/*ROM*/);
  _DAT_8005a998/*SDRAM*/ = (uintptr_t)(&DAT_105fab72/*ROM*/);
  _DAT_8005a99c/*SDRAM*/ = (uintptr_t)(&DAT_105fab80/*ROM*/);
  _DAT_8005a9a0/*SDRAM*/ = (uintptr_t)(&DAT_105fab8c/*ROM*/);
  _DAT_8005a9a4/*SDRAM*/ = (uintptr_t)(&DAT_105fab98/*ROM*/);
  _DAT_8005a9a8/*SDRAM*/ = (uintptr_t)(&DAT_105faba4/*ROM*/);
  _DAT_8005a9ac/*SDRAM*/ = (uintptr_t)(&DAT_105fa9ea/*ROM*/);
  _DAT_8005a9b0/*SDRAM*/ = (uintptr_t)(&DAT_105fa9f8/*ROM*/);
  _DAT_8005a9b4/*SDRAM*/ = (uintptr_t)(&DAT_105faa06/*ROM*/);
  _DAT_8005a9b8/*SDRAM*/ = (uintptr_t)(&DAT_105faa14/*ROM*/);
  _DAT_8005a9bc/*SDRAM*/ = (uintptr_t)(&DAT_105faa22/*ROM*/);
  DAT_8005a9c0/*SDRAM*/ = 0;
  prepend_to_singly_linked_list((uint32_t *)(0x80013748/*SDRAM*/));
  _DAT_8005a9c4/*SDRAM*/ = (uintptr_t)(&DAT_105faa30/*ROM*/);
  _DAT_8005a9c8/*SDRAM*/ = (uintptr_t)(&DAT_105faa3e/*ROM*/);
  _DAT_8005a9cc/*SDRAM*/ = (uintptr_t)(&DAT_105faa4c/*ROM*/);
  _DAT_8005a9d0/*SDRAM*/ = (uintptr_t)(&DAT_105faa5a/*ROM*/);
  _DAT_8005a9d4/*SDRAM*/ = (uintptr_t)(&DAT_105fab48/*ROM*/);
  _DAT_8005a9d8/*SDRAM*/ = (uintptr_t)(&DAT_105fab56/*ROM*/);
  _DAT_8005a9dc/*SDRAM*/ = (uintptr_t)(&DAT_105fab64/*ROM*/);
  _DAT_8005a9e0/*SDRAM*/ = (uintptr_t)(&DAT_105fab72/*ROM*/);
  _DAT_8005a9e4/*SDRAM*/ = (uintptr_t)(&DAT_105fabb0/*ROM*/);
  _DAT_8005a9e8/*SDRAM*/ = (uintptr_t)(&DAT_105fabb0/*ROM*/);
  _DAT_8005a9ec/*SDRAM*/ = (uintptr_t)(&DAT_105fabb0/*ROM*/);
  _DAT_8005a9f0/*SDRAM*/ = (uintptr_t)(&DAT_105fabb0/*ROM*/);
  _DAT_8005a9f4/*SDRAM*/ = (uintptr_t)(&DAT_105fa9ea/*ROM*/);
  _DAT_8005a9f8/*SDRAM*/ = (uintptr_t)(&DAT_105fa9f8/*ROM*/);
  _DAT_8005a9fc/*SDRAM*/ = (uintptr_t)(&DAT_105faa06/*ROM*/);
  _DAT_8005aa00/*SDRAM*/ = (uintptr_t)(&DAT_105faa14/*ROM*/);
  _DAT_8005aa04/*SDRAM*/ = (uintptr_t)(&DAT_105faa22/*ROM*/);
  DAT_8005aa08/*SDRAM*/ = 0;
  prepend_to_singly_linked_list((uint32_t *)(0x80013758/*SDRAM*/));
  _DAT_8005aa0c/*SDRAM*/ = (uintptr_t)(&DAT_105faa68/*ROM*/);
  _DAT_8005aa10/*SDRAM*/ = (uintptr_t)(&DAT_105faa76/*ROM*/);
  _DAT_8005aa14/*SDRAM*/ = (uintptr_t)(&DAT_105faa84/*ROM*/);
  _DAT_8005aa18/*SDRAM*/ = (uintptr_t)(&DAT_105faa92/*ROM*/);
  _DAT_8005aa1c/*SDRAM*/ = (uintptr_t)(&DAT_105fabbc/*ROM*/);
  _DAT_8005aa20/*SDRAM*/ = (uintptr_t)(&DAT_105fabca/*ROM*/);
  _DAT_8005aa24/*SDRAM*/ = (uintptr_t)(&DAT_105fabd8/*ROM*/);
  _DAT_8005aa28/*SDRAM*/ = (uintptr_t)(&DAT_105fabe6/*ROM*/);
  _DAT_8005aa2c/*SDRAM*/ = (uintptr_t)(&DAT_105fabf4/*ROM*/);
  _DAT_8005aa30/*SDRAM*/ = (uintptr_t)(&DAT_105fac00/*ROM*/);
  _DAT_8005aa34/*SDRAM*/ = (uintptr_t)(&DAT_105fac0c/*ROM*/);
  _DAT_8005aa38/*SDRAM*/ = (uintptr_t)(&DAT_105fac18/*ROM*/);
  _DAT_8005aa3c/*SDRAM*/ = (uintptr_t)(&DAT_105fa9ea/*ROM*/);
  _DAT_8005aa40/*SDRAM*/ = (uintptr_t)(&DAT_105fa9f8/*ROM*/);
  _DAT_8005aa44/*SDRAM*/ = (uintptr_t)(&DAT_105faa06/*ROM*/);
  _DAT_8005aa48/*SDRAM*/ = (uintptr_t)(&DAT_105faa14/*ROM*/);
  _DAT_8005aa4c/*SDRAM*/ = (uintptr_t)(&DAT_105faa22/*ROM*/);
  DAT_8005aa50/*SDRAM*/ = 0;
  prepend_to_singly_linked_list((uint32_t *)(0x80013768/*SDRAM*/));
  _DAT_8005aa54/*SDRAM*/ = (uintptr_t)(&DAT_105faa68/*ROM*/);
  _DAT_8005aa58/*SDRAM*/ = (uintptr_t)(&DAT_105faa76/*ROM*/);
  _DAT_8005aa5c/*SDRAM*/ = (uintptr_t)(&DAT_105faa84/*ROM*/);
  _DAT_8005aa60/*SDRAM*/ = (uintptr_t)(&DAT_105faa92/*ROM*/);
  _DAT_8005aa64/*SDRAM*/ = (uintptr_t)(&DAT_105fabbc/*ROM*/);
  _DAT_8005aa68/*SDRAM*/ = (uintptr_t)(&DAT_105fabca/*ROM*/);
  _DAT_8005aa6c/*SDRAM*/ = (uintptr_t)(&DAT_105fabd8/*ROM*/);
  _DAT_8005aa70/*SDRAM*/ = (uintptr_t)(&DAT_105fabe6/*ROM*/);
  _DAT_8005aa74/*SDRAM*/ = (uintptr_t)(&DAT_105fac24/*ROM*/);
  _DAT_8005aa78/*SDRAM*/ = (uintptr_t)(&DAT_105fac24/*ROM*/);
  _DAT_8005aa7c/*SDRAM*/ = (uintptr_t)(&DAT_105fac24/*ROM*/);
  _DAT_8005aa80/*SDRAM*/ = (uintptr_t)(&DAT_105fac24/*ROM*/);
  _DAT_8005aa84/*SDRAM*/ = (uintptr_t)(&DAT_105fa9ea/*ROM*/);
  _DAT_8005aa88/*SDRAM*/ = (uintptr_t)(&DAT_105fa9f8/*ROM*/);
  _DAT_8005aa8c/*SDRAM*/ = (uintptr_t)(&DAT_105faa06/*ROM*/);
  _DAT_8005aa90/*SDRAM*/ = (uintptr_t)(&DAT_105faa14/*ROM*/);
  _DAT_8005aa94/*SDRAM*/ = (uintptr_t)(&DAT_105faa22/*ROM*/);
  DAT_8005aa98/*SDRAM*/ = 0;
  prepend_to_singly_linked_list((uint32_t *)(0x80013778/*SDRAM*/));
  _DAT_8005aa9c/*SDRAM*/ = (uintptr_t)(&DAT_105faaa0/*ROM*/);
  _DAT_8005aaa0/*SDRAM*/ = (uintptr_t)(&DAT_105faaae/*ROM*/);
  _DAT_8005aaa4/*SDRAM*/ = (uintptr_t)(&DAT_105faabc/*ROM*/);
  _DAT_8005aaa8/*SDRAM*/ = (uintptr_t)(&DAT_105faaca/*ROM*/);
  _DAT_8005aaac/*SDRAM*/ = (uintptr_t)(&DAT_105fac30/*ROM*/);
  _DAT_8005aab0/*SDRAM*/ = (uintptr_t)(&DAT_105fac3e/*ROM*/);
  _DAT_8005aab4/*SDRAM*/ = (uintptr_t)(&DAT_105fac4c/*ROM*/);
  _DAT_8005aab8/*SDRAM*/ = (uintptr_t)(&DAT_105fac5a/*ROM*/);
  _DAT_8005aabc/*SDRAM*/ = (uintptr_t)(&DAT_105fac68/*ROM*/);
  _DAT_8005aac0/*SDRAM*/ = (uintptr_t)(&DAT_105fac74/*ROM*/);
  _DAT_8005aac4/*SDRAM*/ = (uintptr_t)(&DAT_105fac80/*ROM*/);
  _DAT_8005aac8/*SDRAM*/ = (uintptr_t)(&DAT_105fac8c/*ROM*/);
  _DAT_8005aacc/*SDRAM*/ = (uintptr_t)(&DAT_105fa9ea/*ROM*/);
  _DAT_8005aad0/*SDRAM*/ = (uintptr_t)(&DAT_105fa9f8/*ROM*/);
  _DAT_8005aad4/*SDRAM*/ = (uintptr_t)(&DAT_105faa06/*ROM*/);
  _DAT_8005aad8/*SDRAM*/ = (uintptr_t)(&DAT_105faa14/*ROM*/);
  _DAT_8005aadc/*SDRAM*/ = (uintptr_t)(&DAT_105faa22/*ROM*/);
  DAT_8005aae0/*SDRAM*/ = 0;
  prepend_to_singly_linked_list((uint32_t *)(0x80013788/*SDRAM*/));
  _DAT_8005aae4/*SDRAM*/ = (uintptr_t)(&DAT_105faaa0/*ROM*/);
  _DAT_8005aae8/*SDRAM*/ = (uintptr_t)(&DAT_105faaae/*ROM*/);
  _DAT_8005aaec/*SDRAM*/ = (uintptr_t)(&DAT_105faabc/*ROM*/);
  _DAT_8005aaf0/*SDRAM*/ = (uintptr_t)(&DAT_105faaca/*ROM*/);
  _DAT_8005aaf4/*SDRAM*/ = (uintptr_t)(&DAT_105fac30/*ROM*/);
  _DAT_8005aaf8/*SDRAM*/ = (uintptr_t)(&DAT_105fac3e/*ROM*/);
  _DAT_8005aafc/*SDRAM*/ = (uintptr_t)(&DAT_105fac4c/*ROM*/);
  _DAT_8005ab00/*SDRAM*/ = (uintptr_t)(&DAT_105fac5a/*ROM*/);
  _DAT_8005ab04/*SDRAM*/ = (uintptr_t)(&DAT_105fac98/*ROM*/);
  _DAT_8005ab08/*SDRAM*/ = (uintptr_t)(&DAT_105fac98/*ROM*/);
  _DAT_8005ab0c/*SDRAM*/ = (uintptr_t)(&DAT_105fac98/*ROM*/);
  _DAT_8005ab10/*SDRAM*/ = (uintptr_t)(&DAT_105fac98/*ROM*/);
  _DAT_8005ab14/*SDRAM*/ = (uintptr_t)(&DAT_105fa9ea/*ROM*/);
  _DAT_8005ab18/*SDRAM*/ = (uintptr_t)(&DAT_105fa9f8/*ROM*/);
  _DAT_8005ab1c/*SDRAM*/ = (uintptr_t)(&DAT_105faa06/*ROM*/);
  _DAT_8005ab20/*SDRAM*/ = (uintptr_t)(&DAT_105faa14/*ROM*/);
  _DAT_8005ab24/*SDRAM*/ = (uintptr_t)(&DAT_105faa22/*ROM*/);
  DAT_8005ab28/*SDRAM*/ = 0;
  prepend_to_singly_linked_list((uint32_t *)(0x80013798/*SDRAM*/));
  _DAT_8005ab2c/*SDRAM*/ = (uintptr_t)(&DAT_105faad8/*ROM*/);
  _DAT_8005ab30/*SDRAM*/ = (uintptr_t)(&DAT_105faae6/*ROM*/);
  _DAT_8005ab34/*SDRAM*/ = (uintptr_t)(&DAT_105faaf4/*ROM*/);
  _DAT_8005ab38/*SDRAM*/ = (uintptr_t)(&DAT_105fab02/*ROM*/);
  _DAT_8005ab3c/*SDRAM*/ = (uintptr_t)(&DAT_105faca4/*ROM*/);
  _DAT_8005ab40/*SDRAM*/ = (uintptr_t)(&DAT_105facb2/*ROM*/);
  _DAT_8005ab44/*SDRAM*/ = (uintptr_t)(&DAT_105facc0/*ROM*/);
  _DAT_8005ab48/*SDRAM*/ = (uintptr_t)(&DAT_105facce/*ROM*/);
  _DAT_8005ab4c/*SDRAM*/ = (uintptr_t)(&DAT_105facdc/*ROM*/);
  _DAT_8005ab50/*SDRAM*/ = (uintptr_t)(&DAT_105face8/*ROM*/);
  _DAT_8005ab54/*SDRAM*/ = (uintptr_t)(&DAT_105facf4/*ROM*/);
  _DAT_8005ab58/*SDRAM*/ = (uintptr_t)(&DAT_105fad00/*ROM*/);
  _DAT_8005ab5c/*SDRAM*/ = (uintptr_t)(&DAT_105fa9ea/*ROM*/);
  _DAT_8005ab60/*SDRAM*/ = (uintptr_t)(&DAT_105fa9f8/*ROM*/);
  _DAT_8005ab64/*SDRAM*/ = (uintptr_t)(&DAT_105faa06/*ROM*/);
  _DAT_8005ab68/*SDRAM*/ = (uintptr_t)(&DAT_105faa14/*ROM*/);
  _DAT_8005ab6c/*SDRAM*/ = (uintptr_t)(&DAT_105faa22/*ROM*/);
  DAT_8005ab70/*SDRAM*/ = 0;
  prepend_to_singly_linked_list((uint32_t *)(0x800137a8/*SDRAM*/));
  _DAT_8005ab74/*SDRAM*/ = (uintptr_t)(&DAT_105faad8/*ROM*/);
  _DAT_8005ab78/*SDRAM*/ = (uintptr_t)(&DAT_105faae6/*ROM*/);
  _DAT_8005ab7c/*SDRAM*/ = (uintptr_t)(&DAT_105faaf4/*ROM*/);
  _DAT_8005ab80/*SDRAM*/ = (uintptr_t)(&DAT_105fab02/*ROM*/);
  _DAT_8005ab84/*SDRAM*/ = (uintptr_t)(&DAT_105faca4/*ROM*/);
  _DAT_8005ab88/*SDRAM*/ = (uintptr_t)(&DAT_105facb2/*ROM*/);
  _DAT_8005ab8c/*SDRAM*/ = (uintptr_t)(&DAT_105facc0/*ROM*/);
  _DAT_8005ab90/*SDRAM*/ = (uintptr_t)(&DAT_105facce/*ROM*/);
  _DAT_8005ab94/*SDRAM*/ = (uintptr_t)(&DAT_105fad0c/*ROM*/);
  _DAT_8005ab98/*SDRAM*/ = (uintptr_t)(&DAT_105fad0c/*ROM*/);
  _DAT_8005ab9c/*SDRAM*/ = (uintptr_t)(&DAT_105fad0c/*ROM*/);
  _DAT_8005aba0/*SDRAM*/ = (uintptr_t)(&DAT_105fad0c/*ROM*/);
  _DAT_8005aba4/*SDRAM*/ = (uintptr_t)(&DAT_105fa9ea/*ROM*/);
  _DAT_8005aba8/*SDRAM*/ = (uintptr_t)(&DAT_105fa9f8/*ROM*/);
  _DAT_8005abac/*SDRAM*/ = (uintptr_t)(&DAT_105faa06/*ROM*/);
  _DAT_8005abb0/*SDRAM*/ = (uintptr_t)(&DAT_105faa14/*ROM*/);
  _DAT_8005abb4/*SDRAM*/ = (uintptr_t)(&DAT_105faa22/*ROM*/);
  DAT_8005abb8/*SDRAM*/ = 0;
  prepend_to_singly_linked_list((uint32_t *)(0x800137b8/*SDRAM*/));
  _DAT_8005abbc/*SDRAM*/ = (uintptr_t)(&DAT_105fab10/*ROM*/);
  _DAT_8005abc0/*SDRAM*/ = (uintptr_t)(&DAT_105fab1e/*ROM*/);
  _DAT_8005abc4/*SDRAM*/ = (uintptr_t)(&DAT_105fab2c/*ROM*/);
  _DAT_8005abc8/*SDRAM*/ = (uintptr_t)(&DAT_105fab3a/*ROM*/);
  _DAT_8005abcc/*SDRAM*/ = (uintptr_t)(&DAT_105fad18/*ROM*/);
  _DAT_8005abd0/*SDRAM*/ = (uintptr_t)(&DAT_105fad26/*ROM*/);
  _DAT_8005abd4/*SDRAM*/ = (uintptr_t)(&DAT_105fad34/*ROM*/);
  _DAT_8005abd8/*SDRAM*/ = (uintptr_t)(&DAT_105fad42/*ROM*/);
  _DAT_8005abdc/*SDRAM*/ = (uintptr_t)(&DAT_105fad50/*ROM*/);
  _DAT_8005abe0/*SDRAM*/ = (uintptr_t)(&DAT_105fad5c/*ROM*/);
  _DAT_8005abe4/*SDRAM*/ = (uintptr_t)(&DAT_105fad68/*ROM*/);
  _DAT_8005abe8/*SDRAM*/ = (uintptr_t)(&DAT_105fad74/*ROM*/);
  _DAT_8005abec/*SDRAM*/ = (uintptr_t)(&DAT_105fa9ea/*ROM*/);
  _DAT_8005abf0/*SDRAM*/ = (uintptr_t)(&DAT_105fa9f8/*ROM*/);
  _DAT_8005abf4/*SDRAM*/ = (uintptr_t)(&DAT_105faa06/*ROM*/);
  _DAT_8005abf8/*SDRAM*/ = (uintptr_t)(&DAT_105faa14/*ROM*/);
  _DAT_8005abfc/*SDRAM*/ = (uintptr_t)(&DAT_105faa22/*ROM*/);
  DAT_8005ac00/*SDRAM*/ = 0;
  prepend_to_singly_linked_list((uint32_t *)(0x800137c8/*SDRAM*/));
  return;
}

/* @k10d free_heap_if_flag_set_1052fa02 @ 0x1052fa02
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 290_display_settings_init (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_1052fa02(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d init_five_pointer_arrays @ 0x1052fa1a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 290_display_settings_init (unit names are model-proposed)
 * purpose:
 *   Initializes five consecutive 12-pointer arrays in SDRAM with ROM data pointers and
 *   calls a helper for each.
 * summary:
 *   The function writes 60 consecutive 4-byte values into SDRAM starting at 0x8005ac04,
 *   forming five blocks of 12 pointers each. Each block contains references to small ROM
 *   data structures (0x105fad80-0x105fae0c) and two SDRAM addresses, followed by a call to
 *   prepend_to_singly_linked_list with a unique SDRAM argument. The pattern suggests
 *   initializing a table of five similar objects or configurations.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void init_five_pointer_arrays(void)

{
  _DAT_8005ac04/*SDRAM*/ = (uintptr_t)(&DAT_105fad80/*ROM*/);
  _DAT_8005ac08/*SDRAM*/ = (uintptr_t)(&DAT_105fad8e/*ROM*/);
  _DAT_8005ac0c/*SDRAM*/ = (uintptr_t)(&DAT_105fad9c/*ROM*/);
  _DAT_8005ac10/*SDRAM*/ = (uintptr_t)(&DAT_105fadd4/*ROM*/);
  _DAT_8005ac14/*SDRAM*/ = (uintptr_t)(&DAT_105fade2/*ROM*/);
  _DAT_8005ac18/*SDRAM*/ = (uintptr_t)(&DAT_105fadf0/*ROM*/);
  _DAT_8005ac1c/*SDRAM*/ = (uintptr_t)(&DAT_105fadfe/*ROM*/);
  _DAT_8005ac20/*SDRAM*/ = (uintptr_t)(&DAT_105fae0c/*ROM*/);
  _DAT_8005ac24/*SDRAM*/ = 0x800137d8/*SDRAM*/;
  _DAT_8005ac28/*SDRAM*/ = 0x80013848/*SDRAM*/;
  prepend_to_singly_linked_list((uint32_t *)(0x800138f4/*SDRAM*/));
  _DAT_8005ac2c/*SDRAM*/ = (uintptr_t)(&DAT_105fad80/*ROM*/);
  _DAT_8005ac30/*SDRAM*/ = (uintptr_t)(&DAT_105fad8e/*ROM*/);
  _DAT_8005ac34/*SDRAM*/ = (uintptr_t)(&DAT_105fadaa/*ROM*/);
  _DAT_8005ac38/*SDRAM*/ = (uintptr_t)(&DAT_105fadd4/*ROM*/);
  _DAT_8005ac3c/*SDRAM*/ = (uintptr_t)(&DAT_105fade2/*ROM*/);
  _DAT_8005ac40/*SDRAM*/ = (uintptr_t)(&DAT_105fadf0/*ROM*/);
  _DAT_8005ac44/*SDRAM*/ = (uintptr_t)(&DAT_105fadfe/*ROM*/);
  _DAT_8005ac48/*SDRAM*/ = (uintptr_t)(&DAT_105fae0c/*ROM*/);
  _DAT_8005ac4c/*SDRAM*/ = 0x800137f4/*SDRAM*/;
  _DAT_8005ac50/*SDRAM*/ = 0x80013848/*SDRAM*/;
  prepend_to_singly_linked_list((uint32_t *)(0x80013904/*SDRAM*/));
  _DAT_8005ac54/*SDRAM*/ = (uintptr_t)(&DAT_105fad80/*ROM*/);
  _DAT_8005ac58/*SDRAM*/ = (uintptr_t)(&DAT_105fad8e/*ROM*/);
  _DAT_8005ac5c/*SDRAM*/ = (uintptr_t)(&DAT_105fadb8/*ROM*/);
  _DAT_8005ac60/*SDRAM*/ = (uintptr_t)(&DAT_105fadd4/*ROM*/);
  _DAT_8005ac64/*SDRAM*/ = (uintptr_t)(&DAT_105fade2/*ROM*/);
  _DAT_8005ac68/*SDRAM*/ = (uintptr_t)(&DAT_105fadf0/*ROM*/);
  _DAT_8005ac6c/*SDRAM*/ = (uintptr_t)(&DAT_105fadfe/*ROM*/);
  _DAT_8005ac70/*SDRAM*/ = (uintptr_t)(&DAT_105fae0c/*ROM*/);
  _DAT_8005ac74/*SDRAM*/ = 0x80013810/*SDRAM*/;
  _DAT_8005ac78/*SDRAM*/ = 0x80013848/*SDRAM*/;
  prepend_to_singly_linked_list((uint32_t *)(0x80013914/*SDRAM*/));
  _DAT_8005ac7c/*SDRAM*/ = (uintptr_t)(&DAT_105fad80/*ROM*/);
  _DAT_8005ac80/*SDRAM*/ = (uintptr_t)(&DAT_105fad8e/*ROM*/);
  _DAT_8005ac84/*SDRAM*/ = (uintptr_t)(&DAT_105fadc6/*ROM*/);
  _DAT_8005ac88/*SDRAM*/ = (uintptr_t)(&DAT_105fadd4/*ROM*/);
  _DAT_8005ac8c/*SDRAM*/ = (uintptr_t)(&DAT_105fade2/*ROM*/);
  _DAT_8005ac90/*SDRAM*/ = (uintptr_t)(&DAT_105fadf0/*ROM*/);
  _DAT_8005ac94/*SDRAM*/ = (uintptr_t)(&DAT_105fadfe/*ROM*/);
  _DAT_8005ac98/*SDRAM*/ = (uintptr_t)(&DAT_105fae0c/*ROM*/);
  _DAT_8005ac9c/*SDRAM*/ = 0x8001382c/*SDRAM*/;
  _DAT_8005aca0/*SDRAM*/ = 0x80013848/*SDRAM*/;
  prepend_to_singly_linked_list((uint32_t *)(0x80013924/*SDRAM*/));
  _DAT_8005aca4/*SDRAM*/ = (uintptr_t)(&DAT_105fad87/*ROM*/);
  _DAT_8005aca8/*SDRAM*/ = (uintptr_t)(&DAT_105fad95/*ROM*/);
  _DAT_8005acac/*SDRAM*/ = (uintptr_t)(&DAT_105fad9c/*ROM*/);
  _DAT_8005acb0/*SDRAM*/ = (uintptr_t)(&DAT_105fadd4/*ROM*/);
  _DAT_8005acb4/*SDRAM*/ = (uintptr_t)(&DAT_105fade9/*ROM*/);
  _DAT_8005acb8/*SDRAM*/ = (uintptr_t)(&DAT_105fadf7/*ROM*/);
  _DAT_8005acbc/*SDRAM*/ = (uintptr_t)(&DAT_105fadfe/*ROM*/);
  _DAT_8005acc0/*SDRAM*/ = (uintptr_t)(&DAT_105fae0c/*ROM*/);
  _DAT_8005acc4/*SDRAM*/ = 0x800137d8/*SDRAM*/;
  _DAT_8005acc8/*SDRAM*/ = 0x80013848/*SDRAM*/;
  prepend_to_singly_linked_list((uint32_t *)(0x80013934/*SDRAM*/));
  return;
}

/* @k10d free_heap_if_flag_set_1052fbf6 @ 0x1052fbf6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 290_display_settings_init (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_1052fbf6(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d initialize_two_sram_structs @ 0x1052fc0e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 290_display_settings_init (unit names are model-proposed)
 * purpose:
 *   Sets up two SDRAM data structures with ROM pointers and calls an initialization routine
 *   for each.
 * summary:
 *   The function writes pointers to ROM data (0x105fb31c, 0x105fb32a, 0x105fb323) and a
 *   SDRAM address (0x80013944) into two distinct SDRAM locations (0x8005accc and
 *   0x8005acd8). It calls prepend_to_singly_linked_list with two different SDRAM arguments
 *   (0x800139b8 and 0x800139c8), likely initializing or linking these structures. The
 *   specific role of the data structures is not determinable from the pseudocode alone.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void initialize_two_sram_structs(void)

{
  _DAT_8005accc/*SDRAM*/ = (uintptr_t)(&DAT_105fb31c/*ROM*/);
  _DAT_8005acd0/*SDRAM*/ = (uintptr_t)(&DAT_105fb32a/*ROM*/);
  _DAT_8005acd4/*SDRAM*/ = 0x80013944/*SDRAM*/;
  prepend_to_singly_linked_list((uint32_t *)(0x800139b8/*SDRAM*/));
  _DAT_8005acd8/*SDRAM*/ = (uintptr_t)(&DAT_105fb323/*ROM*/);
  _DAT_8005acdc/*SDRAM*/ = (uintptr_t)(&DAT_105fb32a/*ROM*/);
  _DAT_8005ace0/*SDRAM*/ = 0x80013944/*SDRAM*/;
  prepend_to_singly_linked_list((uint32_t *)(0x800139c8/*SDRAM*/));
  return;
}

/* @k10d free_heap_if_flag_set_1052fc6c @ 0x1052fc6c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 290_display_settings_init (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_1052fc6c(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d init_four_sram_structs @ 0x1052fc84
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 290_display_settings_init (unit names are model-proposed)
 * purpose:
 *   Initializes four consecutive 12-byte structures in SDRAM with pointers and calls a
 *   helper for each.
 * summary:
 *   The function writes a repeating pattern of four SDRAM pointers (0x80013a0c, 0x80013d0c,
 *   0x80013cdc, 0x80013eac) and two zero fields into four distinct memory locations
 *   starting at 0x8005ace4. After each 12-byte block initialization, it calls
 *   prepend_to_singly_linked_list with a unique SDRAM address (0x80013f30, 0x80013f40,
 *   0x80013f50, 0x80013f60). The first pointer in each block varies slightly (0x80013a0c,
 *   0x80013ab4, 0x800139d8), suggesting different configuration or state objects.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void init_four_sram_structs(void)

{
  _DAT_8005ace4/*SDRAM*/ = 0x80013a0c/*SDRAM*/;
  _DAT_8005ace8/*SDRAM*/ = 0x80013d0c/*SDRAM*/;
  _DAT_8005acec/*SDRAM*/ = 0x80013cdc/*SDRAM*/;
  _DAT_8005acf0/*SDRAM*/ = 0x80013eac/*SDRAM*/;
  DAT_8005acf4/*SDRAM*/ = 0;
  _DAT_8005acf6/*SDRAM*/ = 0;
  prepend_to_singly_linked_list((uint32_t *)(0x80013f30/*SDRAM*/));
  _DAT_8005acf8/*SDRAM*/ = 0x80013a0c/*SDRAM*/;
  _DAT_8005acfc/*SDRAM*/ = 0x80013d0c/*SDRAM*/;
  _DAT_8005ad00/*SDRAM*/ = 0x80013cdc/*SDRAM*/;
  _DAT_8005ad04/*SDRAM*/ = 0x80013eac/*SDRAM*/;
  DAT_8005ad08/*SDRAM*/ = 0;
  _DAT_8005ad0a/*SDRAM*/ = 0;
  prepend_to_singly_linked_list((uint32_t *)(0x80013f40/*SDRAM*/));
  _DAT_8005ad0c/*SDRAM*/ = 0x80013ab4/*SDRAM*/;
  _DAT_8005ad10/*SDRAM*/ = 0x80013d0c/*SDRAM*/;
  _DAT_8005ad14/*SDRAM*/ = 0x80013cdc/*SDRAM*/;
  _DAT_8005ad18/*SDRAM*/ = 0x80013eac/*SDRAM*/;
  DAT_8005ad1c/*SDRAM*/ = 0;
  _DAT_8005ad1e/*SDRAM*/ = 0;
  prepend_to_singly_linked_list((uint32_t *)(0x80013f50/*SDRAM*/));
  _DAT_8005ad20/*SDRAM*/ = 0x800139d8/*SDRAM*/;
  _DAT_8005ad24/*SDRAM*/ = 0x80013d0c/*SDRAM*/;
  _DAT_8005ad28/*SDRAM*/ = 0x80013cdc/*SDRAM*/;
  _DAT_8005ad2c/*SDRAM*/ = 0x80013eac/*SDRAM*/;
  DAT_8005ad30/*SDRAM*/ = 0;
  _DAT_8005ad32/*SDRAM*/ = 0;
  prepend_to_singly_linked_list((uint32_t *)(0x80013f60/*SDRAM*/));
  return;
}

/* @k10d FUN_1052fd72 @ 0x1052fd72
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 134 bytes)
 * unit: 290_display_settings_init (address-natural: after init_four_sram_structs 0x1052fc84)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1052fd72(int param_1,int param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  uVar3 = 0;
  uVar2 = 0;
  iVar1 = param_2 * 4;
  do {
    uVar2 = uVar2 + 1 & 0xffff;
    iVar4 = uVar3 * 2;
    uVar3 = uVar3 + 1 & 0xffff;
    *(uint16_t *)(param_3 + iVar4) =
         *(uint16_t *)(*(int *)(*(int *)(param_1 + 0x14) + iVar1) + uVar2 * 2);
  } while (uVar3 < 0x100);
  uVar2 = 0x100;
  do {
    iVar4 = uVar2 * 2;
    uVar2 = uVar2 + 1 & 0xffff;
    *(uint16_t *)(param_3 + iVar4) =
         *(uint16_t *)(*(int *)(*(int *)(param_1 + 0x14) + iVar1) + 0x1fe);
  } while (uVar2 < 0x400);
  uVar2 = 0x400;
  uVar3 = 0;
  do {
    uVar3 = uVar3 + 1 & 0xffff;
    iVar4 = uVar2 * 2;
    uVar2 = uVar2 + 1 & 0xffff;
    *(uint16_t *)(param_3 + iVar4) =
         *(uint16_t *)(*(int *)(*(int *)(param_1 + 0x18) + iVar1) + uVar3 * 2);
  } while (uVar2 < 0x500);
  uVar2 = 0x500;
  do {
    iVar1 = uVar2 * 2;
    uVar2 = uVar2 + 1 & 0xffff;
    *(uint16_t *)(param_3 + iVar1) =
         *(uint16_t *)(*(int *)(*(int *)(param_1 + 0x18) + param_2 * 4) + 0x1fe);
  } while (uVar2 < 0x800);
  return 0;
}

/* @k10d free_heap_block_if_flagged_1052fe16 @ 0x1052fe16
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 290_display_settings_init (unit names are model-proposed)
 * @end */

void free_heap_block_if_flagged_1052fe16(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d populate_sdr_table_and_register_entries @ 0x1052fe2e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 290_display_settings_init (unit names are model-proposed)
 * purpose:
 *   Writes 16 consecutive 10-word records into SDRAM and calls a helper with a pointer to
 *   each record's associated SDRAM location.
 * summary:
 *   The function sequentially fills 16 records (each 10 words) starting at 0x8005ad34. Each
 *   record contains pointers to ROM data (e.g., 0x105fb9f3, 0x105fde38, 0x10602e54) and
 *   SDRAM addresses in the 0x80013xxx-0x80014xxx range. After writing each record, it calls
 *   prepend_to_singly_linked_list with a pointer to a specific SDRAM address (0x800143f0
 *   through 0x800144d0, stepping by 0x10). The specific subsystem or data type is not
 *   determinable from the provided pseudocode and unknown callee.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void populate_sdr_table_and_register_entries(void)

{
  _DAT_8005ad34/*SDRAM*/ = (uintptr_t)(&DAT_105fb9f3/*ROM*/);
  _DAT_8005ad38/*SDRAM*/ = 0x8001430c/*SDRAM*/;
  _DAT_8005ad3c/*SDRAM*/ = (uintptr_t)(&DAT_105fde38/*ROM*/);
  _DAT_8005ad40/*SDRAM*/ = 0x80014344/*SDRAM*/;
  _DAT_8005ad44/*SDRAM*/ = (uintptr_t)(&DAT_10602e54);
  _DAT_8005ad48/*SDRAM*/ = 0x80013f70/*SDRAM*/;
  _DAT_8005ad4c/*SDRAM*/ = 0x80013f8c/*SDRAM*/;
  _DAT_8005ad50/*SDRAM*/ = 0x80014280/*SDRAM*/;
  _DAT_8005ad54/*SDRAM*/ = (uintptr_t)(&DAT_105fb9fa/*ROM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x800143f0/*SDRAM*/));
  _DAT_8005ad58/*SDRAM*/ = (uintptr_t)(&DAT_105fb9ec/*ROM*/);
  _DAT_8005ad5c/*SDRAM*/ = 0x80014328/*SDRAM*/;
  _DAT_8005ad60/*SDRAM*/ = (uintptr_t)(&DAT_105fde38/*ROM*/);
  _DAT_8005ad64/*SDRAM*/ = 0x80014344/*SDRAM*/;
  _DAT_8005ad68/*SDRAM*/ = (uintptr_t)(&DAT_10602e54);
  _DAT_8005ad6c/*SDRAM*/ = 0x80013f70/*SDRAM*/;
  _DAT_8005ad70/*SDRAM*/ = 0x80013f8c/*SDRAM*/;
  _DAT_8005ad74/*SDRAM*/ = 0x8001429c/*SDRAM*/;
  _DAT_8005ad78/*SDRAM*/ = (uintptr_t)(&DAT_105fb9fa/*ROM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x80014400/*SDRAM*/));
  _DAT_8005ad7c/*SDRAM*/ = (uintptr_t)(&DAT_105fb9ec/*ROM*/);
  _DAT_8005ad80/*SDRAM*/ = 0x80014328/*SDRAM*/;
  _DAT_8005ad84/*SDRAM*/ = (uintptr_t)(&DAT_105fde38/*ROM*/);
  _DAT_8005ad88/*SDRAM*/ = 0x80014344/*SDRAM*/;
  _DAT_8005ad8c/*SDRAM*/ = (uintptr_t)(&DAT_10602e54);
  _DAT_8005ad90/*SDRAM*/ = 0x80013fa8/*SDRAM*/;
  _DAT_8005ad94/*SDRAM*/ = 0x80013fc4/*SDRAM*/;
  _DAT_8005ad98/*SDRAM*/ = 0x8001429c/*SDRAM*/;
  _DAT_8005ad9c/*SDRAM*/ = (uintptr_t)(&DAT_105fb9fa/*ROM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x80014410/*SDRAM*/));
  _DAT_8005ada0/*SDRAM*/ = (uintptr_t)(&DAT_105fb9ec/*ROM*/);
  _DAT_8005ada4/*SDRAM*/ = 0x80014328/*SDRAM*/;
  _DAT_8005ada8/*SDRAM*/ = (uintptr_t)(&DAT_105fde38/*ROM*/);
  _DAT_8005adac/*SDRAM*/ = 0x80014344/*SDRAM*/;
  _DAT_8005adb0/*SDRAM*/ = (uintptr_t)(&DAT_10602e54);
  _DAT_8005adb4/*SDRAM*/ = 0x80013fe0/*SDRAM*/;
  _DAT_8005adb8/*SDRAM*/ = 0x80013ffc/*SDRAM*/;
  _DAT_8005adbc/*SDRAM*/ = 0x8001429c/*SDRAM*/;
  _DAT_8005adc0/*SDRAM*/ = (uintptr_t)(&DAT_105fb9fa/*ROM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x80014420/*SDRAM*/));
  _DAT_8005adc4/*SDRAM*/ = (uintptr_t)(&DAT_105fb9ec/*ROM*/);
  _DAT_8005adc8/*SDRAM*/ = 0x80014328/*SDRAM*/;
  _DAT_8005adcc/*SDRAM*/ = (uintptr_t)(&DAT_105fde38/*ROM*/);
  _DAT_8005add0/*SDRAM*/ = 0x80014344/*SDRAM*/;
  _DAT_8005add4/*SDRAM*/ = (uintptr_t)(&DAT_10602e54);
  _DAT_8005add8/*SDRAM*/ = 0x80014018/*SDRAM*/;
  _DAT_8005addc/*SDRAM*/ = 0x80014034/*SDRAM*/;
  _DAT_8005ade0/*SDRAM*/ = 0x8001429c/*SDRAM*/;
  _DAT_8005ade4/*SDRAM*/ = (uintptr_t)(&DAT_105fb9fa/*ROM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x80014430/*SDRAM*/));
  _DAT_8005ade8/*SDRAM*/ = (uintptr_t)(&DAT_105fb9ec/*ROM*/);
  _DAT_8005adec/*SDRAM*/ = 0x80014328/*SDRAM*/;
  _DAT_8005adf0/*SDRAM*/ = (uintptr_t)(&DAT_105fde46/*ROM*/);
  _DAT_8005adf4/*SDRAM*/ = 0x8001437c/*SDRAM*/;
  _DAT_8005adf8/*SDRAM*/ = (uintptr_t)(&DAT_10602e54);
  _DAT_8005adfc/*SDRAM*/ = 0x80014050/*SDRAM*/;
  _DAT_8005ae00/*SDRAM*/ = 0x8001406c/*SDRAM*/;
  _DAT_8005ae04/*SDRAM*/ = 0x800142d4/*SDRAM*/;
  _DAT_8005ae08/*SDRAM*/ = (uintptr_t)(&DAT_105fb9fa/*ROM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x80014440/*SDRAM*/));
  _DAT_8005ae0c/*SDRAM*/ = (uintptr_t)(&DAT_105fb9ec/*ROM*/);
  _DAT_8005ae10/*SDRAM*/ = 0x80014328/*SDRAM*/;
  _DAT_8005ae14/*SDRAM*/ = (uintptr_t)(&DAT_105fde46/*ROM*/);
  _DAT_8005ae18/*SDRAM*/ = 0x80014360/*SDRAM*/;
  _DAT_8005ae1c/*SDRAM*/ = (uintptr_t)(&DAT_10602e54);
  _DAT_8005ae20/*SDRAM*/ = 0x80014088/*SDRAM*/;
  _DAT_8005ae24/*SDRAM*/ = 0x800140a4/*SDRAM*/;
  _DAT_8005ae28/*SDRAM*/ = 0x800142d4/*SDRAM*/;
  _DAT_8005ae2c/*SDRAM*/ = (uintptr_t)(&DAT_105fb9fa/*ROM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x80014450/*SDRAM*/));
  _DAT_8005ae30/*SDRAM*/ = (uintptr_t)(&DAT_105fb9ec/*ROM*/);
  _DAT_8005ae34/*SDRAM*/ = 0x80014328/*SDRAM*/;
  _DAT_8005ae38/*SDRAM*/ = (uintptr_t)(&DAT_105fde46/*ROM*/);
  _DAT_8005ae3c/*SDRAM*/ = 0x80014344/*SDRAM*/;
  _DAT_8005ae40/*SDRAM*/ = (uintptr_t)(&DAT_10602e54);
  _DAT_8005ae44/*SDRAM*/ = 0x800140c0/*SDRAM*/;
  _DAT_8005ae48/*SDRAM*/ = 0x800140dc/*SDRAM*/;
  _DAT_8005ae4c/*SDRAM*/ = 0x800142d4/*SDRAM*/;
  _DAT_8005ae50/*SDRAM*/ = (uintptr_t)(&DAT_105fb9fa/*ROM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x80014460/*SDRAM*/));
  _DAT_8005ae54/*SDRAM*/ = (uintptr_t)(&DAT_105fb9ec/*ROM*/);
  _DAT_8005ae58/*SDRAM*/ = 0x80014328/*SDRAM*/;
  _DAT_8005ae5c/*SDRAM*/ = (uintptr_t)(&DAT_105fde38/*ROM*/);
  _DAT_8005ae60/*SDRAM*/ = 0x80014344/*SDRAM*/;
  _DAT_8005ae64/*SDRAM*/ = (uintptr_t)(&DAT_10602e54);
  _DAT_8005ae68/*SDRAM*/ = 0x800140f8/*SDRAM*/;
  _DAT_8005ae6c/*SDRAM*/ = 0x80014114/*SDRAM*/;
  _DAT_8005ae70/*SDRAM*/ = 0x80014280/*SDRAM*/;
  _DAT_8005ae74/*SDRAM*/ = (uintptr_t)(&DAT_105fb9fa/*ROM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x80014470/*SDRAM*/));
  _DAT_8005ae78/*SDRAM*/ = (uintptr_t)(&DAT_105fb9ec/*ROM*/);
  _DAT_8005ae7c/*SDRAM*/ = 0x80014328/*SDRAM*/;
  _DAT_8005ae80/*SDRAM*/ = (uintptr_t)(&DAT_105fde38/*ROM*/);
  _DAT_8005ae84/*SDRAM*/ = 0x80014344/*SDRAM*/;
  _DAT_8005ae88/*SDRAM*/ = (uintptr_t)(&DAT_10602e54);
  _DAT_8005ae8c/*SDRAM*/ = 0x80014130/*SDRAM*/;
  _DAT_8005ae90/*SDRAM*/ = 0x8001414c/*SDRAM*/;
  _DAT_8005ae94/*SDRAM*/ = 0x800142b8/*SDRAM*/;
  _DAT_8005ae98/*SDRAM*/ = (uintptr_t)(&DAT_105fb9fa/*ROM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x80014480/*SDRAM*/));
  _DAT_8005ae9c/*SDRAM*/ = (uintptr_t)(&DAT_105fb9ec/*ROM*/);
  _DAT_8005aea0/*SDRAM*/ = 0x80014328/*SDRAM*/;
  _DAT_8005aea4/*SDRAM*/ = (uintptr_t)(&DAT_105fde38/*ROM*/);
  _DAT_8005aea8/*SDRAM*/ = 0x80014344/*SDRAM*/;
  _DAT_8005aeac/*SDRAM*/ = (uintptr_t)(&DAT_10602e54);
  _DAT_8005aeb0/*SDRAM*/ = 0x80014168/*SDRAM*/;
  _DAT_8005aeb4/*SDRAM*/ = 0x80014184/*SDRAM*/;
  _DAT_8005aeb8/*SDRAM*/ = 0x800142b8/*SDRAM*/;
  _DAT_8005aebc/*SDRAM*/ = (uintptr_t)(&DAT_105fb9fa/*ROM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x80014490/*SDRAM*/));
  _DAT_8005aec0/*SDRAM*/ = (uintptr_t)(&DAT_105fb9ec/*ROM*/);
  _DAT_8005aec4/*SDRAM*/ = 0x80014328/*SDRAM*/;
  _DAT_8005aec8/*SDRAM*/ = (uintptr_t)(&DAT_105fde38/*ROM*/);
  _DAT_8005aecc/*SDRAM*/ = 0x80014344/*SDRAM*/;
  _DAT_8005aed0/*SDRAM*/ = (uintptr_t)(&DAT_10602e54);
  _DAT_8005aed4/*SDRAM*/ = 0x800141a0/*SDRAM*/;
  _DAT_8005aed8/*SDRAM*/ = 0x800141bc/*SDRAM*/;
  _DAT_8005aedc/*SDRAM*/ = 0x800142b8/*SDRAM*/;
  _DAT_8005aee0/*SDRAM*/ = (uintptr_t)(&DAT_105fb9fa/*ROM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x800144a0/*SDRAM*/));
  _DAT_8005aee4/*SDRAM*/ = (uintptr_t)(&DAT_105fb9ec/*ROM*/);
  _DAT_8005aee8/*SDRAM*/ = 0x80014328/*SDRAM*/;
  _DAT_8005aeec/*SDRAM*/ = (uintptr_t)(&DAT_105fde46/*ROM*/);
  _DAT_8005aef0/*SDRAM*/ = 0x8001437c/*SDRAM*/;
  _DAT_8005aef4/*SDRAM*/ = (uintptr_t)(&DAT_10602e54);
  _DAT_8005aef8/*SDRAM*/ = 0x800141d8/*SDRAM*/;
  _DAT_8005aefc/*SDRAM*/ = 0x800141f4/*SDRAM*/;
  _DAT_8005af00/*SDRAM*/ = 0x800142f0/*SDRAM*/;
  _DAT_8005af04/*SDRAM*/ = (uintptr_t)(&DAT_105fb9fa/*ROM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x800144b0/*SDRAM*/));
  _DAT_8005af08/*SDRAM*/ = (uintptr_t)(&DAT_105fb9ec/*ROM*/);
  _DAT_8005af0c/*SDRAM*/ = 0x80014328/*SDRAM*/;
  _DAT_8005af10/*SDRAM*/ = (uintptr_t)(&DAT_105fde46/*ROM*/);
  _DAT_8005af14/*SDRAM*/ = 0x80014360/*SDRAM*/;
  _DAT_8005af18/*SDRAM*/ = (uintptr_t)(&DAT_10602e54);
  _DAT_8005af1c/*SDRAM*/ = 0x80014210/*SDRAM*/;
  _DAT_8005af20/*SDRAM*/ = 0x8001422c/*SDRAM*/;
  _DAT_8005af24/*SDRAM*/ = 0x800142f0/*SDRAM*/;
  _DAT_8005af28/*SDRAM*/ = (uintptr_t)(&DAT_105fb9fa/*ROM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x800144c0/*SDRAM*/));
  _DAT_8005af2c/*SDRAM*/ = (uintptr_t)(&DAT_105fb9ec/*ROM*/);
  _DAT_8005af30/*SDRAM*/ = 0x80014328/*SDRAM*/;
  _DAT_8005af34/*SDRAM*/ = (uintptr_t)(&DAT_105fde46/*ROM*/);
  _DAT_8005af38/*SDRAM*/ = 0x80014344/*SDRAM*/;
  _DAT_8005af3c/*SDRAM*/ = (uintptr_t)(&DAT_10602e54);
  _DAT_8005af40/*SDRAM*/ = 0x80014248/*SDRAM*/;
  _DAT_8005af44/*SDRAM*/ = 0x80014264/*SDRAM*/;
  _DAT_8005af48/*SDRAM*/ = 0x800142f0/*SDRAM*/;
  _DAT_8005af4c/*SDRAM*/ = (uintptr_t)(&DAT_105fb9fa/*ROM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x800144d0/*SDRAM*/));
  return;
}

/* @k10d free_object_if_flag_set_105302e8 @ 0x105302e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 290_display_settings_init (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_105302e8(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x14) = 0x10602e64, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d free_object_if_flag_set_1053030a @ 0x1053030a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 290_display_settings_init (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_1053030a(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x24) = 0x10602e74, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d free_heap_if_flag_set_1053032c @ 0x1053032c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 290_display_settings_init (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_1053032c(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d init_sram_struct_from_rom @ 0x10530344
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 290_display_settings_init (unit names are model-proposed)
 * purpose:
 *   Copies five pointer/offset fields from a ROM table into an SDRAM structure and calls an
 *   initialization routine.
 * summary:
 *   Writes five values from the ROM region (0x10602e84-0x10602ebc) into consecutive SDRAM
 *   addresses (0x8005af50-0x8005af60). The values include pointers and calculated offsets
 *   (u__10602e92 + 7). Finally calls prepend_to_singly_linked_list with a fixed SDRAM
 *   address 0x80014538. The specific subsystem is not identifiable from the code alone.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void init_sram_struct_from_rom(void)

{
  _DAT_8005af50/*SDRAM*/ = (uint32_t)&DAT_10602e84;
  _DAT_8005af54/*SDRAM*/ = (uint32_t)u__10602e92;
  _DAT_8005af58/*SDRAM*/ = (uint32_t)((uint16_t *)u__10602e92 + 7);
  _DAT_8005af5c/*SDRAM*/ = (uint32_t)&DAT_10602eae;
  _DAT_8005af60/*SDRAM*/ = (uint32_t)&DAT_10602ebc;
  prepend_to_singly_linked_list((void *)0x80014538/*SDRAM*/);
  return;
}

/* @k10d free_heap_if_flag_set_1053038e @ 0x1053038e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 290_display_settings_init (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_1053038e(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d init_twelve_pointer_arrays @ 0x105303a6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 290_display_settings_init (unit names are model-proposed)
 * purpose:
 *   Initializes twelve consecutive 5-pointer arrays in SDRAM with ROM addresses and calls a
 *   helper for each.
 * summary:
 *   The function writes five pointer values into twelve consecutive 20-byte structures
 *   located at 0x8005af64 through 0x8005b03c. Each structure is populated with addresses
 *   from the ROM region (0x10602ecc-0x10602f90), with the second pointer varying per
 *   structure. After each set of five pointers is written, it calls
 *   prepend_to_singly_linked_list with a unique SDRAM address argument (0x800145c8 through
 *   0x80014668). The final structure uses the same ROM address (0x10602f66) for all five
 *   pointers.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void init_twelve_pointer_arrays(void)

{
  _DAT_8005af64/*SDRAM*/ = (uintptr_t)(&DAT_10602ecc);
  _DAT_8005af68/*SDRAM*/ = (uintptr_t)(&DAT_10602eda);
  _DAT_8005af6c/*SDRAM*/ = (uintptr_t)(&DAT_10602f74);
  _DAT_8005af70/*SDRAM*/ = (uintptr_t)(&DAT_10602f82);
  _DAT_8005af74/*SDRAM*/ = (uintptr_t)(&DAT_10602f90);
  prepend_to_singly_linked_list((uint32_t *)(0x800145c8/*SDRAM*/));
  _DAT_8005af78/*SDRAM*/ = (uintptr_t)(&DAT_10602ecc);
  _DAT_8005af7c/*SDRAM*/ = (uintptr_t)(&DAT_10602ee8);
  _DAT_8005af80/*SDRAM*/ = (uintptr_t)(&DAT_10602f74);
  _DAT_8005af84/*SDRAM*/ = (uintptr_t)(&DAT_10602f82);
  _DAT_8005af88/*SDRAM*/ = (uintptr_t)(&DAT_10602f90);
  prepend_to_singly_linked_list((uint32_t *)(0x800145d8/*SDRAM*/));
  _DAT_8005af8c/*SDRAM*/ = (uintptr_t)(&DAT_10602ecc);
  _DAT_8005af90/*SDRAM*/ = (uintptr_t)(&DAT_10602ef6);
  _DAT_8005af94/*SDRAM*/ = (uintptr_t)(&DAT_10602f74);
  _DAT_8005af98/*SDRAM*/ = (uintptr_t)(&DAT_10602f82);
  _DAT_8005af9c/*SDRAM*/ = (uintptr_t)(&DAT_10602f90);
  prepend_to_singly_linked_list((uint32_t *)(0x800145e8/*SDRAM*/));
  _DAT_8005afa0/*SDRAM*/ = (uintptr_t)(&DAT_10602ecc);
  _DAT_8005afa4/*SDRAM*/ = (uintptr_t)(&DAT_10602f04);
  _DAT_8005afa8/*SDRAM*/ = (uintptr_t)(&DAT_10602f74);
  _DAT_8005afac/*SDRAM*/ = (uintptr_t)(&DAT_10602f82);
  _DAT_8005afb0/*SDRAM*/ = (uintptr_t)(&DAT_10602f90);
  prepend_to_singly_linked_list((uint32_t *)(0x800145f8/*SDRAM*/));
  _DAT_8005afb4/*SDRAM*/ = (uintptr_t)(&DAT_10602ecc);
  _DAT_8005afb8/*SDRAM*/ = (uintptr_t)(&DAT_10602f12);
  _DAT_8005afbc/*SDRAM*/ = (uintptr_t)(&DAT_10602f74);
  _DAT_8005afc0/*SDRAM*/ = (uintptr_t)(&DAT_10602f82);
  _DAT_8005afc4/*SDRAM*/ = (uintptr_t)(&DAT_10602f90);
  prepend_to_singly_linked_list((uint32_t *)(0x80014608/*SDRAM*/));
  _DAT_8005afc8/*SDRAM*/ = (uintptr_t)(&DAT_10602ecc);
  _DAT_8005afcc/*SDRAM*/ = (uintptr_t)(&DAT_10602f20);
  _DAT_8005afd0/*SDRAM*/ = (uintptr_t)(&DAT_10602f74);
  _DAT_8005afd4/*SDRAM*/ = (uintptr_t)(&DAT_10602f82);
  _DAT_8005afd8/*SDRAM*/ = (uintptr_t)(&DAT_10602f90);
  prepend_to_singly_linked_list((uint32_t *)(0x80014618/*SDRAM*/));
  _DAT_8005afdc/*SDRAM*/ = (uintptr_t)(&DAT_10602ecc);
  _DAT_8005afe0/*SDRAM*/ = (uintptr_t)(&DAT_10602f2e);
  _DAT_8005afe4/*SDRAM*/ = (uintptr_t)(&DAT_10602f74);
  _DAT_8005afe8/*SDRAM*/ = (uintptr_t)(&DAT_10602f82);
  _DAT_8005afec/*SDRAM*/ = (uintptr_t)(&DAT_10602f90);
  prepend_to_singly_linked_list((uint32_t *)(0x80014628/*SDRAM*/));
  _DAT_8005aff0/*SDRAM*/ = (uintptr_t)(&DAT_10602ecc);
  _DAT_8005aff4/*SDRAM*/ = (uintptr_t)(&DAT_10602f3c);
  _DAT_8005aff8/*SDRAM*/ = (uintptr_t)(&DAT_10602f74);
  _DAT_8005affc/*SDRAM*/ = (uintptr_t)(&DAT_10602f82);
  _DAT_8005b000/*SDRAM*/ = (uintptr_t)(&DAT_10602f90);
  prepend_to_singly_linked_list((uint32_t *)(0x80014638/*SDRAM*/));
  _DAT_8005b004/*SDRAM*/ = (uintptr_t)(&DAT_10602ecc);
  _DAT_8005b008/*SDRAM*/ = (uintptr_t)(&DAT_10602f4a);
  _DAT_8005b00c/*SDRAM*/ = (uintptr_t)(&DAT_10602f74);
  _DAT_8005b010/*SDRAM*/ = (uintptr_t)(&DAT_10602f82);
  _DAT_8005b014/*SDRAM*/ = (uintptr_t)(&DAT_10602f90);
  prepend_to_singly_linked_list((uint32_t *)(0x80014648/*SDRAM*/));
  _DAT_8005b018/*SDRAM*/ = (uintptr_t)(&DAT_10602ecc);
  _DAT_8005b01c/*SDRAM*/ = (uintptr_t)(&DAT_10602f58);
  _DAT_8005b020/*SDRAM*/ = (uintptr_t)(&DAT_10602f74);
  _DAT_8005b024/*SDRAM*/ = (uintptr_t)(&DAT_10602f82);
  _DAT_8005b028/*SDRAM*/ = (uintptr_t)(&DAT_10602f90);
  prepend_to_singly_linked_list((uint32_t *)(0x80014658/*SDRAM*/));
  _DAT_8005b02c/*SDRAM*/ = (uintptr_t)(&DAT_10602f66);
  _DAT_8005b030/*SDRAM*/ = (uintptr_t)(&DAT_10602f66);
  _DAT_8005b034/*SDRAM*/ = (uintptr_t)(&DAT_10602f66);
  _DAT_8005b038/*SDRAM*/ = (uintptr_t)(&DAT_10602f66);
  _DAT_8005b03c/*SDRAM*/ = (uintptr_t)(&DAT_10602f66);
  prepend_to_singly_linked_list((uint32_t *)(0x80014668/*SDRAM*/));
  return;
}

/* @k10d free_heap_if_flag_set_105305ac @ 0x105305ac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 290_display_settings_init (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_105305ac(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d initialize_pointer_table @ 0x105305c4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 290_display_settings_init (unit names are model-proposed)
 * purpose:
 *   Populates a block of SDRAM globals with pointers to ROM data and SDRAM addresses.
 * summary:
 *   The function writes a series of pointers to DAT_10602xxx (ROM) and 0x80014xxx (SDRAM)
 *   into consecutive globals starting at 0x8005b040. It repeats this pattern for a second
 *   block starting at 0x8005b07c. It calls prepend_to_singly_linked_list twice with
 *   different SDRAM arguments (0x80014724 and 0x80014734). The specific role of the table
 *   or the callee is not determinable from the provided context.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void initialize_pointer_table(void)

{
  _DAT_8005b040/*SDRAM*/ = (uint32_t)(&DAT_10602fa0);
  _DAT_8005b044/*SDRAM*/ = (uint32_t)(&DAT_10602fae);
  _DAT_8005b048/*SDRAM*/ = (uint32_t)(&DAT_10602fb5);
  _DAT_8005b04c/*SDRAM*/ = (uint32_t)(&DAT_10602fbc);
  _DAT_8005b050/*SDRAM*/ = (uint32_t)(&DAT_10602fca);
  _DAT_8005b054/*SDRAM*/ = (uint32_t)(&DAT_10602fd8);
  _DAT_8005b058/*SDRAM*/ = (uint32_t)(&DAT_10602fe6);
  _DAT_8005b05c/*SDRAM*/ = (uint32_t)(&DAT_10602fed);
  _DAT_8005b060/*SDRAM*/ = (uint32_t)(&DAT_10602ff4);
  _DAT_8005b064/*SDRAM*/ = (uint32_t)(&DAT_10603002);
  _DAT_8005b068/*SDRAM*/ = (uint32_t)(&DAT_10603010);
  _DAT_8005b06c/*SDRAM*/ = (uint32_t)(&DAT_1060301e);
  _DAT_8005b070/*SDRAM*/ = 0x80014678/*SDRAM*/;
  _DAT_8005b074/*SDRAM*/ = 0x80014694/*SDRAM*/;
  _DAT_8005b078/*SDRAM*/ = 0x800146b0/*SDRAM*/;
  prepend_to_singly_linked_list((uint32_t *)(0x80014724/*SDRAM*/));
  _DAT_8005b07c/*SDRAM*/ = (uint32_t)(&DAT_10602fa0);
  _DAT_8005b080/*SDRAM*/ = (uint32_t)(&DAT_10602fae);
  _DAT_8005b084/*SDRAM*/ = (uint32_t)(&DAT_10602fb5);
  _DAT_8005b088/*SDRAM*/ = (uint32_t)(&DAT_10602fbc);
  _DAT_8005b08c/*SDRAM*/ = (uint32_t)(&DAT_10602fca);
  _DAT_8005b090/*SDRAM*/ = (uint32_t)(&DAT_10602fd8);
  _DAT_8005b094/*SDRAM*/ = (uint32_t)(&DAT_10602fe6);
  _DAT_8005b098/*SDRAM*/ = (uint32_t)(&DAT_10602fed);
  _DAT_8005b09c/*SDRAM*/ = (uint32_t)(&DAT_10602ff4);
  _DAT_8005b0a0/*SDRAM*/ = (uint32_t)(&DAT_10603002);
  _DAT_8005b0a4/*SDRAM*/ = (uint32_t)(&DAT_10603010);
  _DAT_8005b0a8/*SDRAM*/ = (uint32_t)(&DAT_1060301e);
  _DAT_8005b0ac/*SDRAM*/ = 0x80014678/*SDRAM*/;
  _DAT_8005b0b0/*SDRAM*/ = 0x80014694/*SDRAM*/;
  _DAT_8005b0b4/*SDRAM*/ = 0x800146b0/*SDRAM*/;
  prepend_to_singly_linked_list((uint32_t *)(0x80014734/*SDRAM*/));
  return;
}

/* @k10d free_object_if_flag_set_1053070a @ 0x1053070a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 290_display_settings_init (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_1053070a(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x14) = 0x1060e03c, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d FUN_1053072c @ 0x1053072c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 290_display_settings_init (address-natural: after free_object_if_flag_set_1053070a 0x1053070a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1053072c(int param_1,int param_2,int param_3)

{
  int iVar1;
  uint8_t *puVar2;
  int iVar3;
  
  puVar2 = *(uint8_t **)(*(int *)(param_1 + 8) + param_2 * 4);
  iVar1 = 0;
  iVar3 = 0x3ff;
  do {
    *(uint8_t *)(iVar1 + param_3) = *puVar2;
    *(uint8_t *)(iVar1 + 1 + param_3) = puVar2[1];
    *(uint8_t *)(iVar1 + 2 + param_3) = puVar2[2];
    *(uint8_t *)(param_3 + iVar1 + 3) = puVar2[3];
    puVar2 = puVar2 + 4;
    iVar3 = iVar3 + -1;
    iVar1 = iVar1 + 4;
  } while (-1 < iVar3);
  return;
}

/* @k10d FUN_1053076c @ 0x1053076c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 298 bytes)
 * unit: 290_display_settings_init (address-natural: after free_object_if_flag_set_1053070a 0x1053070a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1053076c(int param_1,uint32_t param_2,int param_3)

{
  uint8_t *puVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  ushort auStack_c [4];
  
  iVar5 = *(int *)(param_1 + 0x10);
  auStack_c[0] = *(ushort *)(iVar5 + 8);
  auStack_c[1] = *(uint16_t *)(iVar5 + 10);
  auStack_c[2] = *(uint16_t *)(iVar5 + 0xc);
  uVar2 = 0xffff;
  auStack_c[3] = *(uint16_t *)(iVar5 + 0xe);
  uVar3 = 0;
  do {
    if (auStack_c[uVar3] < uVar2) {
      uVar2 = (uint)auStack_c[uVar3];
    }
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 4);
  uVar2 = uVar2 * 0xfff >> 8 & 0xffff;
  if (uVar2 < 4000) {
    if (uVar2 < 0xf33) {
      if (uVar2 < 0xe67) {
        if (uVar2 < 0xd9a) {
          if (uVar2 < 0xccd) {
            if (uVar2 < 0xc00) {
              if (uVar2 < 0xb34) {
                if (uVar2 < 0xa66) {
                  if (uVar2 < 0x99a) {
                    puVar1 = (uint8_t *)0x1060303c;
                  }
                  else {
                    puVar1 = (uint8_t *)0x1060503c;
                  }
                }
                else {
                  puVar1 = (uint8_t *)0x1060603c;
                }
              }
              else {
                puVar1 = (uint8_t *)0x1060703c;
              }
            }
            else {
              puVar1 = (uint8_t *)0x1060803c;
            }
          }
          else {
            puVar1 = (uint8_t *)0x1060903c;
          }
        }
        else {
          puVar1 = (uint8_t *)0x1060a03c;
        }
      }
      else {
        puVar1 = (uint8_t *)0x1060b03c;
      }
    }
    else {
      puVar1 = (uint8_t *)0x1060c03c;
    }
  }
  else {
    puVar1 = (uint8_t *)0x1060d03c;
  }
  iVar5 = 0;
  iVar4 = 0x3ff;
  do {
    *(uint8_t *)(iVar5 + param_3) = *puVar1;
    *(uint8_t *)(iVar5 + 1 + param_3) = puVar1[1];
    *(uint8_t *)(iVar5 + 2 + param_3) = puVar1[2];
    *(uint8_t *)(param_3 + iVar5 + 3) = puVar1[3];
    puVar1 = puVar1 + 4;
    iVar4 = iVar4 + -1;
    iVar5 = iVar5 + 4;
  } while (-1 < iVar4);
  return;
}

/* @k10d free_object_if_flag_set_10530896 @ 0x10530896
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 290_display_settings_init (unit names are model-proposed)
 * purpose:
 *   Stores a vtable pointer at offset 0x14 and frees the object if the low bit of param_2
 *   is set.
 * summary:
 *   Takes an object pointer and a flags word. If the pointer is non-NULL, it writes the
 *   address of DAT_1061e05c (likely a vtable) into the object at offset 0x14. If bit 0 of
 *   the flags word is set, it calls heap_free on the object. This matches the Cfront
 *   operator delete idiom: store vtable, then free if the flag indicates a heap allocation.
 * @end */

void free_object_if_flag_set_10530896(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(void **)(param_1 + 0x14) = &DAT_1061e05c, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d init_three_sram_structs @ 0x105308b8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 290_display_settings_init (unit names are model-proposed)
 * purpose:
 *   Initializes three consecutive SDRAM structures with identical ROM pointers and distinct
 *   data addresses.
 * summary:
 *   The function writes a fixed set of pointers to ROM data (0x1061e05c, 0x1060e053,
 *   0x1060e04c) and SDRAM addresses into three blocks of globals starting at 0x8005b0b8,
 *   0x8005b0d0, and 0x8005b0e8. It calls prepend_to_singly_linked_list with increasing
 *   SDRAM arguments (0x8001480c, 0x8001481c, 0x8001482c) after each block initialization.
 *   The pattern suggests setting up three similar objects or channels in SDRAM.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void init_three_sram_structs(void)

{
  _DAT_8005b0cc/*SDRAM*/ = (uintptr_t)(&DAT_1061e05c);
  _DAT_8005b0b8/*SDRAM*/ = (uintptr_t)(&DAT_1060e053);
  _DAT_8005b0bc/*SDRAM*/ = (uintptr_t)(&DAT_1060e04c);
  _DAT_8005b0c0/*SDRAM*/ = 0x8001477c/*SDRAM*/;
  _DAT_8005b0c4/*SDRAM*/ = 0x80014798/*SDRAM*/;
  _DAT_8005b0c8/*SDRAM*/ = 0;
  prepend_to_singly_linked_list((uint32_t *)(0x8001480c/*SDRAM*/));
  _DAT_8005b0e4/*SDRAM*/ = (uintptr_t)(&DAT_1061e05c);
  _DAT_8005b0d0/*SDRAM*/ = (uintptr_t)(&DAT_1060e053);
  _DAT_8005b0d4/*SDRAM*/ = (uintptr_t)(&DAT_1060e04c);
  _DAT_8005b0d8/*SDRAM*/ = 0x80014744/*SDRAM*/;
  _DAT_8005b0dc/*SDRAM*/ = 0x80014798/*SDRAM*/;
  _DAT_8005b0e0/*SDRAM*/ = 0;
  prepend_to_singly_linked_list((uint32_t *)(0x8001481c/*SDRAM*/));
  _DAT_8005b0fc/*SDRAM*/ = (uintptr_t)(&DAT_1061e05c);
  _DAT_8005b0e8/*SDRAM*/ = (uintptr_t)(&DAT_1060e053);
  _DAT_8005b0ec/*SDRAM*/ = (uintptr_t)(&DAT_1060e04c);
  _DAT_8005b0f0/*SDRAM*/ = 0x80014760/*SDRAM*/;
  _DAT_8005b0f4/*SDRAM*/ = 0x80014798/*SDRAM*/;
  _DAT_8005b0f8/*SDRAM*/ = 0;
  prepend_to_singly_linked_list((uint32_t *)(0x8001482c/*SDRAM*/));
  return;
}

/* @k10d get_or_init_singleton_10530978 @ 0x10530978
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 290_display_settings_init (unit names are model-proposed)
 * @end */

uint32_t get_or_init_singleton_10530978(void)

{
  if (iRam8005b104 == 0) {
    iRam8005b104 = 1;
    alloc_one_byte_if_null_10530a18(0x8005b100/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8001487c/*SDRAM*/);
  }
  return 0x8005b100/*SDRAM*/;
}

/* @k10d FUN_105309aa @ 0x105309aa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 290_display_settings_init (address-natural: after get_or_init_singleton_10530978 0x10530978)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_105309aa(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == -1) {
    uVar1 = 0;
  }
  else {
    uVar1 = *(uint32_t *)(param_2 * 4 + -0x7ffeb7c4);
  }
  return uVar1;
}

/* @k10d FUN_105309be @ 0x105309be
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 290_display_settings_init (address-natural: after get_or_init_singleton_10530978 0x10530978)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool FUN_105309be(uint32_t param_1,int param_2)

{
  return param_2 != -1;
}

/* @k10d iterate_string_table_entries @ 0x105309c8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 290_display_settings_init (unit names are model-proposed)
 * purpose:
 *   Iterates over a 29-entry pointer table, calling two helper functions on each entry
 *   until one returns non-zero.
 * summary:
 *   The function loops 29 times (0x1d), reading a pointer from a global table at
 *   DAT_-0x7ffeb7c4. For each entry it calls count_string_bytes to get a value, then calls
 *   compare_byte_arrays with param_2, the entry pointer, and that value. If
 *   compare_byte_arrays returns 0, it returns the current index; otherwise it continues. If
 *   all 29 entries are processed without a zero return, it returns -1. The specific roles
 *   of the callees and the table contents are unknown.
 * @end */

int iterate_string_table_entries(uint32_t param_1,void *param_2)

{
  int iVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  
  iVar4 = 0;
  iVar2 = 0;
  do {
    pcVar3 = *(char **)(iVar2 + -0x7ffeb7c4);
    iVar1 = count_string_bytes(pcVar3);
    iVar1 = compare_byte_arrays(param_2,pcVar3,iVar1);
    if (iVar1 == 0) {
      return iVar4;
    }
    iVar2 = iVar2 + 4;
    iVar4 = iVar4 + 1;
  } while (iVar2 < 0x1d);
  return -1;
}

/* @k10d alloc_one_byte_if_null_10530a18 @ 0x10530a18
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 290_display_settings_init (unit names are model-proposed)
 * @end */

void alloc_one_byte_if_null_10530a18(int param_1)

{
  if (param_1 == 0) {
    heap_alloc((void *)1);
  }
  return;
}

/* @k10d free_heap_if_flag_set_10530a2c @ 0x10530a2c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 290_display_settings_init (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_10530a2c(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d return_constant_0x33 @ 0x10530a44
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 290_display_settings_init (unit names are model-proposed)
 * @end */

uint32_t return_constant_0x33(uint32_t param_x0)

{
  return 0x33;
}

/* @k10d FUN_10530a48 @ 0x10530a48
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 220 bytes)
 * unit: 290_display_settings_init (address-natural: after return_constant_0x33 0x10530a44)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10530a48(uint32_t param_1,uint16_t *param_2,uint16_t *param_3)

{
  *param_2 = *param_3;
  param_2[1] = param_3[1];
  param_2[2] = param_3[2];
  param_2[3] = param_3[3];
  param_2[4] = param_3[4];
  param_2[5] = param_3[5];
  param_2[6] = param_3[6];
  param_2[7] = param_3[7];
  param_2[8] = param_3[8];
  param_2[9] = param_3[9];
  param_2[10] = param_3[10];
  param_2[0xb] = param_3[0xb];
  param_2[0xc] = param_3[0xc];
  param_2[0xd] = param_3[0xd];
  param_2[0xe] = param_3[0xe];
  param_2[0xf] = param_3[0xf];
  param_2[0x10] = param_3[0x10];
  param_2[0x11] = param_3[0x11];
  param_2[0x12] = param_3[0x12];
  *(uint8_t *)(param_2 + 0x13) = *(uint8_t *)(param_3 + 0x13);
  *(uint8_t *)((int)param_2 + 0x27) = *(uint8_t *)((int)param_3 + 0x27);
  *(uint8_t *)(param_2 + 0x14) = *(uint8_t *)(param_3 + 0x14);
  *(uint8_t *)((int)param_2 + 0x29) = *(uint8_t *)((int)param_3 + 0x29);
  *(uint8_t *)(param_2 + 0x15) = *(uint8_t *)(param_3 + 0x15);
  *(uint8_t *)((int)param_2 + 0x2b) = *(uint8_t *)((int)param_3 + 0x2b);
  *(uint8_t *)(param_2 + 0x16) = *(uint8_t *)(param_3 + 0x16);
  *(uint8_t *)((int)param_2 + 0x2d) = *(uint8_t *)((int)param_3 + 0x2d);
  *(uint8_t *)(param_2 + 0x17) = *(uint8_t *)(param_3 + 0x17);
  *(uint8_t *)((int)param_2 + 0x2f) = *(uint8_t *)((int)param_3 + 0x2f);
  *(uint8_t *)(param_2 + 0x18) = *(uint8_t *)(param_3 + 0x18);
  *(uint8_t *)((int)param_2 + 0x31) = *(uint8_t *)((int)param_3 + 0x31);
  *(uint8_t *)(param_2 + 0x19) = *(uint8_t *)(param_3 + 0x19);
  return;
}

/* @k10d copy_0x32_byte_struct @ 0x10530b24
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 290_display_settings_init (unit names are model-proposed)
 * @end */

void copy_0x32_byte_struct(void *param_1,uint16_t *param_2,uint16_t *param_3)

{
  *param_3 = *param_2;
  param_3[1] = param_2[1];
  param_3[2] = param_2[2];
  param_3[3] = param_2[3];
  param_3[4] = param_2[4];
  param_3[5] = param_2[5];
  param_3[6] = param_2[6];
  param_3[7] = param_2[7];
  param_3[8] = param_2[8];
  param_3[9] = param_2[9];
  param_3[10] = param_2[10];
  param_3[0xb] = param_2[0xb];
  param_3[0xc] = param_2[0xc];
  param_3[0xd] = param_2[0xd];
  param_3[0xe] = param_2[0xe];
  param_3[0xf] = param_2[0xf];
  param_3[0x10] = param_2[0x10];
  param_3[0x11] = param_2[0x11];
  param_3[0x12] = param_2[0x12];
  *(uint8_t *)(param_3 + 0x13) = *(uint8_t *)(param_2 + 0x13);
  *(uint8_t *)((int)param_3 + 0x27) = *(uint8_t *)((int)param_2 + 0x27);
  *(uint8_t *)(param_3 + 0x14) = *(uint8_t *)(param_2 + 0x14);
  *(uint8_t *)((int)param_3 + 0x29) = *(uint8_t *)((int)param_2 + 0x29);
  *(uint8_t *)(param_3 + 0x15) = *(uint8_t *)(param_2 + 0x15);
  *(uint8_t *)((int)param_3 + 0x2b) = *(uint8_t *)((int)param_2 + 0x2b);
  *(uint8_t *)(param_3 + 0x16) = *(uint8_t *)(param_2 + 0x16);
  *(uint8_t *)((int)param_3 + 0x2d) = *(uint8_t *)((int)param_2 + 0x2d);
  *(uint8_t *)(param_3 + 0x17) = *(uint8_t *)(param_2 + 0x17);
  *(uint8_t *)((int)param_3 + 0x2f) = *(uint8_t *)((int)param_2 + 0x2f);
  *(uint8_t *)(param_3 + 0x18) = *(uint8_t *)(param_2 + 0x18);
  *(uint8_t *)((int)param_3 + 0x31) = *(uint8_t *)((int)param_2 + 0x31);
  *(uint8_t *)(param_3 + 0x19) = *(uint8_t *)(param_2 + 0x19);
  return;
}

/* @k10d return_constant_0x5468 @ 0x10530c00
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 290_display_settings_init (unit names are model-proposed)
 * @end */

uint32_t return_constant_0x5468(uint32_t param_x0)

{
  return 0x5468;
}

/* @k10d FUN_10530c06 @ 0x10530c06
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 580 bytes)
 * unit: 290_display_settings_init (address-natural: after return_constant_0x5468 0x10530c00)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10530c06(uint32_t param_1,ushort *param_2,ushort *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  int iVar12;
  
  *param_2 = *param_3;
  uVar9 = 0;
  param_2[1] = param_3[1];
  iVar3 = *(int *)(param_3 + 2);
  if (param_3[1] != 0) {
    do {
      uVar10 = (uint)*param_3;
      uVar8 = 0;
      if (uVar10 != 0) {
        do {
          iVar1 = uVar9 * 2 * uVar10;
          *(uint16_t *)((int)param_2 + uVar8 * 2 + iVar1 + 4) =
               *(uint16_t *)(uVar8 * 2 + iVar1 + iVar3);
          uVar10 = (uint)*param_3;
          uVar8 = uVar8 + 1 & 0xffff;
        } while (uVar8 < uVar10);
      }
      uVar9 = uVar9 + 1 & 0xffff;
    } while (uVar9 < param_3[1]);
  }
  iVar3 = (uint)param_3[1] * (uint)*param_3;
  iVar4 = *(int *)(param_3 + 4);
  iVar1 = iVar3 * 2 + 4;
  uVar9 = 0;
  if (param_3[1] != 0) {
    do {
      uVar10 = (uint)*param_3;
      uVar8 = 0;
      if (uVar10 != 0) {
        do {
          iVar5 = uVar9 * 2 * uVar10;
          *(uint16_t *)((int)param_2 + uVar8 * 2 + iVar5 + iVar1) =
               *(uint16_t *)(uVar8 * 2 + iVar5 + iVar4);
          uVar10 = (uint)*param_3;
          uVar8 = uVar8 + 1 & 0xffff;
        } while (uVar8 < uVar10);
      }
      uVar9 = uVar9 + 1 & 0xffff;
    } while (uVar9 < param_3[1]);
  }
  iVar4 = (uint)param_3[1] * (uint)*param_3;
  iVar5 = *(int *)(param_3 + 6);
  iVar1 = iVar4 * 2 + iVar1;
  uVar9 = 0;
  if (param_3[1] != 0) {
    do {
      uVar10 = (uint)*param_3;
      uVar8 = 0;
      if (uVar10 != 0) {
        do {
          iVar6 = uVar9 * 2 * uVar10;
          *(uint16_t *)((int)param_2 + uVar8 * 2 + iVar6 + iVar1) =
               *(uint16_t *)(uVar8 * 2 + iVar6 + iVar5);
          uVar10 = (uint)*param_3;
          uVar8 = uVar8 + 1 & 0xffff;
        } while (uVar8 < uVar10);
      }
      uVar9 = uVar9 + 1 & 0xffff;
    } while (uVar9 < param_3[1]);
  }
  iVar5 = (uint)param_3[1] * (uint)*param_3;
  iVar6 = *(int *)(param_3 + 8);
  iVar1 = iVar5 * 2 + iVar1;
  uVar9 = 0;
  if (param_3[1] != 0) {
    do {
      uVar10 = (uint)*param_3;
      uVar8 = 0;
      if (uVar10 != 0) {
        do {
          iVar7 = uVar9 * 2 * uVar10;
          *(uint16_t *)((int)param_2 + uVar8 * 2 + iVar7 + iVar1) =
               *(uint16_t *)(uVar8 * 2 + iVar7 + iVar6);
          uVar10 = (uint)*param_3;
          uVar8 = uVar8 + 1 & 0xffff;
        } while (uVar8 < uVar10);
      }
      uVar9 = uVar9 + 1 & 0xffff;
    } while (uVar9 < param_3[1]);
  }
  iVar6 = (uint)param_3[1] * (uint)*param_3;
  iVar7 = *(int *)(param_3 + 10);
  iVar1 = iVar6 * 2 + iVar1;
  uVar9 = 0;
  if (param_3[1] != 0) {
    do {
      uVar10 = (uint)*param_3;
      uVar8 = 0;
      if (uVar10 != 0) {
        do {
          iVar11 = uVar9 * 2 * uVar10;
          *(uint16_t *)((int)param_2 + uVar8 * 2 + iVar11 + iVar1) =
               *(uint16_t *)(uVar8 * 2 + iVar11 + iVar7);
          uVar10 = (uint)*param_3;
          uVar8 = uVar8 + 1 & 0xffff;
        } while (uVar8 < uVar10);
      }
      uVar9 = uVar9 + 1 & 0xffff;
    } while (uVar9 < param_3[1]);
  }
  iVar7 = (uint)param_3[1] * (uint)*param_3;
  iVar1 = iVar7 * 2 + iVar1;
  iVar11 = *(int *)(param_3 + 0xc);
  uVar9 = 0;
  if (param_3[1] != 0) {
    do {
      uVar10 = (uint)*param_3;
      uVar8 = 0;
      if (uVar10 != 0) {
        do {
          iVar12 = uVar9 * 4 * uVar10;
          *(uint32_t *)((int)param_2 + uVar8 * 4 + iVar12 + iVar1) =
               *(uint32_t *)(uVar8 * 4 + iVar12 + iVar11);
          uVar10 = (uint)*param_3;
          uVar8 = uVar8 + 1 & 0xffff;
        } while (uVar8 < uVar10);
      }
      uVar9 = uVar9 + 1 & 0xffff;
    } while (uVar9 < param_3[1]);
  }
  iVar11 = (uint)param_3[1] * (uint)*param_3;
  iVar12 = *(int *)(param_3 + 0xe);
  uVar9 = 0;
  if (param_3[1] != 0) {
    do {
      uVar10 = (uint)*param_3;
      uVar8 = 0;
      if (uVar10 != 0) {
        do {
          iVar2 = uVar9 * 4 * uVar10;
          *(uint32_t *)((int)param_2 + uVar8 * 4 + iVar2 + iVar11 * 4 + iVar1) =
               *(uint32_t *)(uVar8 * 4 + iVar2 + iVar12);
          uVar10 = (uint)*param_3;
          uVar8 = uVar8 + 1 & 0xffff;
        } while (uVar8 < uVar10);
      }
      uVar9 = uVar9 + 1 & 0xffff;
    } while (uVar9 < param_3[1]);
  }
  *(uint32_t *)
   (param_2 +
   iVar3 + iVar4 + iVar5 + iVar6 + iVar7 + iVar11 * 2 + (uint)param_3[1] * (uint)*param_3 * 2 + 2) =
       *(uint32_t *)(param_3 + 0x10);
  return;
}
