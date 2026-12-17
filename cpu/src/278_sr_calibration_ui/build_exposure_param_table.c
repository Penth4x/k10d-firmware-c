/* @k10d build_exposure_param_table @ 0x1051fa1e
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Populates a parameter table with exposure and sensor settings derived from the object's
 *   state.
 * summary:
 *   The function reads configuration values from the input object (param_1) and a lookup
 *   table at 0x105d6f90. It conditionally calls call_subroutine_and_flag_on_error or
 *   call_subroutine_and_set_flag based on the configuration type (6 or 7). It then iterates
 *   through a series of calls to build_and_dispatch_draw_params, passing various fields
 *   from the object (such as param_1[0x19] through param_1[0x1e]) and constants to populate
 *   a structure or table. The specific fields and the use of 'exposure' related terms in
 *   the brief (AE, EV, etc.) suggest this is preparing exposure or sensor readout
 *   parameters, likely for the PRIME DSP or sensor controller.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int * build_exposure_param_table(int *param_1)

{
  struct {   /* the stock frame: SP-0xc8 .. SP+0x0, every local at its stock offset */
    uint8_t auStack_c8[12];
    uint8_t _pad_c[68];
    uint16_t auStack_78[16]; /* stock 0x1051fa28..0x1051fa7c (FP-0x70..-0x50): 4x4 bg-color highlight table */
    uint8_t auStack_58[80];
    uint8_t _pad_c0[8];
  } _frm;
  uint16_t uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint8_t *puVar5;
  uint8_t *puVar6;
  int iVar7;
  uint *puVar8;
  uint uVar9;
  void *pvVar10;
  void *pvVar11;
  uint8_t *puVar12;
  byte *pbVar13;
  uint uVar14;
  int iVar15;
  uintptr_t sp;
  uint8_t *puVar16;
  
  puVar16 = _frm.auStack_c8;
  /* Stock 0x1051fa28..0x1051fa7c (dropped by Ghidra due to extsb+addn r14 addressing): */
  _frm.auStack_78[0] = 0xff;
  _frm.auStack_78[1] = 1;
  _frm.auStack_78[2] = 1;
  _frm.auStack_78[3] = 1;
  _frm.auStack_78[4] = 1;
  _frm.auStack_78[5] = 0xff;
  _frm.auStack_78[6] = 1;
  _frm.auStack_78[7] = 1;
  _frm.auStack_78[8] = 1;
  _frm.auStack_78[9] = 1;
  _frm.auStack_78[10] = 0xff;
  _frm.auStack_78[11] = 1;
  _frm.auStack_78[12] = 1;
  _frm.auStack_78[13] = 1;
  _frm.auStack_78[14] = 1;
  _frm.auStack_78[15] = 0xff;
  uVar2 = *(uint *)(param_1[0x11] * 4 + 0x105d6f90/*ROM*/);
  iVar3 = param_1[0x17];
  iVar4 = param_1[0x18];
  iVar7 = read_byte_at_offset_0x58_1051ff76((uint32_t)param_1);
  if (iVar7 != 0) {
    trigger_sr_cal_transfer_104867c0((int)param_1);
    puVar8 = (uint *)(param_1 + 0x13);
    *puVar8 = (param_1[0x1c] & 0xfU) << 0xc | (param_1[0x1b] & 0xffU) << 8 |
              (param_1[0x1a] & 0xfffU) << 4 | param_1[0x19] & 0xffffU;
    *(uint16_t *)(param_1 + 0x14) = 1;
    pbVar13 = (byte *)(param_1 + 0x21);
    param_1[0x15] = (int)pbVar13;
    if (uVar2 == 6) {
      call_subroutine_and_flag_on_error(*param_1,puVar8,1);
      param_1[0x1e] = (int)(uint)*pbVar13 >> 4;
      param_1[0x1d] = *pbVar13 & 0xf;
    }
    else if (uVar2 == 7) {
      *pbVar13 = (byte)(param_1[0x1e] << 4) | (byte)param_1[0x1d];
      call_subroutine_and_set_flag(*param_1,puVar8,1);
    }
  }
  uVar14 = 0;
  iVar7 = 0;
  do {
    uVar9 = *(uint *)(iVar7 + 0x105d6f90/*ROM*/);
    *(uint16_t *)(puVar16 + 2) = 7;
    *(uint16_t *)(puVar16 + 6) = 0xff;
    puVar16[0xb] = 0;
    build_and_dispatch_draw_params((int)param_1,(uint32_t)(uVar9 & 0xffff),(uint32_t)(0),(byte *)(0x105d6fe8/*ROM*/),(uint16_t)(*(uint16_t *)(puVar16 + 2)), (uint16_t)(*(uint16_t *)(puVar16 + 6)),(char)(puVar16[0xb]));
    uVar14 = uVar14 + 1;
    iVar7 = iVar7 + 4;
  } while (uVar14 < 5);
  *(uint16_t *)(puVar16 + 2) = 7;
  *(uint16_t *)(puVar16 + 6) = 0xff;
  puVar16[0xb] = 0;
  build_and_dispatch_draw_params((int)param_1,(uint32_t)(uVar2 & 0xffff),(uint32_t)(0),(byte *)(0x105d6fec/*ROM*/),(uint16_t)(*(uint16_t *)(puVar16 + 2)), (uint16_t)(*(uint16_t *)(puVar16 + 6)),(char)(puVar16[0xb]));
  *(uint16_t *)(puVar16 + 2) = 7;
  *(uint16_t *)(puVar16 + 6) = 0xff;
  puVar16[0xb] = 0;
  build_and_dispatch_draw_params((int)param_1,(uint32_t)(3),(uint32_t)(0x12),(byte *)(0x105d6ff0/*ROM*/),(uint16_t)(*(uint16_t *)(puVar16 + 2)), (uint16_t)(*(uint16_t *)(puVar16 + 6)),(char)(puVar16[0xb]));
  *(uint16_t *)(puVar16 + 2) = 7;
  *(uint16_t *)(puVar16 + 6) = 0xff;
  puVar16[0xb] = 0;
  build_and_dispatch_draw_params((int)param_1,(uint32_t)(3),(uint32_t)(0x15U - iVar3 & 0xffff),(byte *)(0x105d6ff8/*ROM*/),(uint16_t)(*(uint16_t *)(puVar16 + 2)), (uint16_t)(*(uint16_t *)(puVar16 + 6)),(char)(puVar16[0xb]));
  *(uint16_t *)(puVar16 + 2) = 7;
  *(uint16_t *)(puVar16 + 6) = 0xff;
  puVar16[0xb] = 0;
  build_and_dispatch_draw_params((int)param_1,(uint32_t)(5),(uint32_t)(0x12),(byte *)(0x105d6ffc/*ROM*/),(uint16_t)(*(uint16_t *)(puVar16 + 2)), (uint16_t)(*(uint16_t *)(puVar16 + 6)),(char)(puVar16[0xb]));
  *(uint16_t *)(puVar16 + 2) = 7;
  *(uint16_t *)(puVar16 + 6) = 0xff;
  puVar16[0xb] = 0;
  build_and_dispatch_draw_params((int)param_1,(uint32_t)(5),(uint32_t)(0x13U - iVar4 & 0xffff),(byte *)(0x105d7000/*ROM*/),(uint16_t)(*(uint16_t *)(puVar16 + 2)), (uint16_t)(*(uint16_t *)(puVar16 + 6)),(char)(puVar16[0xb]));
  *(uint16_t *)(puVar16 + 2) = 0;
  pvVar11 = (void *)0x105d7004/*ROM*/;
  *(uint16_t *)(puVar16 + 6) = 0xff;
  puVar16[0xb] = 0;
  pvVar10 = (void *)0x3;
  build_and_dispatch_draw_params((int)param_1,(uint32_t)(1),(uint32_t)(3),(byte *)(0x105d7004/*ROM*/),(uint16_t)(*(uint16_t *)(puVar16 + 2)),(uint16_t)(*(uint16_t *)(puVar16 + 6)),(char)(puVar16[0xb]));
  format_string_to_buffer_10545140(_frm.auStack_58,(char *)0x105d7018/*ROM*/,pvVar10,pvVar11);
  iVar7 = uVar2 * 2;
  puVar5 = (uint8_t *)(iVar7 + 0x105b2dc8/*ROM*/);
  uVar1 = *(uint16_t *)(DAT_105b2df0/*ROM*/ + iVar7);
  *(uint16_t *)(puVar16 + 2) = 7;
  *(uint16_t *)(puVar16 + 6) = uVar1;
  puVar16[0xb] = 0;
  puVar12 = _frm.auStack_58;
  build_and_dispatch_draw_params((int)param_1,2,2,_frm.auStack_58,*(uint16_t *)(puVar16 + 2),*(uint16_t *)(puVar16 + 6) ,puVar16[0xb]);
  format_string_to_buffer_10545140(_frm.auStack_58,(char *)0x105d7020/*ROM*/,(void *)param_1[0x1c],puVar12);
  puVar12 = _frm.auStack_58;
  if (uVar2 == 2) {
    iVar15 = -0x58;
    puVar6 = ((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0xc0)) + 0x0) + iVar3 * 2;
  }
  else {
    iVar15 = 0x28;
    puVar6 = puVar5;
  }
  uVar1 = *(uint16_t *)(puVar6 + iVar15);
  *(uint16_t *)(puVar16 + 2) = 7;
  *(uint16_t *)(puVar16 + 6) = uVar1;
  puVar16[0xb] = 0;
  build_and_dispatch_draw_params((int)param_1,2,0x12,puVar12,*(uint16_t *)(puVar16 + 2),*(uint16_t *)(puVar16 + 6) ,puVar16[0xb]);
  format_string_to_buffer_10545140(_frm.auStack_58,(char *)0x105d7028/*ROM*/,(void *)param_1[0x1b],puVar12);
  puVar12 = _frm.auStack_58;
  if (uVar2 == 2) {
    iVar15 = -0x60;
    puVar6 = ((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0xc0)) + 0x0) + iVar3 * 2;
  }
  else {
    iVar15 = 0x28;
    puVar6 = puVar5;
  }
  uVar1 = *(uint16_t *)(puVar6 + iVar15);
  *(uint16_t *)(puVar16 + 2) = 7;
  *(uint16_t *)(puVar16 + 6) = uVar1;
  puVar16[0xb] = 0;
  build_and_dispatch_draw_params((int)param_1,2,0x13,puVar12,*(uint16_t *)(puVar16 + 2),*(uint16_t *)(puVar16 + 6) ,puVar16[0xb]);
  format_string_to_buffer_10545140(_frm.auStack_58,(char *)0x105d7030/*ROM*/,(void *)param_1[0x1a],puVar12);
  puVar12 = _frm.auStack_58;
  if (uVar2 == 2) {
    iVar15 = -0x68;
    puVar6 = ((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0xc0)) + 0x0) + iVar3 * 2;
  }
  else {
    iVar15 = 0x28;
    puVar6 = puVar5;
  }
  uVar1 = *(uint16_t *)(puVar6 + iVar15);
  *(uint16_t *)(puVar16 + 2) = 7;
  *(uint16_t *)(puVar16 + 6) = uVar1;
  puVar16[0xb] = 0;
  build_and_dispatch_draw_params((int)param_1,2,0x14,puVar12,*(uint16_t *)(puVar16 + 2),*(uint16_t *)(puVar16 + 6) ,puVar16[0xb]);
  format_string_to_buffer_10545140(_frm.auStack_58,(char *)0x105d7038/*ROM*/,(void *)param_1[0x19],puVar12);
  puVar12 = _frm.auStack_58;
  if (uVar2 == 2) {
    iVar15 = -0x70;
    puVar6 = ((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0xc0)) + 0x0) + iVar3 * 2;
  }
  else {
    iVar15 = 0x28;
    puVar6 = puVar5;
  }
  uVar1 = *(uint16_t *)(puVar6 + iVar15);
  *(uint16_t *)(puVar16 + 2) = 7;
  *(uint16_t *)(puVar16 + 6) = uVar1;
  puVar16[0xb] = 0;
  pvVar10 = (void *)0x15;
  build_and_dispatch_draw_params((int)param_1,2,0x15,puVar12,*(uint16_t *)(puVar16 + 2),*(uint16_t *)(puVar16 + 6) ,puVar16[0xb]);
  format_string_to_buffer_10545140(_frm.auStack_58,(char *)0x105d7040/*ROM*/,pvVar10,puVar12);
  uVar1 = *(uint16_t *)(DAT_105b2e18/*ROM*/ + iVar7);
  *(uint16_t *)(puVar16 + 2) = 7;
  *(uint16_t *)(puVar16 + 6) = uVar1;
  puVar16[0xb] = 0;
  puVar12 = _frm.auStack_58;
  build_and_dispatch_draw_params((int)param_1,4,2,_frm.auStack_58,*(uint16_t *)(puVar16 + 2),*(uint16_t *)(puVar16 + 6) ,puVar16[0xb]);
  format_string_to_buffer_10545140(_frm.auStack_58,(char *)0x105d7048/*ROM*/,(void *)param_1[0x1e],puVar12);
  puVar12 = _frm.auStack_58;
  if (uVar2 == 4) {
    iVar3 = -0x68;
    puVar6 = ((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0xc0)) + 0x0) + iVar4 * 2;
  }
  else {
    iVar3 = 0x50;
    puVar6 = puVar5;
  }
  uVar1 = *(uint16_t *)(puVar6 + iVar3);
  *(uint16_t *)(puVar16 + 2) = 7;
  *(uint16_t *)(puVar16 + 6) = uVar1;
  puVar16[0xb] = 0;
  build_and_dispatch_draw_params((int)param_1,4,0x12,puVar12,*(uint16_t *)(puVar16 + 2),*(uint16_t *)(puVar16 + 6) ,puVar16[0xb]);
  format_string_to_buffer_10545140(_frm.auStack_58,(char *)0x105d7050/*ROM*/,(void *)param_1[0x1d],puVar12);
  if (uVar2 == 4) {
    puVar5 = ((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0xc0)) + 0x0) + iVar4 * 2;
    iVar3 = -0x70;
  }
  else {
    iVar3 = 0x50;
  }
  uVar1 = *(uint16_t *)(puVar5 + iVar3);
  *(uint16_t *)(puVar16 + 2) = 7;
  *(uint16_t *)(puVar16 + 6) = uVar1;
  puVar16[0xb] = 0;
  build_and_dispatch_draw_params((int)param_1,4,0x13,_frm.auStack_58,*(uint16_t *)(puVar16 + 2), *(uint16_t *)(puVar16 + 6),puVar16[0xb]);
  uVar1 = *(uint16_t *)(DAT_105b2e40/*ROM*/ + iVar7);
  *(uint16_t *)(puVar16 + 2) = 7;
  *(uint16_t *)(puVar16 + 6) = uVar1;
  puVar16[0xb] = 0;
  build_and_dispatch_draw_params((int)param_1,(uint32_t)(6),(uint32_t)(2),(byte *)(0x105d7058/*ROM*/),(uint16_t)(*(uint16_t *)(puVar16 + 2)),(uint16_t)(*(uint16_t *)(puVar16 + 6)),(char)(puVar16[0xb]));
  uVar1 = *(uint16_t *)(DAT_105b2e54/*ROM*/ + iVar7);
  *(uint16_t *)(puVar16 + 2) = 7;
  *(uint16_t *)(puVar16 + 6) = uVar1;
  puVar16[0xb] = 0;
  build_and_dispatch_draw_params((int)param_1,(uint32_t)(7),(uint32_t)(2),(byte *)(0x105d7060/*ROM*/),(uint16_t)(*(uint16_t *)(puVar16 + 2)),(uint16_t)(*(uint16_t *)(puVar16 + 6)),(char)(puVar16[0xb]));
  *(uint16_t *)(puVar16 + 2) = 7;
  *(uint16_t *)(puVar16 + 6) = 1;
  puVar16[0xb] = 0;
  build_and_dispatch_draw_params((int)param_1,(uint32_t)(8),(uint32_t)(2),(byte *)(0x105d7068/*ROM*/),(uint16_t)(*(uint16_t *)(puVar16 + 2)),(uint16_t)(*(uint16_t *)(puVar16 + 6)),(char)(puVar16[0xb]));
  *(uint16_t *)(puVar16 + 2) = 7;
  *(uint16_t *)(puVar16 + 6) = 0xff;
  puVar16[0xb] = 0;
  build_and_dispatch_draw_params((int)param_1,(uint32_t)(8),(uint32_t)(8),(byte *)(0x105d7070/*ROM*/),(uint16_t)(*(uint16_t *)(puVar16 + 2)),(uint16_t)(*(uint16_t *)(puVar16 + 6)),(char)(puVar16[0xb]));
  clear_flag_at_offset_0x58_1051ff7c(param_1);
  return param_1;
}
