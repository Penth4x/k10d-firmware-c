/* AeMeteringOps (9 flat C AE metering/exposure evaluation helpers) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "event_queue_mgr_285.h"
#include "param_event_handler_101.h"
#include "state_struct_utils_229.h"
#include "ae_metering_ops.h"
#include "runtime_lib_ops.h"

/* @k10d build_and_send_command_packet_104ca462 @ 0x104ca462
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 235_settings_menu (unit names are model-proposed)
 * @end */
#include "gui_size.h"
#include "sensor_pipe_cmd_ops.h"
#include "sensor_pipe_buf_ops.h"
#include "shooting_mode_ctx_ops.h"

uint32_t am_build_and_send_command_packet_104ca462(int param_1,int param_2,int param_3,int param_4)

{
  struct {
    uint32_t uStack_24;
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint32_t uStack_18;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint16_t uStack_c;
  
  uint8_t tail_[2];
} _cfg_24;
  byte bVar1;
  byte bVar2;
  uint32_t *puVar3;
  uint16_t uVar4;
  uint32_t uVar6;
  uint32_t uVar7;
  uint32_t uVar8;
  uint32_t uVar9;
  uint32_t *puVar10;
  uint16_t *puVar11_h;
  uint32_t auStack_78[1];
  struct {   /* stock frame layout: the callee reads past auStack_40 */
    uint32_t auStack_40[4];
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
  
  uint8_t tail_[2];
} _cfg_40;
  uint16_t uVar5;
  uint16_t extraout_r4;
  
  
  puVar11_h = (uint16_t *)auStack_78;
  uVar6 = gui_size_get_width((const GuiSize *)(const void *)(param_2 + 0x2c));
  uVar7 = gui_size_get_height((const GuiSize *)(const void *)(param_2 + 0x2c));
  puVar10 = (uint32_t *)(param_3 + 0x1c);
  puVar3 = (uint32_t *)(param_3 + 0x2c);
  uVar8 = gui_size_get_width((const GuiSize *)(const void *)puVar3);
  uVar9 = gui_size_get_height((const GuiSize *)(const void *)puVar3);
  extraout_r4 = (uint16_t)uVar9;
  _cfg_40.uStack_30 = 0;
  _cfg_40.uStack_2e = 0;
  _cfg_40.uStack_2c = 0;
  _cfg_40.uStack_2a = 0;
  _cfg_40.uStack_28 = 0;
  _cfg_40.auStack_40[0] = 1;
  _cfg_40.auStack_40[1] = 0;
  _cfg_40.auStack_40[2] = 0;
  _cfg_40.auStack_40[3] = 0;
  uVar4 = (uint16_t)uVar6;
  uVar5 = (uint16_t)uVar8;
  _cfg_24.uStack_14 = uVar5;
  _cfg_24.uStack_12 = extraout_r4;
  if (param_4 == 0) {
    *(uint16_t *)(param_1 + 0x1d8) = 0;
    *(uint16_t *)(param_1 + 0x1da) = uVar5;
    *(uint16_t *)(param_1 + 0x1dc) = 0;
    *(uint16_t *)(param_1 + 0x1de) = extraout_r4;
    _cfg_40.auStack_40[1] = *(uint32_t *)(param_2 + 0x20);
    _cfg_40.auStack_40[2] = *(uint32_t *)(param_2 + 0x24);
    _cfg_40.auStack_40[3] = *(uint32_t *)(param_2 + 0x28);
    _cfg_40.auStack_40[0] = *(uint32_t *)(param_2 + 0x1c);
    _cfg_40.uStack_2a = 0;
    _cfg_40.uStack_28 = 0;
    _cfg_24.uStack_20 = *(uint32_t *)(param_3 + 0x20);
    _cfg_24.uStack_1c = *(uint32_t *)(param_3 + 0x24);
    _cfg_24.uStack_18 = *(uint32_t *)(param_3 + 0x28);
    _cfg_24.uStack_24 = *puVar10;
    _cfg_24.uStack_e = 0;
    _cfg_24.uStack_c = 0;
    _cfg_40.uStack_30 = uVar4;
    _cfg_40.uStack_2e = (short)uVar7;
    _cfg_40.uStack_2c = uVar4;
  }
  else {
    *(uint16_t *)(param_1 + 0x1d8) = *(uint16_t *)(param_1 + 0x1d0);
    *(uint16_t *)(param_1 + 0x1da) = *(uint16_t *)(param_1 + 0x1d2);
    *(uint16_t *)(param_1 + 0x1dc) = *(uint16_t *)(param_1 + 0x1d4);
    *(uint16_t *)(param_1 + 0x1de) = *(uint16_t *)(param_1 + 0x1d6);
    bVar2 = DAT_105b94e1[0]/*ROM*/;
    bVar1 = DAT_105b94e0[0]/*ROM*/;
    _cfg_24.uStack_20 = *(uint32_t *)(param_3 + 0x20);
    _cfg_24.uStack_1c = *(uint32_t *)(param_3 + 0x24);
    _cfg_24.uStack_18 = *(uint32_t *)(param_3 + 0x28);
    _cfg_24.uStack_24 = *puVar10;
    _cfg_24.uStack_e = 0;
    _cfg_24.uStack_c = 0;
    uVar6 = *(uint32_t *)(param_1 + 0x4c);
    _cfg_24.uStack_10 = uVar5;
    puVar11_h[1] = (ushort)DAT_105b94e2[0]/*ROM*/;
    forward_event_with_payload(uVar6,&_cfg_24.uStack_24,(ushort)bVar1,(ushort)bVar2,puVar11_h[1]);
    _cfg_40.auStack_40[1] = *(uint32_t *)(param_2 + 0x20);
    _cfg_40.auStack_40[2] = *(uint32_t *)(param_2 + 0x24);
    _cfg_40.auStack_40[3] = *(uint32_t *)(param_2 + 0x28);
    _cfg_40.auStack_40[0] = *(uint32_t *)(param_2 + 0x1c);
    _cfg_40.uStack_2a = 0;
    _cfg_40.uStack_28 = 0;
    _cfg_24.uStack_20 = *(uint32_t *)(param_3 + 0x20);
    _cfg_24.uStack_1c = *(uint32_t *)(param_3 + 0x24);
    _cfg_24.uStack_18 = *(uint32_t *)(param_3 + 0x28);
    _cfg_24.uStack_24 = *puVar10;
    _cfg_40.uStack_30 = uVar4;
    _cfg_40.uStack_2e = (short)uVar7;
    _cfg_40.uStack_2c = uVar4;
    gui_size_get_width((const GuiSize *)(const void *)puVar3);
    _cfg_24.uStack_12 = *(uint16_t *)(param_1 + 0x1d6);
    _cfg_24.uStack_e = *(uint16_t *)(param_1 + 0x1d0);
    _cfg_24.uStack_c = *(uint16_t *)(param_1 + 0x1d4);
    _cfg_24.uStack_14 = *(uint16_t *)(param_1 + 0x1d2);
  }
  _cfg_24.uStack_10 = uVar5;
  uVar6 = register_two_pointers_with_flags(*(uint32_t *)(param_1 + 0x4c),&_cfg_40.auStack_40[0],&_cfg_24.uStack_24);
  return uVar6;
}

/* @k10d build_and_send_event_packet_104c9df2 @ 0x104c9df2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 235_settings_menu (unit names are model-proposed)
 * @end */
#include "gui_size.h"

int am_build_and_send_event_packet_104c9df2(int param_1,int param_2,uint32_t *param_3,uint32_t param_4,uint16_t param_5,
                uint32_t param_6,uint32_t param_7)

{
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint uVar4;
  uint uVar5;
  uint32_t uVar6;
  int iVar7;
  int iVar8;
  uint32_t *puVar9;
  /* stock frame offsets 0x58..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_58[7];
    uint8_t pad_0_[40];
    uint32_t auStack_14[2];
    uint32_t uStack_c;
  } frame_;
  puVar9 = (uint32_t *)frame_.auStack_58;
  uVar1 = *(uint32_t *)(param_2 + 0x20);
  uVar2 = *(uint32_t *)(param_2 + 0x24);
  uVar3 = *(uint32_t *)(param_2 + 0x28);
  uVar4 = gui_size_get_width((const GuiSize *)(const void *)(param_2 + 0x2c));
  uVar5 = gui_size_get_height((const GuiSize *)(const void *)(param_2 + 0x2c));
  gui_size_new((GuiSize *)(void *)frame_.auStack_14, uVar4 & 0xffff, uVar5 & 0xffff);
  iVar8 = *(int *)(param_2 + 0x1c);
  frame_.uStack_c = 0;
  uVar6 = *(uint32_t *)(param_1 + 0x4c);
  *puVar9 = (uintptr_t)(frame_.auStack_14);
  puVar9[1] = iVar8;
  puVar9[2] = param_4;
  *(uint16_t *)((int)puVar9 + 0xe) = param_5;
  puVar9[4] = param_6;
  puVar9[5] = param_7;
  puVar9[6] = (uintptr_t)(&frame_.uStack_c);
  iVar7 = build_and_send_event_packet_104c2d7c(uVar6,uVar1,uVar2,uVar3,(uint32_t *)*puVar9,puVar9[1],puVar9[2],
                       *(uint16_t *)((int)puVar9 + 0xe),puVar9[4],puVar9[5],
                       (uint32_t *)puVar9[6]);
  if (iVar7 != 0) {
    param_3[6] = frame_.uStack_c;
    uVar1 = gui_size_get_width((const GuiSize *)(const void *)frame_.auStack_14);
    *param_3 = uVar1;
    uVar1 = gui_size_get_height((const GuiSize *)(const void *)frame_.auStack_14);
    param_3[1] = uVar1;
    param_3[0xb] = param_4;
    param_3[4] = (uint)*(ushort *)(param_1 + 0x1da);
    param_3[5] = (uint)*(ushort *)(param_1 + 0x1de);
    param_3[2] = (uint)*(ushort *)(param_1 + 0x1d8);
    param_3[3] = (uint)*(ushort *)(param_1 + 0x1dc);
    param_3[7] = 1;
    if (iVar8 == 2) {
      param_3[8] = 2;
    }
    else if (iVar8 == 1) {
      param_3[8] = 1;
    }
    else {
      param_3[8] = 0xffffffff;
    }
    param_3[10] = 1;
    *(uint16_t *)(param_3 + 9) = 8;
  }
  gui_size_delete((GuiSize *)(void *)frame_.auStack_14, 2);
  return iVar7;
}

/* @k10d build_pair_comparison_record @ 0x104ca36e
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 235_settings_menu (unit names are model-proposed)
 * purpose:
 *   Copies fields from two source objects into a local struct and calls a helper to process
 *   them.
 * summary:
 *   The function reads four 32-bit fields (offsets 0x1c-0x28) from two source objects
 *   (param_2 and param_3) and two 16-bit values derived from calls to
 *   return_first_word_1045c514/read_struct_field_at_offset_4 on offset 0x2c of each source.
 *   It assembles these into a local stack structure, writes two 16-bit values to offsets
 *   0x1d0 and 0x1d2 of param_1, and passes pointers to the local data and param_1 fields to
 *   compute_centered_range_bounds. The specific camera subsystem is not identifiable from
 *   the available callee names.
 * @end */
#include "gui_size.h"

void am_build_pair_comparison_record(int param_1,void *param_2,int param_3)

{
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  int *piVar4;
  uint32_t auStack_68[1];
  struct {   /* stock frame layout: SP-0x44 .. SP-0x2a (0x1a bytes) */
    uint32_t auStack_44[4];
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
  
  uint8_t tail_[2];
} _cfg_44;
  struct {   /* stock frame layout: the callee reads past auStack_28 */
    uint32_t auStack_28[4];
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
  
  uint8_t tail_[5];
} _cfg_28;
  uint8_t uStack_9;
  uint16_t extraout_r4;
  
  piVar4 = (int *)auStack_68;
  uVar1 = gui_size_get_width((const GuiSize *)(const void *)((int)param_2 + 0x2c));
  uVar2 = gui_size_get_height((const GuiSize *)(const void *)((int)param_2 + 0x2c));
  uVar3 = gui_size_get_width((const GuiSize *)(const void *)(param_3 + 0x2c));
  extraout_r4 = (uint16_t)uVar3;
  uVar3 = gui_size_get_height((const GuiSize *)(const void *)(param_3 + 0x2c));
  _cfg_44.uStack_2e = 0;
  _cfg_44.uStack_2c = 0;
  _cfg_28.uStack_12 = 0;
  _cfg_28.uStack_10 = 0;
  _cfg_44.auStack_44[1] = *(uint32_t *)((int)param_2 + 0x20);
  _cfg_44.auStack_44[2] = *(uint32_t *)((int)param_2 + 0x24);
  _cfg_44.auStack_44[3] = *(uint32_t *)((int)param_2 + 0x28);
  _cfg_44.auStack_44[0] = *(uint32_t *)((int)param_2 + 0x1c);
  _cfg_44.uStack_34 = (uint16_t)uVar1;
  _cfg_44.uStack_32 = (uint16_t)uVar2;
  _cfg_28.auStack_28[1] = *(uint32_t *)(param_3 + 0x20);
  _cfg_28.auStack_28[2] = *(uint32_t *)(param_3 + 0x24);
  _cfg_28.auStack_28[3] = *(uint32_t *)(param_3 + 0x28);
  _cfg_28.auStack_28[0] = *(uint32_t *)(param_3 + 0x1c);
  *(uint16_t *)(param_1 + 0x1d0) = 0;
  *(uint16_t *)(param_1 + 0x1d2) = extraout_r4;
  _cfg_44.uStack_30 = _cfg_44.uStack_34;
  _cfg_28.uStack_18 = extraout_r4;
  _cfg_28.uStack_16 = (short)uVar3;
  _cfg_28.uStack_14 = extraout_r4;
  *piVar4 = param_1 + 0x1d6;
  compute_centered_range_bounds(&uStack_9,(int)&_cfg_44.auStack_44[0],(int)&_cfg_28.auStack_28[0],(short *)(param_1 + 0x1d4),(short *)*piVar4
              );
  return;
}

/* @k10d compute_orientation_adjustment @ 0x104c9b8c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 235_settings_menu (unit names are model-proposed)
 * purpose:
 *   Computes a rotation/flip adjustment code by comparing stored orientation values against
 *   a reference table.
 * summary:
 *   Reads two 16-bit values from an object (offsets 0xf0/0xf2) and a third value via
 *   return_first_word_1045c514/read_struct_field_at_offset_4. It queries
 *   read_struct_field_at_index_104c2890 for a mode (mapped to 0,1,2) and uses
 *   select_two_parameter_values_by_index to fetch three pairs of reference values. It
 *   compares the stored values against these references to determine a transformation code
 *   (0, 1, or 2), then calls lookup_table_entry and lookup_table_value_minus_offset to
 *   compute final parameters stored at offsets 0x104 and 0x108. The logic strongly suggests
 *   handling image orientation or sensor readout direction adjustments.
 * @end */
#include "gui_size.h"

void am_compute_orientation_adjustment(int param_1)

{
  struct {
    short sStack_14;
    short sStack_12;
    short sStack_10;
    short sStack_e;
    short sStack_c;
    short sStack_a;
  } _cfg_14;
  short sVar1;
  uint32_t uVar2;
  uint uVar3;
  int iVar4;
  void *pvVar5;
  int *piVar6;
  int iVar7;
  uVar2 = gui_size_get_width((const GuiSize *)(const void *)(*(int *)(param_1 + 0xe4) + 0x2c));
  *(short *)(param_1 + 0xf0) = (short)uVar2;
  iVar7 = 0;
  uVar3 = gui_size_get_height((const GuiSize *)(const void *)(*(int *)(param_1 + 0xe4) + 0x2c));
  *(short *)(param_1 + 0xf2) = (short)uVar3;
  *(uint32_t *)(param_1 + 0x104) = 0;
  *(uint *)(param_1 + 0x108) = (uint)*(ushort *)(param_1 + 0xf0) * (uVar3 & 0xffff);
  iVar4 = read_struct_field_at_index_104c2890(*(void **)(param_1 + 0xd8),5);
  if (iVar4 == 3) {
    iVar7 = 0;
  }
  else if (iVar4 == 2) {
    iVar7 = 1;
  }
  else if (iVar4 == 1) {
    iVar7 = 2;
  }
  pvVar5 = (void *)heap_alloc((void *)1);
  _cfg_14.sStack_14 = 0;
  _cfg_14.sStack_12 = 0;
  _cfg_14.sStack_10 = 0;
  _cfg_14.sStack_e = 0;
  _cfg_14.sStack_c = 0;
  _cfg_14.sStack_a = 0;
  select_two_parameter_values_by_index(pvVar5,0,&_cfg_14.sStack_14,&_cfg_14.sStack_12);
  select_two_parameter_values_by_index(pvVar5,1,&_cfg_14.sStack_10,&_cfg_14.sStack_e);
  select_two_parameter_values_by_index(pvVar5,2,&_cfg_14.sStack_c,&_cfg_14.sStack_a);
  if (pvVar5 != 0) {
    heap_free((void *)pvVar5);
  }
  sVar1 = *(short *)(param_1 + 0xf0);
  if (((sVar1 != _cfg_14.sStack_14) || (*(short *)(param_1 + 0xf2) != _cfg_14.sStack_12)) &&
     ((sVar1 != _cfg_14.sStack_12 || (*(short *)(param_1 + 0xf2) != _cfg_14.sStack_14)))) {
    if ((sVar1 == _cfg_14.sStack_10) && (*(short *)(param_1 + 0xf2) == _cfg_14.sStack_e)) {
      iVar4 = 1;
      goto LAB_104c9cd0;
    }
    if ((sVar1 == _cfg_14.sStack_e) && (*(short *)(param_1 + 0xf2) == _cfg_14.sStack_10)) {
      iVar4 = 1;
      goto LAB_104c9cd0;
    }
    if ((sVar1 == _cfg_14.sStack_c) && (*(short *)(param_1 + 0xf2) == _cfg_14.sStack_a)) {
      iVar4 = 2;
      goto LAB_104c9cd0;
    }
    if ((sVar1 == _cfg_14.sStack_a) && (iVar4 = 2, *(short *)(param_1 + 0xf2) == _cfg_14.sStack_c))
    goto LAB_104c9cd0;
  }
  iVar4 = 0;
LAB_104c9cd0:
  piVar6 = (int *)cls_1059e05c_new((cls_1059e05c *)0x0);
  uVar2 = lookup_table_entry(piVar6,iVar7,iVar4);
  *(uint32_t *)(param_1 + 0x104) = uVar2;
  iVar4 = lookup_table_value_minus_offset(piVar6,iVar7,iVar4);
  *(int *)(param_1 + 0x108) = iVar4;
  if (piVar6 != (int *)0x0) {
    (((vtbl_entry*)(*piVar6))[1].fn)((int)*(short *)(*piVar6 + 8) + (int)piVar6,3);
  }
  return;
}

/* @k10d evaluate_exposure_conditions @ 0x104c9896
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 235_settings_menu (unit names are model-proposed)
 * purpose:
 *   Evaluates exposure parameters and returns a status code (0, 1, or 3) based on metering
 *   and lens data.
 * summary:
 *   The function reads exposure-related fields from a context object (param_1), including
 *   values at offsets 0xbc, 0xcc, 0xd0, 0xd4, and 0x118. It branches based on the value at
 *   0xcc (checking for 5) to call either am_process_ae_metering_update or
 *   process_event_with_state_update. Subsequent logic involves checking values via
 *   aligned_pool_buf_alloc and updating status fields at 0x1d8-0x1de, likely
 *   representing EV or exposure compensation values. The final result is stored at 0x214
 *   and returned, with 3 indicating a specific condition (possibly under/over-exposure or
 *   error) and 0 indicating success/neutral.
 * @end */
#include "gui_size.h"
#include "aligned_pool_buf.h"

uint32_t am_evaluate_exposure_conditions(int param_1)

{
  uint32_t uVar1;
  uint32_t uVar2;
  uint uVar3;
  uint uVar4;
  uint8_t *puVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int *piVar10;
  /* stock frame offsets 0x30..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_30[3];
    uint8_t pad_0_[20];
    uint32_t auStack_10[2];
  } frame_;
  piVar10 = (int *)frame_.auStack_30;
  uVar3 = gui_size_get_width((const GuiSize *)(const void *)(*(int *)(param_1 + 0xe4) + 0x2c));
  uVar4 = gui_size_get_height((const GuiSize *)(const void *)(*(int *)(param_1 + 0xe4) + 0x2c));
  gui_size_new((GuiSize *)(void *)frame_.auStack_10, uVar3 & 0xffff, uVar4 & 0xffff);
  iVar6 = *(int *)(param_1 + 0xbc);
  if (*(int *)(param_1 + 0xcc) == 5) {
    iVar7 = *(int *)(param_1 + 0x118);
    iVar8 = *(int *)(param_1 + 0xd4);
    *piVar10 = *(uint32_t *)(param_1 + 0xd0);
    piVar10[1] = iVar8;
    iVar6 = am_process_ae_metering_update(param_1,frame_.auStack_10,iVar6,iVar7,*piVar10);
  }
  else {
    iVar7 = *(int *)(param_1 + 0x118);
    iVar8 = *(int *)(param_1 + 0xd0);
    iVar9 = *(int *)(param_1 + 0xd4);
    *piVar10 = *(int *)(param_1 + 0xcc);
    piVar10[1] = iVar8;
    piVar10[2] = iVar9;
    iVar6 = process_event_with_state_update(param_1,frame_.auStack_10,iVar6,iVar7,*piVar10,piVar10[1],piVar10[2]);
  }
  if (iVar6 == 0) {
    uVar1 = 3;
    if (*(char *)(param_1 + 0x219) == '\0') {
      uVar1 = 0;
    }
  }
  else {
    iVar6 = aligned_pool_buf_alloc((AlignedPoolBuf *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x124))),(int)(*(uint32_t *)(param_1 + 0x108)));
    if (iVar6 == 0) {
      if (*(int *)(param_1 + 0x108) == 0) {
        uVar1 = 0;
      }
      else {
        uVar1 = 3;
      }
    }
    else {
      *(uint16_t *)(param_1 + 0x1d8) = 0;
      uVar1 = gui_size_get_width((const GuiSize *)(const void *)frame_.auStack_10);
      *(short *)(param_1 + 0x1da) = (short)uVar1;
      *(uint16_t *)(param_1 + 0x1dc) = 0;
      uVar1 = gui_size_get_height((const GuiSize *)(const void *)frame_.auStack_10);
      *(short *)(param_1 + 0x1de) = (short)uVar1;
      iVar7 = *(int *)(param_1 + 0x118);
      uVar2 = *(uint32_t *)(param_1 + 0x104);
      uVar1 = *(uint32_t *)(param_1 + 0x108);
      *(uint16_t *)((int)piVar10 + 2) = 4;
      *(uint32_t *)((int)piVar10 + 4) = uVar2;
      *(uint32_t *)((int)piVar10 + 8) = uVar1;
      iVar6 = am_build_and_send_event_packet_104c9df2(param_1,iVar7,(uint32_t *)(param_1 + 0x198),iVar6,
                           *(uint16_t *)((int)piVar10 + 2),*(uint32_t *)((int)piVar10 + 4),
                           *(uint32_t *)((int)piVar10 + 8));
      if (iVar6 == 0) goto LAB_104c9b5a;
      gui_size_set((GuiSize *)(void *)frame_.auStack_10, *(uint16_t *)(param_1 + 0xec), *(uint16_t *)(param_1 + 0xee));
      puVar5 = *(uint8_t **)(param_1 + 0x118);
      iVar6 = *(int *)(param_1 + 0x110);
      *piVar10 = 1;
      iVar6 = am_process_two_point_pair(param_1,puVar5,frame_.auStack_10,iVar6,*piVar10);
      if (iVar6 == 0) goto code_r0x104c9b64;
      iVar6 = aligned_pool_buf_alloc((AlignedPoolBuf *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x120))),(int)(*(uint32_t *)(param_1 + 0x100)));
      if (iVar6 == 0) {
        if (*(int *)(param_1 + 0x100) == 0) {
          uVar1 = 0;
        }
        else {
          uVar1 = 3;
        }
      }
      else {
        iVar7 = *(int *)(param_1 + 0x110);
        uVar2 = *(uint32_t *)(param_1 + 0xfc);
        uVar1 = *(uint32_t *)(param_1 + 0x100);
        *(uint16_t *)((int)piVar10 + 2) = 0;
        *(uint32_t *)((int)piVar10 + 4) = uVar2;
        *(uint32_t *)((int)piVar10 + 8) = uVar1;
        iVar6 = am_build_and_send_event_packet_104c9df2(param_1,iVar7,(uint32_t *)(param_1 + 0x160),iVar6,
                             *(uint16_t *)((int)piVar10 + 2),*(uint32_t *)((int)piVar10 + 4),
                             *(uint32_t *)((int)piVar10 + 8));
        if (iVar6 != 0) {
          gui_size_set((GuiSize *)(void *)frame_.auStack_10, *(uint16_t *)(param_1 + 0xe8), *(uint16_t *)(param_1 + 0xea));
          iVar6 = compute_buffer_size_and_init(*(void **)(param_1 + 0x10c),frame_.auStack_10,1);
          if (iVar6 == 0) {
            if (*(int *)(*(int *)(param_1 + 0x10c) + 0x10) == 2) {
              uVar1 = 3;
            }
            else {
              uVar1 = 0;
            }
            goto LAB_104c992e;
          }
          iVar6 = am_build_and_send_command_packet_104ca462(param_1,*(int *)(param_1 + 0x110),*(int *)(param_1 + 0x10c),0);
          if (iVar6 != 0) {
            *(short *)(param_1 + 0x1d8) = (short)((int)(uint)*(ushort *)(param_1 + 0x1d0) >> 2);
            *(short *)(param_1 + 0x1da) = (short)((int)(uint)*(ushort *)(param_1 + 0x1d2) >> 2);
            *(short *)(param_1 + 0x1dc) = (short)((int)(uint)*(ushort *)(param_1 + 0x1d4) >> 2);
            *(short *)(param_1 + 0x1de) = (short)((int)(uint)*(ushort *)(param_1 + 0x1d6) >> 2);
            iVar6 = aligned_pool_buf_alloc((AlignedPoolBuf *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x11c))),(int)(*(uint32_t *)(param_1 + 0xf8)));
            if (iVar6 == 0) {
              if (*(int *)(param_1 + 0xf8) == 0) {
                uVar1 = 0;
              }
              else {
                uVar1 = 3;
              }
              goto LAB_104c992e;
            }
            iVar7 = *(int *)(param_1 + 0x10c);
            uVar2 = *(uint32_t *)(param_1 + 0xf4);
            uVar1 = *(uint32_t *)(param_1 + 0xf8);
            *(uint16_t *)((int)piVar10 + 2) = 0;
            *(uint32_t *)((int)piVar10 + 4) = uVar2;
            *(uint32_t *)((int)piVar10 + 8) = uVar1;
            iVar6 = am_build_and_send_event_packet_104c9df2(param_1,iVar7,(uint32_t *)(param_1 + 0x128),iVar6,
                                 *(uint16_t *)((int)piVar10 + 2),*(uint32_t *)((int)piVar10 + 4)
                                 ,*(uint32_t *)((int)piVar10 + 8));
            if (iVar6 != 0) {
              gui_size_delete((GuiSize *)(void *)frame_.auStack_10, 2);
              return 1;
            }
          }
        }
LAB_104c9b5a:
        uVar1 = 0;
      }
    }
  }
LAB_104c992e:
  *(uint32_t *)(param_1 + 0x214) = uVar1;
code_r0x104c9b64:
  gui_size_delete((GuiSize *)(void *)frame_.auStack_10, 2);
  return 0;
}

/* @k10d process_ae_metering_update @ 0x104c94dc
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 235_settings_menu (unit names are model-proposed)
 * purpose:
 *   Updates auto-exposure metering state by reading sensor values and computing exposure
 *   adjustments.
 * summary:
 *   The function copies state from param_3 to param_4 and calls
 *   compute_buffer_size_and_init to check a condition. If the check fails, it reads 16-bit
 *   values from two pointers (param_3+0x2c and param_4+0x2c) using
 *   return_first_word_1045c514/1045c51e, processes them through abs_uint32 and
 *   normalize_fixed_point_value_105448ac, and constructs a stack structure with computed
 *   ratios. It finally calls compute_six_fixed_point_values with these parameters and
 *   stores the result in param_4+0x210. The use of 16-bit sensor reads and ratio
 *   calculations suggests AE metering logic.
 * @end */
#include "gui_size.h"

/* WARNING: Type propagation algorithm not settling */

int am_process_ae_metering_update(int param_1,void *param_2,int param_3,int param_4,int param_5)

{
  struct {
    uint32_t uStack_58;
    uint32_t uStack_54;
    uint32_t uStack_50;
    uint32_t uStack_4c;
    uint16_t uStack_48;
    uint16_t uStack_46;
    uint16_t uStack_44;
    uint16_t uStack_42;
    uint16_t uStack_40;
    uint32_t uStack_3c;
    uint32_t uStack_38;
    uint32_t uStack_34;
    uint32_t uStack_30;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint uStack_20;
    uint auStack_1c[5];  /* +0x3c */
  } _cfg_58;
  int iVar1;
  uint32_t *puVar2;
  uint64_t d1, d2, d3, d4;
  uint uVar3;
  uint32_t uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint32_t *puVar9;
  uint8_t *puVar10;
  uint16_t *puVar10_h;
  uint32_t *puVar10_w;
  bool bVar11;
  uint64_t uVar12;
  uint64_t uVar13;
  uint32_t auStack_d4[10];
  uint uStack_9c;
  
  puVar10 = (uint8_t *)auStack_d4;
  
  puVar10_h = (uint16_t *)auStack_d4;
  
  puVar10_w = (uint32_t *)auStack_d4;
  copy_large_struct((uint32_t *)(param_4 + 0x34),(uint32_t *)(param_3 + 0x34));
  *(uint32_t *)(param_4 + 0x18) = *(uint32_t *)(param_3 + 0x18);
  *(uint8_t *)(param_1 + 0x219) = 0;
  iVar1 = compute_buffer_size_and_init((void *)param_4,param_2,1);
  if (iVar1 == 0) {
    if (*(int *)(param_4 + 0x10) == 2) {
      *(uint8_t *)(param_1 + 0x219) = 1;
    }
    *(uint8_t *)(param_4 + 0x210) = 0;
    iVar1 = 0;
  }
  else {
    uVar8 = *(uint *)(DAT_105b94ec/*ROM*/ + param_5 * 4);
    uStack_9c = *(uint *)(DAT_105b9530/*ROM*/ + param_5 * 4);
    if (*(char *)(param_1 + 0xe0) == '\0') {
      iVar1 = 5;
      bVar11 = false;
    }
    else {
      iVar1 = read_struct_field_at_index_104c2890((uint32_t *)(param_3 + 0x34),0);
      bVar11 = iVar1 == 1;
    }
    uVar3 = uVar8;
    if (((!bVar11) && (iVar1 != 3)) && ((iVar1 == 6 || (iVar1 == 8)))) {
      uVar3 = uStack_9c;
      uStack_9c = uVar8;
    }
    puVar2 = (uint32_t *)(param_3 + 0x2c);
    uVar8 = gui_size_get_width((const GuiSize *)(const void *)puVar2);
    uVar12 = rt_itod(uVar8 & 0xffff);
    uVar8 = gui_size_get_height((const GuiSize *)(const void *)puVar2);
    uVar13 = rt_itod(uVar8 & 0xffff);
    d1 = (uint64_t)multiply_two_floats((uint)((ulonglong)uVar12 >> 0x20),(uint)uVar12,0x408f4000,0);
    d2 = compute_lens_fw_crc32(uVar3);
    uVar12 = multiply_fixed_point_values_105445a2((uint)(d1 >> 32),(uint)d1,(uint)(d2 >> 32),(uint)d2);
    d3 = (uint64_t)multiply_two_floats((uint)((ulonglong)uVar13 >> 0x20),(uint)uVar13,0x408f4000,0);
    d4 = compute_lens_fw_crc32(uStack_9c);
    uVar13 = multiply_fixed_point_values_105445a2((uint)(d3 >> 32),(uint)d3,(uint)(d4 >> 32),(uint)d4);
    uVar8 = normalize_fixed_point_value_105448ac((uint)((ulonglong)uVar12 >> 0x20),(uint)uVar12);
    uVar3 = normalize_fixed_point_value_105448ac((uint)((ulonglong)uVar13 >> 0x20),(uint)uVar13);
    _cfg_58.uStack_48 = 0;
    _cfg_58.uStack_46 = 0;
    _cfg_58.uStack_44 = 0;
    _cfg_58.uStack_42 = 0;
    _cfg_58.uStack_40 = 0;
    _cfg_58.uStack_54 = *(uint32_t *)(param_3 + 0x20);
    _cfg_58.uStack_50 = *(uint32_t *)(param_3 + 0x24);
    _cfg_58.uStack_4c = *(uint32_t *)(param_3 + 0x28);
    _cfg_58.uStack_58 = *(uint32_t *)(param_3 + 0x1c);
    uVar4 = gui_size_get_width((const GuiSize *)(const void *)puVar2);
    _cfg_58.uStack_44 = (short)uVar4;
    uVar4 = gui_size_get_width((const GuiSize *)(const void *)puVar2);
    _cfg_58.uStack_48 = (short)uVar4;
    uVar4 = gui_size_get_height((const GuiSize *)(const void *)puVar2);
    _cfg_58.uStack_42 = 0;
    _cfg_58.uStack_40 = 0;
    _cfg_58.uStack_2c = 0;
    _cfg_58.uStack_2a = 0;
    _cfg_58.uStack_28 = 0;
    _cfg_58.uStack_26 = 0;
    _cfg_58.uStack_24 = 0;
    _cfg_58.uStack_38 = *(uint32_t *)(param_4 + 0x20);
    _cfg_58.uStack_34 = *(uint32_t *)(param_4 + 0x24);
    _cfg_58.uStack_30 = *(uint32_t *)(param_4 + 0x28);
    _cfg_58.uStack_3c = *(uint32_t *)(param_4 + 0x1c);
    puVar9 = (uint32_t *)(param_4 + 0x2c);
    _cfg_58.uStack_46 = (short)uVar4;
    uVar4 = gui_size_get_width((const GuiSize *)(const void *)puVar9);
    _cfg_58.uStack_28 = (short)uVar4;
    uVar4 = gui_size_get_width((const GuiSize *)(const void *)puVar9);
    _cfg_58.uStack_2c = (short)uVar4;
    uVar4 = gui_size_get_height((const GuiSize *)(const void *)puVar9);
    _cfg_58.uStack_26 = 0;
    _cfg_58.uStack_24 = 0;
    _cfg_58.uStack_2a = (short)uVar4;
    uVar5 = gui_size_get_width((const GuiSize *)(const void *)puVar9);
    uVar6 = gui_size_get_height((const GuiSize *)(const void *)puVar9);
    uVar7 = gui_size_get_width((const GuiSize *)(const void *)puVar2);
    _cfg_58.uStack_20 = (uVar7 & 0xffff) / 2;
    uVar7 = gui_size_get_height((const GuiSize *)(const void *)puVar2);
    _cfg_58.auStack_1c[1] = 0;
    _cfg_58.auStack_1c[2] = 0;
    _cfg_58.auStack_1c[3] = 0;
    _cfg_58.auStack_1c[4] = 0;
    _cfg_58.auStack_1c[0] = (uVar7 & 0xffff) / 2;
    uVar4 = *(uint32_t *)(param_1 + 0x4c);
    ((int16_t *)puVar10_h)[1] = (short)(((uVar3 & 0xfffe) << 8) / (uVar6 & 0xffff));
    *(uint **)(puVar10 + 4) = &_cfg_58.uStack_20;
    *(uint **)(puVar10 + 8) = _cfg_58.auStack_1c;
    *(uint **)(puVar10 + 0xc) = _cfg_58.auStack_1c + 1;
    *(uint **)(puVar10 + 0x10) = _cfg_58.auStack_1c + 2;
    *(uint **)(puVar10 + 0x14) = _cfg_58.auStack_1c + 3;
    *(uint **)(puVar10 + 0x18) = _cfg_58.auStack_1c + 4;
    puVar10_h[15] = (ushort)DAT_105b94e0[0]/*ROM*/;
    puVar10_h[17] = (ushort)DAT_105b94e1[0]/*ROM*/;
    puVar10_h[19] = (ushort)DAT_105b94e2[0]/*ROM*/;
    iVar1 = compute_six_fixed_point_values(uVar4,&_cfg_58.uStack_58,&_cfg_58.uStack_3c,
                         (short)(((uVar8 & 0xfffe) << 8) / (uVar5 & 0xffff)),
                         puVar10_h[1],((int * *)puVar10_w)[1],((int * *)puVar10_w)[2],
                         ((int * *)puVar10_w)[3],((int * *)puVar10_w)[4],
                         ((int * *)puVar10_w)[5],((int * *)puVar10_w)[6],
                         puVar10_h[15],puVar10_h[17],
                         puVar10_h[19]);
    *(bool *)(param_4 + 0x210) = iVar1 != 0;
  }
  return iVar1;
}

/* @k10d process_sensor_readout_request_104ca646 @ 0x104ca646
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 235_settings_menu (unit names are model-proposed)
 * @end */
#include "gui_size.h"
#include "playback_viewport.h"

int am_process_sensor_readout_request_104ca646(int param_1,void *param_2,int param_3,int param_4,int param_5)

{
  byte bVar1;
  byte bVar2;
  uint32_t *puVar3;
  uint32_t *puVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  uint32_t uVar9;
  uint32_t uVar10;
  uint32_t *puVar11;
  int iVar12;
  uint16_t *puVar13_h;
  uint32_t auStack_a8[1];
  struct {   /* stock frame layout: SP-0x58 .. SP-0x2e (0x2a bytes) */
    uint32_t uStack_58;  /* +0x00 */
    uint32_t auStack_54[7];  /* +0x04 */
    uint16_t uStack_38;  /* +0x20 */
    uint16_t uStack_36;  /* +0x22 */
    uint16_t uStack_34;  /* +0x24 */
    uint16_t uStack_32;  /* +0x26 */
    uint16_t uStack_30;  /* +0x28 */
  
  uint8_t tail_[16];
} _cfg_58;
  struct {   /* stock frame layout: SP-0x2c .. SP-0x8 (0x24 bytes; includes auStack_14 + local_10) */
    uint32_t auStack_2c[4];
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t auStack_14[2];
    uint8_t local_10[8];
  } _cfg_2c;
  
  
  puVar13_h = (uint16_t *)auStack_a8;
  copy_large_struct((uint32_t *)(param_4 + 0x34),(uint32_t *)(param_3 + 0x34));
  *(uint32_t *)(param_4 + 0x18) = *(uint32_t *)(param_3 + 0x18);
  *(uint8_t *)(param_1 + 0x219) = 0;
  playback_viewport_get_origin((void *)(uintptr_t)(_cfg_2c.local_10),(PlaybackViewport *)(uintptr_t)(param_2));
  iVar7 = 8;
  do {
    iVar12 = iVar7 + -4;
    *(uint32_t *)((int)_cfg_58.auStack_54 + iVar7) = *(uint32_t *)((int)_cfg_2c.auStack_14 + iVar7);
    iVar7 = iVar12;
  } while (iVar12 != 0);
  _cfg_58.auStack_54[3] = 1;
  _cfg_58.auStack_54[4] = 0;
  _cfg_58.auStack_54[5] = 0;
  _cfg_58.auStack_54[6] = 0;
  _cfg_58.uStack_38 = 0;
  _cfg_58.uStack_36 = 0;
  _cfg_58.uStack_34 = 0;
  _cfg_58.uStack_32 = 0;
  _cfg_58.uStack_30 = 0;
  _cfg_2c.auStack_2c[0] = 1;
  _cfg_2c.auStack_2c[1] = 0;
  _cfg_2c.auStack_2c[2] = 0;
  _cfg_2c.auStack_2c[3] = 0;
  _cfg_2c.uStack_1c = 0;
  _cfg_2c.uStack_1a = 0;
  _cfg_2c.uStack_18 = 0;
  _cfg_2c.uStack_16 = 0;
  _cfg_2c.auStack_14[0] = 0;
  playback_viewport_get_view_dim((void *)(uintptr_t)(&_cfg_58.uStack_58),(PlaybackViewport *)(uintptr_t)(param_2));
  uVar5 = gui_size_get_width((const GuiSize *)(const void *)&_cfg_58.uStack_58);
  gui_size_delete((GuiSize *)(void *)&_cfg_58.uStack_58, 2);
  playback_viewport_get_view_dim((void *)(uintptr_t)(&_cfg_58.uStack_58),(PlaybackViewport *)(uintptr_t)(param_2));
  uVar6 = gui_size_get_height((const GuiSize *)(const void *)&_cfg_58.uStack_58);
  gui_size_delete((GuiSize *)(void *)&_cfg_58.uStack_58, 2);
  puVar4 = _cfg_58.auStack_54 + 1;
  iVar7 = gui_size_get_width((const GuiSize *)(const void *)puVar4);
  iVar12 = gui_size_get_height((const GuiSize *)(const void *)puVar4);
  iVar8 = compute_buffer_size_and_init((void *)param_4,puVar4,2);
  if (iVar8 == 0) {
    if (*(int *)(param_4 + 0x10) == 2) {
      *(uint8_t *)(param_1 + 0x219) = 1;
    }
    *(uint8_t *)(param_4 + 0x210) = 0;
    gui_size_delete((GuiSize *)(void *)puVar4, 2);
    iVar7 = 0;
  }
  else {
    _cfg_2c.auStack_2c[1] = *(uint32_t *)(param_4 + 0x20);
    _cfg_2c.auStack_2c[2] = *(uint32_t *)(param_4 + 0x24);
    _cfg_2c.auStack_2c[3] = *(uint32_t *)(param_4 + 0x28);
    _cfg_2c.auStack_2c[0] = *(uint32_t *)(param_4 + 0x1c);
    puVar3 = (uint32_t *)(param_4 + 0x2c);
    uVar9 = gui_size_get_width((const GuiSize *)(const void *)puVar3);
    _cfg_2c.uStack_18 = (short)uVar9;
    uVar9 = gui_size_get_width((const GuiSize *)(const void *)puVar3);
    _cfg_2c.uStack_1c = (short)uVar9;
    uVar9 = gui_size_get_height((const GuiSize *)(const void *)puVar3);
    iVar8 = param_5 * 3;
    _cfg_2c.uStack_16 = 0;
    _cfg_2c.auStack_14[0] = 0;
    uVar10 = *(uint32_t *)(param_1 + 0x4c);
    bVar2 = DAT_105b94e1[iVar8];
    bVar1 = DAT_105b94e0[iVar8];
    _cfg_2c.uStack_1a = (short)uVar9;
    puVar13_h[1] = (ushort)(byte)DAT_105b94e2[iVar8];
    forward_event_with_payload(uVar10,&_cfg_2c.auStack_2c[0],(ushort)bVar1,(ushort)bVar2,puVar13_h[1]);
    _cfg_58.auStack_54[4] = *(uint32_t *)(param_3 + 0x20);
    _cfg_58.auStack_54[5] = *(uint32_t *)(param_3 + 0x24);
    _cfg_58.auStack_54[6] = *(uint32_t *)(param_3 + 0x28);
    _cfg_58.auStack_54[3] = *(uint32_t *)(param_3 + 0x1c);
    puVar11 = (uint32_t *)(param_3 + 0x2c);
    uVar9 = gui_size_get_width((const GuiSize *)(const void *)puVar11);
    _cfg_58.uStack_34 = (short)uVar9;
    uVar9 = gui_size_get_width((const GuiSize *)(const void *)puVar11);
    _cfg_58.uStack_38 = (short)uVar9;
    uVar9 = gui_size_get_height((const GuiSize *)(const void *)puVar11);
    _cfg_58.uStack_32 = 0;
    _cfg_58.uStack_30 = 0;
    _cfg_2c.auStack_2c[1] = *(uint32_t *)(param_4 + 0x20);
    _cfg_2c.auStack_2c[2] = *(uint32_t *)(param_4 + 0x24);
    _cfg_2c.auStack_2c[3] = *(uint32_t *)(param_4 + 0x28);
    _cfg_2c.auStack_2c[0] = *(uint32_t *)(param_4 + 0x1c);
    _cfg_58.uStack_36 = (short)uVar9;
    uVar9 = gui_size_get_width((const GuiSize *)(const void *)puVar3);
    _cfg_2c.uStack_1c = (uint16_t)uVar5;
    _cfg_2c.uStack_1a = (uint16_t)uVar6;
    _cfg_2c.uStack_16 = (uint16_t)(iVar7 - (uVar5 & 0xffff) >> 1);
    _cfg_2c.auStack_14[0] = (uint16_t)(iVar12 - (uVar6 & 0xffff) >> 1);
    _cfg_2c.uStack_18 = (short)uVar9;
    iVar7 = register_two_pointers_with_flags(*(uint32_t *)(param_1 + 0x4c),_cfg_58.auStack_54 + 3,&_cfg_2c.auStack_2c[0]);
    if (iVar7 == 0) {
      *(uint8_t *)(param_4 + 0x210) = 0;
    }
    else {
      *(uint8_t *)(param_4 + 0x210) = 1;
    }
    gui_size_delete((GuiSize *)(void *)puVar4, 2);
  }
  return iVar7;
}

/* @k10d process_two_point_pair @ 0x104c9f18
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 235_settings_menu (unit names are model-proposed)
 * purpose:
 *   Processes two coordinate pairs from input structures, performing validation and state
 *   updates based on comparison results.
 * summary:
 *   The function extracts 16-bit coordinate pairs from param_2 and param_3 using helper
 *   functions. It compares these pairs via test_two_mmio_writes and branches into two main
 *   paths: one involving a calculation via compute_buffer_size_and_init and another
 *   involving a complex state update via am_build_and_send_command_packet_104ca462. It manages
 *   a temporary object (cls_105b9458) and updates fields in param_1 (offsets 0x214, 0x219)
 *   based on the outcome.
 * @end */
#include "gui_size.h"

uint32_t am_process_two_point_pair(int param_1,uint8_t *param_2,uint32_t *param_3,int param_4,int param_5)

{
  uint32_t *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint32_t uVar8;
  uint32_t uVar9;
  int iVar10;
  int iVar11;
  void **ppuVar12;
  cls_105b9458 *pcStack_294;
  struct {   /* stock frame layout: SP-0x274 .. SP-0x40 (0x234 bytes) */
    cls_105b9458 cStack_274;  /* +0x00 */
    uint32_t auStack_60[2];  /* +0x214 */
    uint32_t auStack_58[2];  /* +0x21c */
    uint32_t auStack_50[4];  /* +0x224 */
  
  uint8_t tail_[16];
} _cfg_274;
  struct {   /* stock frame layout: the callee reads past auStack_40 */
    uint32_t auStack_40[4];
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint8_t pad_26[2];
    uint32_t auStack_24[4];
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint16_t uStack_c;
  
  uint8_t tail_[2];
} _cfg_40;
  
  cls_105b9458_new(&_cfg_274.cStack_274);
  puVar1 = (uint32_t *)(param_2 + 0x2c);
  uVar2 = gui_size_get_width((const GuiSize *)(const void *)puVar1);
  uVar3 = gui_size_get_height((const GuiSize *)(const void *)puVar1);
  uVar4 = gui_size_get_width((const GuiSize *)(const void *)param_3);
  uVar5 = gui_size_get_height((const GuiSize *)(const void *)param_3);
  uVar6 = rt_negate_signed_integer(uVar4 & 0xffff);
  uVar7 = rt_negate_signed_integer(uVar2 & 0xffff);
  uVar8 = compare_version_fields(uVar6,uVar7);
  uVar6 = rt_negate_signed_integer(uVar5 & 0xffff);
  uVar7 = rt_negate_signed_integer(uVar3 & 0xffff);
  uVar9 = compare_version_fields(uVar6,uVar7);
  iVar10 = test_two_mmio_writes(param_1,uVar8);
  iVar11 = test_two_mmio_writes(param_1,uVar9);
  if ((iVar10 == 0) || (pcStack_294 = (cls_105b9458 *)param_2, iVar11 == 0)) {
    gui_size_new((GuiSize *)(void *)_cfg_274.auStack_60, uVar2 & 0xffff, uVar3 & 0xffff);
    gui_size_new((GuiSize *)(void *)_cfg_274.auStack_58, uVar4 & 0xffff, uVar5 & 0xffff);
    compute_and_store_two_word_result((int)(_cfg_274.auStack_50), (uint32_t)(param_1), (uint32_t *)(_cfg_274.auStack_60), (uint32_t *)(_cfg_274.auStack_58));
    iVar10 = compute_buffer_size_and_init(&_cfg_274.cStack_274,_cfg_274.auStack_50,param_5);
    if (iVar10 == 0) {
      if (_cfg_274.cStack_274.field_0x10 == 2) {
        *(uint8_t *)(param_1 + 0x219) = 1;
      }
    }
    else {
      _cfg_40.uStack_30 = 0;
      _cfg_40.uStack_2e = 0;
      _cfg_40.uStack_2c = 0;
      _cfg_40.uStack_2a = 0;
      _cfg_40.uStack_28 = 0;
      _cfg_40.auStack_40[1] = *(uint32_t *)(param_2 + 0x20);
      _cfg_40.auStack_40[2] = *(uint32_t *)(param_2 + 0x24);
      _cfg_40.auStack_40[3] = *(uint32_t *)(param_2 + 0x28);
      _cfg_40.auStack_40[0] = *(uint32_t *)(param_2 + 0x1c);
      uVar8 = gui_size_get_width((const GuiSize *)(const void *)puVar1);
      _cfg_40.uStack_2c = (short)uVar8;
      uVar8 = gui_size_get_width((const GuiSize *)(const void *)puVar1);
      _cfg_40.uStack_30 = (short)uVar8;
      uVar8 = gui_size_get_height((const GuiSize *)(const void *)puVar1);
      _cfg_40.uStack_2a = 0;
      _cfg_40.uStack_28 = 0;
      _cfg_40.uStack_14 = 0;
      _cfg_40.uStack_12 = 0;
      _cfg_40.uStack_10 = 0;
      _cfg_40.uStack_e = 0;
      _cfg_40.uStack_c = 0;
      _cfg_40.auStack_24[1] = _cfg_274.cStack_274.field_0x20;
      _cfg_40.auStack_24[2] = _cfg_274.cStack_274.field_0x24;
      _cfg_40.auStack_24[3] = _cfg_274.cStack_274.field_0x28;
      _cfg_40.auStack_24[0] = _cfg_274.cStack_274.field_0x1c;
      ppuVar12 = (void **)&_cfg_274.cStack_274.field_0x2c;
      _cfg_40.uStack_2e = (short)uVar8;
      uVar8 = gui_size_get_width((const GuiSize *)(const void *)ppuVar12);
      _cfg_40.uStack_10 = (short)uVar8;
      uVar8 = gui_size_get_width((const GuiSize *)(const void *)ppuVar12);
      _cfg_40.uStack_14 = (short)uVar8;
      uVar8 = gui_size_get_height((const GuiSize *)(const void *)ppuVar12);
      _cfg_40.uStack_e = 0;
      _cfg_40.uStack_c = 0;
      _cfg_40.uStack_12 = (short)uVar8;
      iVar10 = register_two_pointers_with_flags(*(uint32_t *)(param_1 + 0x4c),&_cfg_40.auStack_40[0],&_cfg_40.auStack_24[0]);
      if (iVar10 != 0) {
        pcStack_294 = &_cfg_274.cStack_274;
        gui_size_delete((GuiSize *)(void *)_cfg_274.auStack_50, 2);
        gui_size_delete((GuiSize *)(void *)_cfg_274.auStack_58, 2);
        gui_size_delete((GuiSize *)(void *)_cfg_274.auStack_60, 2);
        goto code_r0x104ca2ce;
      }
      *(uint32_t *)(param_1 + 0x214) = 0;
    }
    gui_size_delete((GuiSize *)(void *)_cfg_274.auStack_50, 2);
    gui_size_delete((GuiSize *)(void *)_cfg_274.auStack_58, 2);
    gui_size_delete((GuiSize *)(void *)_cfg_274.auStack_60, 2);
  }
  else {
code_r0x104ca2ce:
    iVar10 = compute_buffer_size_and_init((void *)param_4,param_3,param_5);
    if (iVar10 == 0) {
      uVar8 = 3;
      if (*(int *)(param_4 + 0x10) != 2) {
        uVar8 = 0;
      }
      *(uint32_t *)(param_1 + 0x214) = uVar8;
    }
    else {
      am_build_pair_comparison_record(param_1,param_2,param_4);
      iVar10 = am_build_and_send_command_packet_104ca462(param_1,(int)pcStack_294,param_4,1);
      if (iVar10 != 0) {
        cls_105b9458_delete(&_cfg_274.cStack_274,2);
        return 1;
      }
      *(uint32_t *)(param_1 + 0x214) = 0;
    }
  }
  cls_105b9458_delete(&_cfg_274.cStack_274,2);
  return 0;
}

/* @k10d query_setting_status_code @ 0x104c9d20
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 235_settings_menu (unit names are model-proposed)
 * purpose:
 *   Queries a setting value via playback_catalog_query_state_and_flag and maps the result to a status
 *   code (0, 1, 4, or 5).
 * summary:
 *   If param_5 is zero, it refreshes the settings working copy and reads setting ID 0xc2.
 *   It then calls playback_catalog_query_state_and_flag with a computed offset
 *   (param_2+param_3+param_4) and two output variables. Based on the return value and
 *   output variables, it sets a status field at param_1+0x214 to 0, 4, or 5, and returns 0
 *   or 1. If param_5 is non-zero, it calls read_struct_field_at_index_104c2890 with a
 *   pointer from param_1+0xd8 and argument 6.
 * @end */
#include "playback_image_catalog.h"
#include "camera_settings_store.h"
#include "camera_settings_mgr.h"
#include "runtime_lib_ops.h"

uint32_t am_query_setting_status_code(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t *puVar3;
  uint8_t *puVar4;
  int iFlagSrc;
  /* stock frame offsets 0x24..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_24[4];
    uint8_t pad_0_[16];
    int iStack_10;
    uint8_t pad_1_[3];
    char cStack_9;
  } frame_;
  puVar4 = frame_.auStack_24;
  puVar3 = (uint32_t *)frame_.auStack_24;
  if (param_5 == 0) {
    iVar1 = camera_settings_mgr_get_instance();
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(iVar1 + 0x14)));
    iVar1 = camera_settings_mgr_get_instance();
    iFlagSrc = (int)setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(iVar1 + 0x14)),0xc2);
    puVar3 = (uint32_t *)puVar4;
  }
  else {
    iFlagSrc = read_struct_field_at_index_104c2890(*(void **)(param_1 + 0xd8),6);
    if (iFlagSrc == 1) {
      iFlagSrc = 0;
    }
    else if (iFlagSrc == 2) {
      iFlagSrc = 1;
    }
  }
  iVar1 = playback_catalog_query_media_slot5((PlaybackImageCatalog *)(uintptr_t)(*(int *)(param_1 + 0x48)),(uint32_t)(iFlagSrc != 0));
  frame_.iStack_10 = 0;
  frame_.cStack_9 = '\0';
  uVar2 = *(uint32_t *)(param_1 + 0x48);
  *puVar3 = 0;
  iVar1 = playback_catalog_query_state_and_flag((PlaybackImageCatalog *)(uintptr_t)(uVar2),&frame_.iStack_10,&frame_.cStack_9,iVar1 + param_4 + param_3 + param_2,*puVar4);
  if (iVar1 == 0) {
    *(uint32_t *)(param_1 + 0x214) = 0;
    uVar2 = 0;
  }
  else if (frame_.iStack_10 == 0) {
    uVar2 = 5;
    if (frame_.cStack_9 == '\0') {
      uVar2 = 4;
    }
    *(uint32_t *)(param_1 + 0x214) = uVar2;
    uVar2 = 0;
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}
