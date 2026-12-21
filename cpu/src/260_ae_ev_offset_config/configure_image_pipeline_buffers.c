/* @k10d configure_image_pipeline_buffers @ 0x104f51c6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 260_ae_ev_offset_config (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_heap_pool.h"
#include "rtos_msg_task.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void configure_image_pipeline_buffers(int param_1,uint32_t *param_2,int param_3)

{
  struct {
    uint8_t uStack_11;
    uint32_t uStack_10;
    ushort uStack_c;
    ushort uStack_a;
  } _cfg_11;
  uint16_t uVar1;
  uint16_t uVar2;
  ushort uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  void *pvVar10;
  void *pvVar11;
  void *pvVar12;
  void *pvVar13;
  void *pvVar14;
  uint32_t *puVar15;
  uint32_t uVar16;
  uint32_t uVar17;
  uint32_t uVar18;
  int iVar19;
  int iVar20;
  int iVar21;
  int iVar22;
  uint32_t *puVar23;
  uint8_t local_260 [36];
  uint16_t auStack_186[21];
  struct {   /* stock frame layout: SP-0x15c .. SP-0x142 (0x1a bytes) */
    uint32_t uStack_15c;  /* +0x00 */
    void *pvStack_158;  /* +0x04 */
    void *pvStack_154;  /* +0x08 */
    int iStack_150;  /* +0x0c */
    ushort uStack_14c;  /* +0x10 */
    ushort uStack_14a;  /* +0x12 */
    ushort uStack_148;  /* +0x14 */
    uint16_t uStack_146;  /* +0x16 */
    uint16_t uStack_144;  /* +0x18 */
  
  uint8_t tail_[4];
} _cfg_15c;
  struct {   /* stock frame layout: SP-0x140 .. SP-0x126 (0x1a bytes) */
    uint32_t uStack_140;  /* +0x00 */
    void *pvStack_13c;  /* +0x04 */
    void *pvStack_138;  /* +0x08 */
    int iStack_134;  /* +0x0c */
    ushort uStack_130;  /* +0x10 */
    ushort uStack_12e;  /* +0x12 */
    ushort uStack_12c;  /* +0x14 */
    uint16_t uStack_12a;  /* +0x16 */
    uint16_t uStack_128;  /* +0x18 */
  
  uint8_t tail_[4];
} _cfg_140;
  struct {   /* stock frame layout: the callee reads past iStack_124 */
    int iStack_124;
    uint32_t ** ppuStack_120;
    uint32_t uStack_11c;
    uint32_t uStack_118;
    void * puStack_114;
    uint32_t * puStack_110;
    uint32_t * puStack_10c;
    uint16_t uStack_108;  /* +0x1c */
    uint16_t uStack_106;  /* +0x1e */
    uint16_t uStack_104;  /* +0x20 */
    uint16_t uStack_102;  /* +0x22 */
    uint8_t uStack_100;  /* +0x24 */
    uint8_t uStack_ff;  /* +0x25 */
    uint8_t _pad_26[2];  /* +0x26 */
    uint32_t uStack_fc;  /* +0x28 */
    uint32_t uStack_f8;  /* +0x2c */
    uint32_t uStack_f4;  /* +0x30 */
    uint32_t uStack_f0;  /* +0x34 */
    uint32_t uStack_ec;  /* +0x38 */
    uint32_t uStack_e8;  /* +0x3c */
    uint16_t uStack_e4;  /* +0x40 */
    uint16_t uStack_e2;  /* +0x42 */
    uint16_t uStack_e0;  /* +0x44 */
  
  uint8_t tail_[4];
} _cfg_124;
  struct {   /* stock frame layout: SP-0xdc .. SP-0xce (0xe bytes) */
    uint32_t *puStack_dc;  /* +0x00 */
    uint32_t *puStack_d8;  /* +0x04 */
    uint16_t uStack_d4;  /* +0x08 */
    uint16_t uStack_d2;  /* +0x0a */
    uint16_t uStack_d0;  /* +0x0c */
  
  uint8_t tail_[8];
} _cfg_dc;
  struct {   /* stock frame layout: SP-0xcc .. SP-0x92 (0x3a bytes) */
    uint32_t auStack_cc[2];
    short sStack_c4;
    ushort uStack_c2;
    ushort uStack_c0;
    uint8_t pad_be[2];
    void * pvStack_bc;
    uint16_t uStack_b8;
    uint16_t uStack_b6;
    uint16_t uStack_b4;
    uint16_t uStack_b2;
    uint16_t uStack_b0;
    uint16_t uStack_ae;
    uint16_t uStack_ac;
    uint16_t uStack_aa;
    uint8_t uStack_a8;
    uint8_t uStack_a7;
    uint8_t pad_a6[2];
    void *pvStack_a4;
    uint8_t uStack_a0;
    uint8_t uStack_9f;
    uint8_t uStack_9e;
    uint8_t pad_9d[1];
    uint16_t uStack_9c;
    uint16_t uStack_9a;
    uint8_t uStack_98;
    uint8_t pad_97[1];
    uint16_t uStack_96;
    uint16_t uStack_94;
  
  uint8_t tail_[2];
} _cfg_cc;
  struct {   /* stock frame layout: SP-0x90 .. SP-0x56 (0x3a bytes) */
    uint32_t uStack_90;
    void * pvStack_8c;
    uint16_t uStack_88;
    uint16_t uStack_86;
    uint16_t uStack_84;
    uint8_t pad_82[2];
    void *pvStack_80;
    short sStack_7c;
    ushort uStack_7a;
    ushort uStack_78;
    uint16_t uStack_76;
    uint16_t uStack_74;
    uint16_t uStack_72;
    uint16_t uStack_70;
    uint16_t uStack_6e;
    uint8_t uStack_6c;
    uint8_t uStack_6b;
    uint8_t pad_6a[2];
    uint32_t uStack_68;
    uint8_t uStack_64;
    uint8_t uStack_63;
    uint8_t uStack_62;
    uint8_t pad_61[1];
    uint16_t uStack_60;
    uint16_t uStack_5e;
    uint8_t uStack_5c;
    uint8_t pad_5b[1];
    uint16_t uStack_5a;
    uint16_t uStack_58;
  
  uint8_t tail_[2];
} _cfg_90;
  struct {   /* stock frame layout: SP-0x54 .. SP-0x14 (0x40 bytes) */
    uint32_t uStack_54;
    ushort uStack_50;
    ushort uStack_4e;
    short sStack_4c;
    short sStack_4a;
    short sStack_48;
    uint8_t pad_46[2];
    int iStack_44;
    void *pvStack_40;
    void *pvStack_3c;
    uint32_t uStack_38;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint8_t uStack_1c;
    uint8_t uStack_1b;
    uint8_t pad_1a[2];
    uint32_t uStack_18;
  
  uint8_t tail_[3];
} _cfg_54;
  puVar23 = (uint32_t *)local_260;
  if (*(ushort *)(param_2 + 4) < 0x401) {
    allocate_and_configure_image_buffers(param_1,param_2,param_3);
    return;
  }
  pvVar13 = (void *)((uint)*(ushort *)(param_2 + 5) * (uint)*(ushort *)((int)param_2 + 0x12));
  pvVar10 = (void *)get_system_heap();
  pvVar10 = (void *)mempool_get_block((RtosHeapPool *)pvVar10,pvVar13,0);
  pvVar11 = (void *)get_system_heap();
  pvVar11 = (void *)mempool_get_block((RtosHeapPool *)pvVar11,pvVar13,0);
  pvVar12 = (void *)get_system_heap();
  pvVar13 = (void *)mempool_get_block((RtosHeapPool *)pvVar12,pvVar13,0);
  if (pvVar10 == 0) {
LAB_104f5298:
    if (pvVar11 != 0) {
      pvVar10 = (void *)get_system_heap();
      mempool_release_block((RtosHeapPool *)pvVar10,pvVar11);
    }
    if (pvVar13 != 0) {
      pvVar10 = (void *)get_system_heap();
      mempool_release_block((RtosHeapPool *)pvVar10,pvVar13);
    }
    return;
  }
  if ((pvVar11 == 0) || (pvVar13 == 0)) {
    pvVar12 = (void *)get_system_heap();
    mempool_release_block((RtosHeapPool *)pvVar12,pvVar10);
    goto LAB_104f5298;
  }
  uVar16 = param_2[1];
  uVar17 = param_2[2];
  uVar18 = param_2[3];
  uVar1 = *(uint16_t *)(param_2 + 4);
  uVar2 = *(uint16_t *)((int)param_2 + 0x12);
  *puVar23 = (uintptr_t)(pvVar10);
  puVar23[1] = (uintptr_t)(pvVar11);
  puVar23[2] = (uintptr_t)(pvVar13);
  *(uint16_t *)((int)puVar23 + 0xe) = uVar1;
  *(uint16_t *)((int)puVar23 + 0x12) = uVar2;
  puVar23[5] = 0;
  puVar23[6] = 0;
  puVar23[7] = 0;
  init_event_queue_struct_104f84b4(param_1,uVar16,uVar17,uVar18,*puVar23,puVar23[1],puVar23[2],
               *(ushort *)((int)puVar23 + 0xe),*(uint16_t *)((int)puVar23 + 0x12),puVar23[5],
               puVar23[6],puVar23[7]);
  auStack_186[0] = 0x4c;
  auStack_186[1] = 0x96;
  auStack_186[2] = 0x1e;
  auStack_186[3] = 0;
  auStack_186[4] = 0xffd5;
  auStack_186[5] = 0xffab;
  auStack_186[6] = 0x80;
  auStack_186[7] = 0x100;
  auStack_186[8] = 0x80;
  auStack_186[9] = 0xff95;
  auStack_186[10] = 0xffeb;
  auStack_186[11] = 0x100;
  if (param_3 != 0) {
    if (param_3 == 1) {
      auStack_186[4] = 0xffd7;
      auStack_186[5] = 0xffae;
      auStack_186[6] = 0x7c;
      auStack_186[8] = 0x7c;
      auStack_186[9] = 0xff99;
      auStack_186[10] = 0xffec;
    }
    else if (param_3 == 2) {
      auStack_186[4] = 0xffd8;
      auStack_186[5] = 0xffb1;
      auStack_186[6] = 0x78;
      auStack_186[8] = 0x78;
      auStack_186[9] = 0xff9c;
      auStack_186[10] = 0xffed;
    }
  }
  uVar17 = param_2[2];
  uVar16 = param_2[3];
  uVar1 = *(uint16_t *)(param_2 + 4);
  uVar2 = *(uint16_t *)((int)param_2 + 0x12);
  *puVar23 = param_2[1];
  puVar23[1] = uVar17;
  puVar23[2] = uVar16;
  *(uint16_t *)((int)puVar23 + 0xe) = uVar1;
  *(uint16_t *)((int)puVar23 + 0x12) = uVar2;
  puVar23[5] = 0;
  puVar23[6] = 0;
  puVar23[7] = 0;
  puVar23[8] = (uintptr_t)(&auStack_186[0]);
  init_event_queue_struct_104f8648(param_1,pvVar10,pvVar11,pvVar13,*puVar23,puVar23[1],puVar23[2],
               *(ushort *)((int)puVar23 + 0xe),*(uint16_t *)((int)puVar23 + 0x12),puVar23[5],
               puVar23[6],puVar23[7],(uint16_t *)puVar23[8]);
  pvVar12 = (void *)get_system_heap();
  mempool_release_block((RtosHeapPool *)pvVar12,pvVar10);
  pvVar10 = (void *)get_system_heap();
  mempool_release_block((RtosHeapPool *)pvVar10,pvVar11);
  pvVar10 = (void *)get_system_heap();
  mempool_release_block((RtosHeapPool *)pvVar10,pvVar13);
  _cfg_15c.uStack_15c = 1;
  _cfg_15c.pvStack_158 = (void *)0x0;
  _cfg_15c.pvStack_154 = (void *)0x0;
  _cfg_15c.iStack_150 = 0;
  _cfg_15c.uStack_14c = 0;
  _cfg_15c.uStack_14a = 0;
  _cfg_15c.uStack_148 = 0;
  _cfg_15c.uStack_146 = 0;
  _cfg_15c.uStack_144 = 0;
  _cfg_140.uStack_140 = 1;
  _cfg_140.pvStack_13c = (void *)0x0;
  _cfg_140.pvStack_138 = (void *)0x0;
  _cfg_140.iStack_134 = 0;
  _cfg_140.uStack_130 = 0;
  _cfg_140.uStack_12e = 0;
  _cfg_140.uStack_12c = 0;
  _cfg_140.uStack_12a = 0;
  _cfg_140.uStack_128 = 0;
  _cfg_124.puStack_114 = &DAT_1059e4d0/*ROM*/;
  _cfg_124.iStack_124 = 0;
  _cfg_124.ppuStack_120 = (uint32_t **)0x0;
  _cfg_124.uStack_11c = 0;
  _cfg_124.uStack_118 = 0;
  _cfg_124.puStack_110 = (uint32_t *)0x0;
  _cfg_124.puStack_10c = (uint32_t *)0x0;
  _cfg_124.uStack_104 = 0;
  _cfg_124.uStack_108 = 0x100;
  _cfg_124.uStack_102 = 0;
  _cfg_124.uStack_100 = 1;
  _cfg_124.uStack_ff = 0;
  _cfg_124.uStack_fc = 0;
  _cfg_124.uStack_f8 = 0;
  _cfg_124.uStack_f4 = 0;
  _cfg_124.uStack_f0 = 0;
  _cfg_124.uStack_ec = 0;
  _cfg_124.uStack_e8 = 0;
  _cfg_124.uStack_e4 = 0;
  _cfg_124.uStack_e2 = 0x80;
  _cfg_11.uStack_10 = 0;
  _cfg_11.uStack_c = 0;
  _cfg_11.uStack_a = 0;
  _cfg_124.uStack_106 = _cfg_124.uStack_108;
  _cfg_124.uStack_e0 = _cfg_124.uStack_e2;
  select_two_parameter_values_by_index(&_cfg_11.uStack_11,0,&_cfg_11.uStack_c,&_cfg_11.uStack_a);
  uVar6 = (uint)_cfg_11.uStack_c;
  uVar5 = (uint)_cfg_11.uStack_a;
  uVar3 = _cfg_11.uStack_c >> 8;
  iVar20 = (uint)uVar3 * 0x20;
  uVar4 = _cfg_11.uStack_a >> 8;
  iVar9 = (uint)uVar4 * 0x20;
  pvVar13 = (void *)get_system_heap();
  pvVar13 = (void *)mempool_get_block((RtosHeapPool *)pvVar13,(char *)((_cfg_11.uStack_c + 0x20) * (uint)_cfg_11.uStack_a * 2 + 0x80
                                                      ),0);
  pvVar10 = (void *)get_system_heap();
  pvVar10 = (void *)mempool_get_block((RtosHeapPool *)pvVar10,(char *)((_cfg_11.uStack_c + 0x20) * (uint)_cfg_11.uStack_a * 2 + 0x80
                                                      ),0);
  pvVar11 = (void *)get_system_heap();
  pvVar11 = (void *)mempool_get_block((RtosHeapPool *)pvVar11,(void *)(iVar20 * iVar9),0);
  pvVar12 = (void *)get_system_heap();
  pvVar12 = (void *)mempool_get_block((RtosHeapPool *)pvVar12,(void *)0x100,0);
  if (pvVar13 != 0) {
    if (((pvVar10 != 0) && (pvVar11 != 0)) && (pvVar12 != 0)) {
      iVar21 = (int)pvVar13 + 0x20;
      iVar8 = (_cfg_11.uStack_c + 0x20) * (uint)_cfg_11.uStack_a;
      iVar7 = iVar21 + iVar8;
      iVar22 = iVar8 / 2 + iVar7;
      _cfg_140.uStack_140 = 1;
      _cfg_140.uStack_130 = _cfg_11.uStack_c;
      _cfg_140.uStack_12e = _cfg_11.uStack_a;
      _cfg_140.uStack_12c = (ushort)(_cfg_11.uStack_c + 0x20);
      _cfg_140.uStack_12a = 0;
      _cfg_140.uStack_128 = 0;
      _cfg_dc.uStack_d4 = 0;
      _cfg_dc.uStack_d2 = 0x80;
      _cfg_124.uStack_11c = 0x900001;
      iVar8 = param_1 + 4;
      _cfg_124.uStack_118 = 0;
      puVar15 = (uint32_t *)(param_1 + 0x38);
      _cfg_140.pvStack_13c = (void *)iVar21;
      _cfg_140.pvStack_138 = (void *)iVar7;
      _cfg_140.iStack_134 = iVar22;
      _cfg_124.iStack_124 = iVar8;
      _cfg_124.ppuStack_120 = &_cfg_dc.puStack_dc;
      _cfg_dc.puStack_dc = param_2;
      _cfg_dc.puStack_d8 = &_cfg_140.uStack_140;
      _cfg_dc.uStack_d0 = _cfg_dc.uStack_d2;
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar15), 1);
      rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x34) + 8), &_cfg_124.iStack_124, 0x2);
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar15), 1, (uint32_t *)(void *)(&_cfg_11.uStack_10), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar15), 1);
      _cfg_cc.auStack_cc[0] = 0;
      _cfg_cc.uStack_a8 = 0;
      _cfg_cc.pvStack_a4 = (void *)0x0;
      _cfg_cc.uStack_a0 = 0;
      _cfg_cc.sStack_c4 = _cfg_11.uStack_c + 0x20;
      _cfg_cc.uStack_c2 = _cfg_11.uStack_c;
      _cfg_cc.uStack_c0 = _cfg_11.uStack_a;
      _cfg_cc.uStack_b2 = 0;
      _cfg_cc.uStack_b0 = 0;
      _cfg_90.uStack_88 = (uint16_t)iVar20;
      _cfg_90.uStack_84 = (uint16_t)iVar9;
      _cfg_cc.uStack_ae = 0;
      _cfg_cc.uStack_ac = 0;
      _cfg_cc.uStack_aa = 0;
      _cfg_cc.uStack_9e = 1;
      _cfg_cc.uStack_9c = 0;
      _cfg_cc.uStack_9a = 0;
      _cfg_cc.uStack_96 = 0x800;
      _cfg_cc.uStack_94 = 0x800;
      _cfg_cc.uStack_a7 = _cfg_cc.uStack_a8;
      if (param_3 == 2) {
        iVar9 = 0;
        iVar20 = 0x3f;
        iVar19 = 0;
        do {
          *(char *)(iVar9 + (int)pvVar12) =
               (char)(((uint)(iVar19 >> 7) >> 0x18) + iVar19 >> 8) + '\b';
          *(char *)(iVar9 + 1 + (int)pvVar12) =
               (char)(((uint)(iVar19 + 0xf0 >> 7) >> 0x18) + iVar19 + 0xf0 >> 8) + '\b';
          *(char *)(iVar9 + 2 + (int)pvVar12) =
               (char)(((uint)(iVar19 + 0x1e0 >> 7) >> 0x18) + iVar19 + 0x1e0 >> 8) + '\b';
          *(char *)((int)pvVar12 + iVar9 + 3) =
               (char)(((uint)(iVar19 + 0x2d0 >> 7) >> 0x18) + iVar19 + 0x2d0 >> 8) + '\b';
          iVar19 = iVar19 + 0x3c0;
          iVar20 = iVar20 + -1;
          iVar9 = iVar9 + 4;
        } while (-1 < iVar20);
        _cfg_cc.uStack_a7 = 1;
        _cfg_cc.pvStack_a4 = pvVar12;
      }
      (*(int *)&_cfg_cc.auStack_cc[1]) = iVar21;
      _cfg_cc.pvStack_bc = pvVar11;
      _cfg_cc.uStack_b8 = _cfg_90.uStack_88;
      _cfg_cc.uStack_b6 = _cfg_90.uStack_88;
      _cfg_cc.uStack_b4 = _cfg_90.uStack_84;
      _cfg_cc.uStack_9f = _cfg_cc.uStack_a0;
      _cfg_cc.uStack_98 = _cfg_cc.uStack_9e;
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar15), 1);
      build_sensor_readout_params((int)(*(uint32_t *)(param_1 + 0x28)),(int)(1),(void *)(iVar8),(int *)(&_cfg_cc.auStack_cc[0]));
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar15), 1, (uint32_t *)(void *)(&_cfg_11.uStack_10), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar15), 1);
      configure_timer_channel_state(*(uint32_t *)(param_1 + 0x28),1);
      auStack_186[12] = 0x1c;
      auStack_186[13] = 0x1c;
      auStack_186[14] = 0x1c;
      auStack_186[15] = 0x1c;
      auStack_186[16] = 0x20;
      auStack_186[17] = 0x1c;
      auStack_186[18] = auStack_186[17];
      auStack_186[19] = auStack_186[17];
      auStack_186[20] = auStack_186[17];
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      _cfg_90.uStack_90 = 0;
      _cfg_90.uStack_6c = 0;
      _cfg_90.uStack_6b = 0;
      _cfg_90.uStack_68 = 0;
      _cfg_90.uStack_64 = 0;
      _cfg_90.uStack_63 = 0;
      _cfg_90.uStack_60 = 0;
      _cfg_90.uStack_5e = 0;
      _cfg_90.uStack_76 = 0;
      _cfg_90.uStack_74 = 0;
      _cfg_90.uStack_7a = _cfg_11.uStack_c;
      _cfg_90.sStack_7c = _cfg_11.uStack_c + 0x20;
      _cfg_90.uStack_72 = (uint16_t)((uVar6 + (uint)uVar3 * -0x100 >> 6) << 5);
      _cfg_90.uStack_78 = _cfg_11.uStack_a;
      _cfg_90.uStack_70 = (uint16_t)((uVar5 + (uint)uVar4 * -0x100 >> 2) << 1);
      _cfg_90.uStack_62 = 1;
      _cfg_90.uStack_5c = 1;
      _cfg_90.uStack_6e = 0;
      _cfg_90.uStack_5a = 0x20;
      _cfg_90.pvStack_8c = pvVar11;
      _cfg_90.uStack_86 = _cfg_90.uStack_88;
      _cfg_90.pvStack_80 = pvVar10;
      _cfg_90.uStack_58 = _cfg_90.uStack_5a;
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar15), 1);
      build_sensor_readout_params((int)(*(uint32_t *)(param_1 + 0x28)),(int)(1),(void *)(iVar8),(int *)(&_cfg_90.uStack_90));
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar15), 1, (uint32_t *)(void *)(&_cfg_11.uStack_10), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar15), 1);
      configure_timer_channel_state(*(uint32_t *)(param_1 + 0x28),1);
      if (param_3 == 0) {
        _cfg_54.uStack_34 = 0x4c;
        _cfg_54.uStack_32 = 0x34;
      }
      else {
        _cfg_54.uStack_34 = 0x40;
        if (param_3 == 1) {
          _cfg_54.uStack_32 = 0x40;
        }
        else {
          _cfg_54.uStack_34 = 0x34;
          _cfg_54.uStack_32 = 0x4c;
        }
      }
      _cfg_54.uStack_1b = 1;
      _cfg_54.uStack_18 = 0;
      _cfg_54.uStack_30 = 0x80;
      _cfg_54.uStack_2e = 0x80;
      _cfg_54.uStack_2c = 0x80;
      _cfg_54.uStack_2a = 0x80;
      _cfg_54.uStack_28 = 0x80;
      _cfg_54.uStack_26 = 0x80;
      _cfg_54.uStack_24 = 0x80;
      _cfg_54.uStack_22 = 0x80;
      _cfg_54.uStack_4e = _cfg_11.uStack_a;
      _cfg_54.uStack_38 = 0;
      _cfg_54.uStack_50 = _cfg_11.uStack_c;
      _cfg_54.sStack_4c = _cfg_11.uStack_c + 0x20;
      _cfg_54.uStack_20 = 0;
      _cfg_54.uStack_1e = 0;
      _cfg_54.uStack_1c = 0;
      _cfg_54.uStack_54 = 2;
      puVar15 = (uint32_t *)(param_1 + 0x38);
      _cfg_54.sStack_4a = _cfg_54.sStack_4c;
      _cfg_54.sStack_48 = _cfg_54.sStack_4c;
      _cfg_54.iStack_44 = iVar21;
      _cfg_54.pvStack_40 = pvVar10;
      _cfg_54.pvStack_3c = pvVar13;
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar15), 1);
      iVar9 = param_1 + 4;
      imgp_c_program_and_start_104fe976((int)(*(uint32_t *)(param_1 + 0x24)),(void *)(iVar9),(int *)(&_cfg_54.uStack_54));
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar15), 1, (uint32_t *)(void *)(&_cfg_11.uStack_10), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar15), 1);
      imgp_c_start_and_ack(*(uint32_t *)(param_1 + 0x24));
      _cfg_15c.uStack_15c = 1;
      _cfg_15c.uStack_14c = _cfg_11.uStack_c;
      _cfg_15c.uStack_14a = _cfg_11.uStack_a;
      _cfg_15c.uStack_148 = _cfg_11.uStack_c + 0x20;
      _cfg_15c.uStack_146 = 0;
      _cfg_15c.uStack_144 = 0;
      _cfg_140.uStack_140 = 1;
      pvVar14 = (void *)((int)pvVar10 + (uint)_cfg_11.uStack_c * (uint)_cfg_11.uStack_a);
      iVar20 = (int)((uint)_cfg_11.uStack_c * (uint)_cfg_11.uStack_a) / 2 + (int)pvVar14;
      _cfg_140.uStack_130 = _cfg_11.uStack_c;
      _cfg_140.uStack_12e = _cfg_11.uStack_a;
      _cfg_140.uStack_12c = _cfg_11.uStack_c;
      _cfg_140.uStack_12a = 0;
      _cfg_140.uStack_128 = 0;
      _cfg_124.uStack_108 = 0xf0;
      _cfg_124.uStack_106 = 0xf0;
      _cfg_124.uStack_104 = (uint16_t)((int)(uint)_cfg_11.uStack_c >> 1);
      _cfg_124.uStack_102 = (uint16_t)((int)(uint)_cfg_11.uStack_a >> 1);
      _cfg_124.uStack_100 = 1;
      _cfg_124.uStack_11c = 0x1130001;
      _cfg_124.uStack_118 = 0;
      _cfg_15c.pvStack_158 = pvVar13;
      _cfg_15c.pvStack_154 = (void *)iVar7;
      _cfg_15c.iStack_150 = iVar22;
      _cfg_140.pvStack_13c = pvVar10;
      _cfg_140.pvStack_138 = pvVar14;
      _cfg_140.iStack_134 = iVar20;
      _cfg_124.iStack_124 = iVar9;
      _cfg_124.ppuStack_120 = &_cfg_124.puStack_110;
      _cfg_124.puStack_110 = &_cfg_15c.uStack_15c;
      _cfg_124.puStack_10c = &_cfg_140.uStack_140;
      _cfg_124.uStack_ff = _cfg_124.uStack_100;
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar15), 1);
      rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x30) + 8), &_cfg_124.iStack_124, 0x2);
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar15), 1, (uint32_t *)(void *)(&_cfg_11.uStack_10), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar15), 1);
      _cfg_15c.uStack_15c = 1;
      _cfg_15c.uStack_14c = _cfg_11.uStack_c;
      _cfg_15c.uStack_14a = _cfg_11.uStack_a;
      _cfg_15c.uStack_148 = _cfg_11.uStack_c;
      _cfg_15c.uStack_146 = 0;
      _cfg_15c.uStack_144 = 0;
      _cfg_124.uStack_11c = 0x900001;
      _cfg_124.uStack_118 = 0;
      _cfg_15c.pvStack_158 = pvVar10;
      _cfg_15c.pvStack_154 = pvVar14;
      _cfg_15c.iStack_150 = iVar20;
      _cfg_124.iStack_124 = iVar9;
      _cfg_124.ppuStack_120 = &_cfg_dc.puStack_dc;
      _cfg_dc.puStack_dc = &_cfg_15c.uStack_15c;
      _cfg_dc.puStack_d8 = param_2;
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar15), 1);
      rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x34) + 8), &_cfg_124.iStack_124, 0x2);
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar15), 1, (uint32_t *)(void *)(&_cfg_11.uStack_10), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar15), 1);
      pvVar14 = (void *)get_system_heap();
      mempool_release_block((RtosHeapPool *)pvVar14,pvVar13);
      pvVar13 = (void *)get_system_heap();
      mempool_release_block((RtosHeapPool *)pvVar13,pvVar10);
      pvVar13 = (void *)get_system_heap();
      mempool_release_block((RtosHeapPool *)pvVar13,pvVar11);
      pvVar13 = (void *)get_system_heap();
      mempool_release_block((RtosHeapPool *)pvVar13,pvVar12);
      goto LAB_104f61b0;
    }
    pvVar14 = (void *)get_system_heap();
    mempool_release_block((RtosHeapPool *)pvVar14,pvVar13);
  }
  if (pvVar10 != 0) {
    pvVar13 = (void *)get_system_heap();
    mempool_release_block((RtosHeapPool *)pvVar13,pvVar10);
  }
  if (pvVar11 != 0) {
    pvVar13 = (void *)get_system_heap();
    mempool_release_block((RtosHeapPool *)pvVar13,pvVar11);
  }
  if (pvVar12 != 0) {
    pvVar13 = (void *)get_system_heap();
    mempool_release_block((RtosHeapPool *)pvVar13,pvVar12);
  }
LAB_104f61b0:
  virtual_destructor_free_10428222(&_cfg_124.iStack_124,2);
  return;
}
