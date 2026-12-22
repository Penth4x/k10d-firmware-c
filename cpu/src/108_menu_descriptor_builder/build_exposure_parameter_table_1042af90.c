/* @k10d build_exposure_parameter_table_1042af90 @ 0x1042af90
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Constructs a 22-entry parameter array from four camera subsystem objects and a context
 *   handle.
 * summary:
 *   The function instantiates four C++ objects (cls_105a6abc, cls_105a6cfc, cls_105a6d8c,
 *   cls_105a6ef4) using a pointer from param_1. It extracts scalar values and boolean flags
 *   from these objects via virtual calls (cpucom_ae_info_get_field,
 *   cpucom_ae_info_has_field, etc.) and passes them to helper functions
 *   (validate_and_lookup_pair, dispatch_rtos_call_with_conditional_args, etc.) to compute
 *   derived values. The results are stored sequentially in the array pointed to by param_2,
 *   with specific indices (3, 5, 7, 0xf, 0x11, 0x15) hardcoded to the value 10. The
 *   function returns the constant 0x16 (22), indicating the number of entries populated.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_exposure_table_helper.h"
#include "cpucom_strobe_info.h"
#include "cpucom_lens_info.h"
#include "cpucom_body_status.h"
#include "cpucom_ae_info.h"
#include "cpucom_status_channel.h"
#include "ev_display_mapping.h"

uint32_t build_exposure_parameter_table_1042af90(int param_1,uint *param_2)

{
  uint8_t uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint32_t uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  int iVar13;
  uint uVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  ushort uVar18;
  bool bVar19;
  bool bVar20;
  int *piVar21;
  uint8_t local_110 [20];
  cls_105a6abc acStack_ac [5];
  cls_105a6cfc acStack_98 [19];
  cls_105a6d8c acStack_4c [7];
  cls_105a6ef4 acStack_30 [8];
  ushort auStack_10[4];
  
  piVar21 = (int *)local_110;
  uVar8 = get_or_init_heap_block();
  cpucom_ae_info_new((CpucomAeInfo *)(acStack_ac));
  cpucom_status_get_pkt_c((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_ac);
  cpucom_lens_info_new((CpucomLensInfo *)(uintptr_t)(acStack_98));
  cpucom_status_get_pkt_fh((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_98);
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_4c));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_4c);
  cpucom_strobe_info_new((CpucomStrobeInfo *)(uintptr_t)(acStack_30));
  cpucom_status_get_pkt_gi((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_30);
  uVar9 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_4c), 3);
  uVar9 = uVar9 & 0xff;
  uVar10 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),5);
  uVar10 = uVar10 & 0xff;
  uVar11 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_4c), 0);
  if (((uVar11 & 0xff) == 0x10) || ((uVar11 & 0xff) == 0x11)) {
    *param_2 = 1;
    uVar11 = 0xb4;
  }
  else {
    auStack_10[2] = 0;
    auStack_10[3] = 0;
    uVar11 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),0);
    *piVar21 = (int)&auStack_10[2];
    piVar21[1] = (int)&auStack_10[3];
    piVar21[2] = (int)acStack_30;
    validate_and_lookup_pair(uVar8,uVar11 & 0xff,uVar9,uVar10,(uint16_t *)*piVar21,(uint16_t *)piVar21[1],
                 (int *)piVar21[2]);
    *param_2 = (uint)auStack_10[2];
    uVar11 = (uint)auStack_10[3];
  }
  param_2[1] = uVar11;
  uVar11 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),1);
  uVar12 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),0x10);
  iVar13 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),0x12);
  uVar14 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_98), 0x29);
  iVar15 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_98), 1);
  iVar16 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_98), 8);
  iVar17 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),0x13);
  uVar1 = (uint8_t)iVar13;
  *(uint8_t *)((int)piVar21 + 3) = uVar1;
  *(char *)((int)piVar21 + 7) = (char)uVar14;
  *(char *)((int)piVar21 + 0xb) = (char)iVar15;
  *(short *)((int)piVar21 + 0xe) = (short)iVar16;
  *(char *)((int)piVar21 + 0x13) = (char)iVar17;
  uVar11 = dispatch_rtos_call_with_conditional_args(uVar8,uVar11 & 0xff,uVar9,uVar12 & 0xff,*(byte *)((int)piVar21 + 3),
                        *(uint8_t *)((int)piVar21 + 7),*(uint8_t *)((int)piVar21 + 0xb),
                        *(uint16_t *)((int)piVar21 + 0xe),*(byte *)((int)piVar21 + 0x13));
  param_2[2] = uVar11;
  param_2[3] = 10;
  uVar11 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),3);
  uVar11 = lookup_two_byte_table_entry_1045a89c(uVar8,uVar9,uVar11 & 0xff);
  param_2[4] = uVar11;
  param_2[5] = 10;
  uVar11 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),4);
  uVar11 = ev_map_code_to_value(uVar8,uVar11 & 0xff);
  param_2[6] = uVar11;
  param_2[7] = 10;
  auStack_10[0] = 0;
  auStack_10[1] = 0;
  *piVar21 = (int)&auStack_10[0];
  piVar21[1] = (int)&auStack_10[1];
  piVar21[2] = (int)acStack_30;
  validate_and_lookup_pair(uVar8,uVar10,uVar9,uVar10,(uint16_t *)*piVar21,(uint16_t *)piVar21[1],
               (int *)piVar21[2]);
  param_2[8] = (uint)auStack_10[0];
  param_2[9] = (uint)auStack_10[1];
  uVar10 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_4c), 0x29);
  uVar11 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),2);
  iVar13 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_4c), 0);
  *(char *)((int)piVar21 + 3) = (char)iVar13;
  uVar18 = lookup_two_byte_table_entry_1045a6c0(uVar8,uVar11 & 0xff,uVar10 & 0xff,uVar9,*(char *)((int)piVar21 + 3));
  param_2[10] = (uint)uVar18;
  uVar10 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),8);
  param_2[0xb] = uVar10;
  bVar19 = cpucom_ae_info_has_field((CpucomAeInfo *)(acStack_ac),9);
  bVar20 = cpucom_ae_info_has_field((CpucomAeInfo *)(acStack_ac),10);
  uVar10 = 2;
  if (!bVar20) {
    uVar10 = 0;
  }
  bVar20 = cpucom_ae_info_has_field((CpucomAeInfo *)(acStack_ac),0xb);
  uVar11 = 4;
  if (!bVar20) {
    uVar11 = 0;
  }
  bVar20 = cpucom_ae_info_has_field((CpucomAeInfo *)(acStack_ac),0xc);
  uVar12 = 8;
  if (!bVar20) {
    uVar12 = 0;
  }
  bVar20 = cpucom_ae_info_has_field((CpucomAeInfo *)(acStack_ac),0xd);
  uVar2 = 0x10;
  if (!bVar20) {
    uVar2 = 0;
  }
  bVar20 = cpucom_ae_info_has_field((CpucomAeInfo *)(acStack_ac),0xe);
  uVar3 = 0x20;
  if (!bVar20) {
    uVar3 = 0;
  }
  bVar20 = cpucom_ae_info_has_field((CpucomAeInfo *)(acStack_ac),0xf);
  uVar4 = 0x40;
  if (!bVar20) {
    uVar4 = 0;
  }
  bVar20 = cpucom_ae_info_has_field((CpucomAeInfo *)(acStack_ac),0x10);
  uVar5 = 0x80;
  if (!bVar20) {
    uVar5 = 0;
  }
  bVar20 = cpucom_ae_info_has_field((CpucomAeInfo *)(acStack_ac),6);
  if (bVar20) {
    uVar6 = 0x100;
  }
  else {
    uVar6 = 0;
  }
  bVar20 = cpucom_ae_info_has_field((CpucomAeInfo *)(acStack_ac),7);
  if (bVar20) {
    uVar7 = 0x200;
  }
  else {
    uVar7 = 0;
  }
  param_2[0xc] = bVar19 | uVar10 | uVar11 | uVar12 | uVar2 | uVar3 | uVar4 | uVar5 | uVar6 | uVar7;
  uVar10 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),0x11);
  param_2[0xd] = uVar10;
  *(char *)((int)piVar21 + 3) = (char)iVar15;
  *(short *)((int)piVar21 + 6) = (short)iVar16;
  *(char *)((int)piVar21 + 0xb) = (char)iVar17;
  uVar10 = wrap_kernel_call_with_flag_override(uVar8,uVar1,uVar9,uVar14 & 0xff,*(char *)((int)piVar21 + 3),
                        *(short *)((int)piVar21 + 6),*(uint8_t *)((int)piVar21 + 0xb));
  param_2[0xe] = uVar10;
  param_2[0xf] = 10;
  cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),0x14);
  *(uint8_t *)((int)piVar21 + 3) = uVar1;
  uVar10 = forward_five_args_to_helper_1045a57a(uVar8,uVar10 & 0xff,uVar9,iVar17 & 0xff,(uint8_t)(uVar1));
  param_2[0x10] = uVar10;
  param_2[0x11] = 10;
  uVar10 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),0x15);
  param_2[0x12] = uVar10;
  param_2[0x13] = 0;
  uVar10 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_ac),0x16);
  uVar9 = lookup_two_byte_table_entry_1045a89c(uVar8,uVar9,uVar10 & 0xff);
  param_2[0x14] = uVar9;
  param_2[0x15] = 10;
  cpucom_strobe_info_delete((CpucomStrobeInfo *)(uintptr_t)(acStack_30), 2);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_4c), 2);
  cpucom_lens_info_delete((CpucomLensInfo *)(uintptr_t)(acStack_98), 2);
  cpucom_ae_info_delete((CpucomAeInfo *)(acStack_ac),2);
  return 0x16;
}
