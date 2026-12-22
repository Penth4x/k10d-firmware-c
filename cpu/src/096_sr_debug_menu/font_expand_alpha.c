/* @k10d font_expand_alpha @ 0x1040bf20
 * name: verified (structural evidence: emulator: produces the 4-bit alpha plane)
 * unit: 096_sr_debug_menu (unit names are model-proposed)
 * purpose:
 *   Builds the glyph alpha atlas: image-processor engine A bit-extract (mask
 *   0xaaaaaaaa/0x55555555 splits 2-bit pixels into high/low planes) then converter combine.
 * summary:
 *   VERIFIED: emulator: produces the 4-bit alpha plane
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "mode_state_ctrl_107.h"
#include "rtos_event_flag.h"
#include "rtos_heap_pool.h"
#include "rtos_msg_task.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void font_expand_alpha(int param_1,void *param_2,int param_3,int param_4,uint32_t param_5)

{
  uint16_t uVar1;
  uint uVar2;
  uint uVar3;
  uint16_t uVar4;
  uint16_t uVar5;
  void *pvVar6;
  void *pvVar7;
  void *pvVar8;
  void *pvVar9;
  void *pvVar10;
  void *pvVar11;
  void *pvVar12;
  uint32_t *puVar13;
  uint16_t auStack_dc[16];
  struct {   /* stock frame layout: SP-0xbc .. SP-0x8a (0x32 bytes) */
    uint32_t uStack_bc;  /* +0x00 */
    void *pvStack_b8;  /* +0x04 */
    void *pvStack_b4;  /* +0x08 */
    uint16_t uStack_b0;  /* +0x0c */
    uint16_t uStack_ae;  /* +0x0e */
    uint16_t uStack_ac;  /* +0x10 */
    uint16_t uStack_aa;  /* +0x12 */
    uint16_t uStack_a8;  /* +0x14 */
    uint16_t uStack_a6;  /* +0x16 */
    uint16_t uStack_a4;  /* +0x18 */
    uint16_t uStack_a2;  /* +0x1a */
    uint16_t uStack_a0;  /* +0x1c */
    uint16_t uStack_9e;  /* +0x1e */
    uint16_t uStack_9c;  /* +0x20 */
    uint8_t _pad_22[2];  /* +0x22 */
    uint32_t uStack_98;  /* +0x24 */
    uint32_t uStack_94;  /* +0x28 */
    uint32_t uStack_90;  /* +0x2c */
    uint16_t uStack_8c;  /* +0x30 */
  
  uint8_t tail_[4];
} _cfg_bc;
  struct {   /* stock frame layout: the callee reads past iStack_88 */
    int iStack_88;
    uint32_t * puStack_84;
    uint32_t uStack_80;
    uint32_t * puStack_7c;
    void * puStack_78;
    uint32_t uStack_74;
    void * pvStack_70;
    void * pvStack_6c;
    void * pvStack_68;
    void * pvStack_64;
    void * pvStack_60;
    void * pvStack_5c;
    void * pvStack_58;
    void * pvStack_54;
    uint16_t uStack_50;
    uint16_t uStack_4e;
    uint16_t uStack_4c;
    uint16_t uStack_4a;
    uint16_t uStack_48;
    uint16_t uStack_46;
    uint16_t uStack_44;
    uint16_t uStack_42;
    uint16_t uStack_40;
    uint16_t uStack_3e;
    uint16_t uStack_3c;
    uint16_t uStack_3a;
    uint16_t uStack_38;
    uint16_t uStack_36;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t * puStack_2c;
    uint8_t uStack_28;  /* +0x60 */
    uint8_t uStack_27;  /* +0x61 */
    uint8_t uStack_26;  /* +0x62 */
    uint8_t uStack_25;  /* +0x63 */
    uint16_t uStack_24;  /* +0x64 */
    uint16_t uStack_22;  /* +0x66 */
    uint16_t uStack_20;  /* +0x68 */
    uint16_t uStack_1e;  /* +0x6a */
    uint32_t uStack_1c;  /* +0x6c */
    uint32_t uStack_18;  /* +0x70 */
    uint32_t uStack_14;  /* +0x74 */
    uint32_t uStack_10;  /* +0x78 */
  
  uint8_t tail_[4];
} _cfg_88;
  uint32_t uStack_c;
  
  uVar2 = (int)(((uint)(param_3 >> 1) >> 0x1e) + param_3) >> 2;
  uVar3 = uVar2 & 0xffff;
  pvVar6 = (void *)get_system_heap();
  pvVar12 = (void *)((uVar3 / 2) * param_4);
  pvVar6 = (void *)mempool_get_block((RtosHeapPool *)pvVar6,pvVar12,0);
  _cfg_bc.uStack_a8 = 0;
  _cfg_bc.uStack_a6 = 0;
  _cfg_bc.uStack_a4 = 0;
  _cfg_bc.uStack_a2 = 0;
  _cfg_bc.uStack_a0 = 0;
  _cfg_bc.uStack_90 = 0;
  _cfg_bc.uStack_8c = 0;
  _cfg_bc.uStack_bc = 0;
  uVar1 = (uint16_t)(uVar3 / 2);
  uVar4 = (uint16_t)param_4;
  uVar5 = (uint16_t)uVar2;
  _cfg_bc.uStack_9e = 0x20;
  _cfg_bc.uStack_98 = 0xaaaaaaaa;
  _cfg_bc.uStack_94 = 0xffffffff;
  _cfg_88.puStack_78 = &DAT_1059e4d0/*ROM*/;
  _cfg_88.uStack_80 = 0xa00002;
  uStack_c = 0;
  puVar13 = (uint32_t *)(param_1 + 0x14);
  _cfg_bc.pvStack_b8 = param_2;
  _cfg_bc.pvStack_b4 = pvVar6;
  _cfg_bc.uStack_b0 = uVar1;
  _cfg_bc.uStack_ae = uVar4;
  _cfg_bc.uStack_ac = uVar5;
  _cfg_bc.uStack_aa = uVar1;
  _cfg_bc.uStack_9c = _cfg_bc.uStack_9e;
  _cfg_88.iStack_88 = param_1;
  _cfg_88.puStack_84 = &_cfg_bc.uStack_bc;
  _cfg_88.puStack_7c = &_cfg_bc.uStack_bc;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar13), 2);
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0xc) + 8), &_cfg_88.iStack_88, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar13), 2, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar13), 2);
  pvVar7 = (void *)get_system_heap();
  pvVar7 = (void *)mempool_get_block((RtosHeapPool *)pvVar7,pvVar12,0);
  _cfg_bc.uStack_bc = 0;
  _cfg_bc.uStack_a8 = 0;
  _cfg_bc.uStack_a6 = 0;
  _cfg_bc.uStack_9e = 0x20;
  _cfg_bc.uStack_a4 = 0;
  _cfg_bc.uStack_94 = 0xffffffff;
  _cfg_bc.uStack_a2 = 0;
  _cfg_88.uStack_80 = 0xa00002;
  _cfg_bc.uStack_a0 = 0;
  _cfg_bc.uStack_98 = 0x55555555;
  _cfg_bc.pvStack_b8 = param_2;
  _cfg_bc.pvStack_b4 = pvVar7;
  _cfg_bc.uStack_b0 = uVar1;
  _cfg_bc.uStack_ae = uVar4;
  _cfg_bc.uStack_ac = uVar5;
  _cfg_bc.uStack_aa = uVar1;
  _cfg_bc.uStack_9c = _cfg_bc.uStack_9e;
  _cfg_88.iStack_88 = param_1;
  _cfg_88.puStack_84 = &_cfg_bc.uStack_bc;
  _cfg_88.puStack_7c = &_cfg_bc.uStack_bc;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar13), 2);
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0xc) + 8), &_cfg_88.iStack_88, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar13), 2, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar13), 2);
  pvVar8 = (void *)get_system_heap();
  pvVar12 = (void *)(uVar3 * param_4);
  pvVar8 = (void *)mempool_get_block((RtosHeapPool *)pvVar8,pvVar12,0);
  pvVar9 = (void *)get_system_heap();
  pvVar9 = (void *)mempool_get_block((RtosHeapPool *)pvVar9,pvVar12,0);
  pvVar10 = (void *)get_system_heap();
  pvVar10 = (void *)mempool_get_block((RtosHeapPool *)pvVar10,pvVar12,0);
  pvVar11 = (void *)get_system_heap();
  pvVar12 = (void *)mempool_get_block((RtosHeapPool *)pvVar11,pvVar12,0);
  _cfg_88.uStack_4e = 0;
  _cfg_88.uStack_4a = 0;
  _cfg_88.uStack_3c = 0;
  _cfg_88.uStack_3a = 0;
  _cfg_88.uStack_38 = 0;
  _cfg_88.uStack_36 = 0;
  _cfg_88.uStack_74 = 0xe;
  _cfg_88.uStack_44 = 0;
  _cfg_88.uStack_42 = 0;
  _cfg_88.uStack_32 = 1;
  _cfg_88.uStack_40 = 0;
  _cfg_88.uStack_30 = 2;
  _cfg_88.uStack_3e = 0;
  _cfg_88.uStack_2e = 3;
  _cfg_88.uStack_34 = 0;
  auStack_dc[0] = 0x100;
  auStack_dc[1] = 0;
  auStack_dc[2] = 0;
  auStack_dc[3] = 0;
  auStack_dc[4] = 0;
  auStack_dc[5] = 0x100;
  auStack_dc[6] = 0;
  auStack_dc[7] = 0;
  auStack_dc[8] = 0;
  auStack_dc[9] = 0;
  auStack_dc[10] = 0x100;
  auStack_dc[11] = 0;
  auStack_dc[12] = 0;
  auStack_dc[13] = 0;
  auStack_dc[14] = 0;
  auStack_dc[15] = 0x100;
  _cfg_88.uStack_28 = 1;
  _cfg_88.uStack_27 = 1;
  _cfg_88.uStack_26 = 1;
  _cfg_88.uStack_25 = 1;
  _cfg_88.uStack_24 = 0;
  _cfg_88.uStack_22 = 1;
  _cfg_88.uStack_1c = 0x1059a094/*ROM*/;
  _cfg_88.uStack_20 = 2;
  _cfg_88.uStack_18 = 0x1059a194/*ROM*/;
  _cfg_88.uStack_14 = 0x1059a094/*ROM*/;
  _cfg_88.uStack_1e = 3;
  _cfg_88.uStack_80 = 0xa00006;
  _cfg_88.uStack_10 = 0x1059a194/*ROM*/;
  _cfg_88.iStack_88 = param_1;
  _cfg_88.puStack_84 = &_cfg_88.uStack_74;
  _cfg_88.puStack_7c = &_cfg_88.uStack_74;
  _cfg_88.pvStack_70 = pvVar6;
  _cfg_88.pvStack_6c = pvVar6;
  _cfg_88.pvStack_68 = pvVar7;
  _cfg_88.pvStack_64 = pvVar7;
  _cfg_88.pvStack_60 = pvVar8;
  _cfg_88.pvStack_5c = pvVar9;
  _cfg_88.pvStack_58 = pvVar10;
  _cfg_88.pvStack_54 = pvVar12;
  _cfg_88.uStack_50 = uVar1;
  _cfg_88.uStack_4c = uVar1;
  _cfg_88.uStack_48 = uVar1;
  _cfg_88.uStack_46 = uVar4;
  _cfg_88.puStack_2c = &auStack_dc[0];
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar13), 1);
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0xc) + 8), &_cfg_88.iStack_88, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar13), 1, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar13), 1);
  _cfg_88.uStack_74 = 0x11;
  _cfg_88.pvStack_60 = (void *)param_5;
  _cfg_88.pvStack_5c = (void *)0x0;
  _cfg_88.uStack_4c = (uint16_t)(uVar3 << 1);
  _cfg_88.pvStack_58 = (void *)0x0;
  _cfg_88.pvStack_54 = (void *)0x0;
  _cfg_88.uStack_32 = 1;
  _cfg_88.uStack_30 = 2;
  _cfg_88.uStack_2e = 3;
  _cfg_88.uStack_44 = 0;
  _cfg_88.uStack_42 = 0;
  _cfg_88.uStack_28 = 0;
  _cfg_88.uStack_40 = 0;
  _cfg_88.uStack_80 = 0xa00006;
  _cfg_88.uStack_3e = 0;
  _cfg_88.uStack_34 = 0;
  _cfg_88.iStack_88 = param_1;
  _cfg_88.puStack_84 = &_cfg_88.uStack_74;
  _cfg_88.puStack_7c = &_cfg_88.uStack_74;
  _cfg_88.pvStack_70 = pvVar8;
  _cfg_88.pvStack_6c = pvVar9;
  _cfg_88.pvStack_68 = pvVar10;
  _cfg_88.pvStack_64 = pvVar12;
  _cfg_88.uStack_50 = uVar1;
  _cfg_88.uStack_48 = uVar1;
  _cfg_88.uStack_46 = uVar4;
  _cfg_88.puStack_2c = &auStack_dc[0];
  _cfg_88.uStack_27 = _cfg_88.uStack_28;
  _cfg_88.uStack_26 = _cfg_88.uStack_28;
  _cfg_88.uStack_25 = _cfg_88.uStack_28;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar13), 1);
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0xc) + 8), &_cfg_88.iStack_88, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar13), 1, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar13), 1);
  pvVar11 = (void *)get_system_heap();
  mempool_release_block((RtosHeapPool *)pvVar11,pvVar6);
  pvVar6 = (void *)get_system_heap();
  mempool_release_block((RtosHeapPool *)pvVar6,pvVar7);
  pvVar6 = (void *)get_system_heap();
  mempool_release_block((RtosHeapPool *)pvVar6,pvVar8);
  pvVar6 = (void *)get_system_heap();
  mempool_release_block((RtosHeapPool *)pvVar6,pvVar9);
  pvVar6 = (void *)get_system_heap();
  mempool_release_block((RtosHeapPool *)pvVar6,pvVar10);
  pvVar6 = (void *)get_system_heap();
  mempool_release_block((RtosHeapPool *)pvVar6,pvVar12);
  virtual_destructor_free_10428222(&_cfg_88.iStack_88,2);
  return;
}
