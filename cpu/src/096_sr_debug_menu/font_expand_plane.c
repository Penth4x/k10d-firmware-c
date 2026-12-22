/* @k10d font_expand_plane @ 0x1040bada
 * name: verified (structural evidence: emulator: converter model produces the Y atlas)
 * unit: 096_sr_debug_menu (unit names are model-proposed)
 * purpose:
 *   Expands one packed-font plane into a glyph atlas plane via the resolution converter
 *   (per-byte LUT at 0x400+0x100j, matrix at +0x38); part of the UI font build.
 * summary:
 *   VERIFIED: emulator: converter model produces the Y atlas
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "mode_state_ctrl_107.h"
#include "rtos_event_flag.h"
#include "rtos_heap_pool.h"
#include "rtos_msg_task.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void font_expand_plane(int param_1,void *param_2,int param_3,int param_4,uint32_t param_5)

{
  uint16_t uVar1;
  void *pvVar2;
  void *pvVar3;
  void *pvVar4;
  void *pvVar5;
  void *pvVar6;
  uint32_t *puVar7;
  int iVar8;
  uint16_t auStack_a8[16];
  struct {   /* stock frame layout: SP-0x88 .. SP-0x20 (0x68 bytes) */
    uint32_t uStack_88;  /* +0x00 */
    void *pvStack_84;  /* +0x04 */
    void *pvStack_80;  /* +0x08 */
    void *pvStack_7c;  /* +0x0c */
    void *pvStack_78;  /* +0x10 */
    void *pvStack_74;  /* +0x14 */
    void *pvStack_70;  /* +0x18 */
    void *pvStack_6c;  /* +0x1c */
    void *pvStack_68;  /* +0x20 */
    uint16_t uStack_64;  /* +0x24 */
    uint16_t uStack_62;  /* +0x26 */
    uint16_t uStack_60;  /* +0x28 */
    uint16_t uStack_5e;  /* +0x2a */
    uint16_t uStack_5c;  /* +0x2c */
    uint16_t uStack_5a;  /* +0x2e */
    uint16_t uStack_58;  /* +0x30 */
    uint16_t uStack_56;  /* +0x32 */
    uint16_t uStack_54;  /* +0x34 */
    uint16_t uStack_52;  /* +0x36 */
    uint16_t uStack_50;  /* +0x38 */
    uint16_t uStack_4e;  /* +0x3a */
    uint16_t uStack_4c;  /* +0x3c */
    uint16_t uStack_4a;  /* +0x3e */
    uint16_t uStack_48;  /* +0x40 */
    uint16_t uStack_46;  /* +0x42 */
    uint16_t uStack_44;  /* +0x44 */
    uint16_t uStack_42;  /* +0x46 */
    uint16_t *puStack_40;  /* +0x48 */
    uint8_t uStack_3c;  /* +0x4c */
    uint8_t uStack_3b;  /* +0x4d */
    uint8_t uStack_3a;  /* +0x4e */
    uint8_t uStack_39;  /* +0x4f */
    uint16_t uStack_38;  /* +0x50 */
    uint16_t uStack_36;  /* +0x52 */
    uint16_t uStack_34;  /* +0x54 */
    uint16_t uStack_32;  /* +0x56 */
    uint32_t uStack_30;  /* +0x58 */
    uint32_t uStack_2c;  /* +0x5c */
    uint32_t uStack_28;  /* +0x60 */
    uint32_t uStack_24;  /* +0x64 */
  
  uint8_t tail_[4];
} _cfg_88;
  struct {   /* stock frame layout: the callee reads past iStack_20 */
    int iStack_20;
    uint32_t * puStack_1c;
    uint32_t uStack_18;
    uint32_t * puStack_14;
    void * puStack_10;
    uint32_t uStack_c;
  } _cfg_20;
  
  iVar8 = (int)(((uint)(param_3 >> 1) >> 0x1e) + param_3) >> 2;
  pvVar6 = (void *)(iVar8 * param_4);
  pvVar2 = (void *)get_system_heap();
  pvVar2 = (void *)mempool_get_block((RtosHeapPool *)pvVar2,pvVar6,0);
  pvVar3 = (void *)get_system_heap();
  pvVar3 = (void *)mempool_get_block((RtosHeapPool *)pvVar3,pvVar6,0);
  pvVar4 = (void *)get_system_heap();
  pvVar4 = (void *)mempool_get_block((RtosHeapPool *)pvVar4,pvVar6,0);
  pvVar5 = (void *)get_system_heap();
  pvVar6 = (void *)mempool_get_block((RtosHeapPool *)pvVar5,pvVar6,0);
  _cfg_88.uStack_62 = 0;
  _cfg_88.uStack_5e = 0;
  _cfg_88.uStack_50 = 0;
  _cfg_88.uStack_4e = 0;
  _cfg_88.uStack_4c = 0;
  _cfg_88.uStack_4a = 0;
  uVar1 = (uint16_t)iVar8;
  _cfg_88.uStack_46 = 1;
  _cfg_88.uStack_44 = 2;
  _cfg_88.uStack_42 = 3;
  _cfg_88.uStack_88 = 0xe;
  _cfg_88.uStack_58 = 0;
  _cfg_88.uStack_56 = 0;
  _cfg_88.uStack_54 = 0;
  _cfg_88.uStack_52 = 0;
  _cfg_88.uStack_48 = 0;
  auStack_a8[0] = 0x100;
  auStack_a8[1] = 0;
  auStack_a8[2] = 0;
  auStack_a8[3] = 0;
  auStack_a8[4] = 0;
  auStack_a8[5] = 0x100;
  auStack_a8[6] = 0;
  auStack_a8[7] = 0;
  auStack_a8[8] = 0;
  auStack_a8[9] = 0;
  auStack_a8[10] = 0x100;
  auStack_a8[11] = 0;
  auStack_a8[12] = 0;
  auStack_a8[13] = 0;
  auStack_a8[14] = 0;
  auStack_a8[15] = 0x100;
  _cfg_88.uStack_3c = 1;
  _cfg_88.uStack_3b = 1;
  _cfg_88.uStack_3a = 1;
  _cfg_88.uStack_39 = 1;
  _cfg_88.uStack_36 = 1;
  _cfg_88.uStack_30 = 0x10599c94/*ROM*/;
  _cfg_88.uStack_34 = 2;
  _cfg_88.uStack_32 = 3;
  _cfg_88.uStack_2c = 0x10599d94/*ROM*/;
  _cfg_20.uStack_18 = 0xa00006;
  _cfg_88.uStack_28 = 0x10599e94/*ROM*/;
  _cfg_88.uStack_24 = 0x10599f94/*ROM*/;
  _cfg_88.uStack_38 = 0;
  _cfg_20.puStack_10 = &DAT_1059e4d0/*ROM*/;
  puVar7 = (uint32_t *)(param_1 + 0x14);
  _cfg_20.uStack_c = 0;
  _cfg_88.pvStack_84 = param_2;
  _cfg_88.pvStack_80 = param_2;
  _cfg_88.pvStack_7c = param_2;
  _cfg_88.pvStack_78 = param_2;
  _cfg_88.pvStack_74 = pvVar2;
  _cfg_88.pvStack_70 = pvVar3;
  _cfg_88.pvStack_6c = pvVar4;
  _cfg_88.pvStack_68 = pvVar6;
  _cfg_88.uStack_64 = uVar1;
  _cfg_88.uStack_60 = uVar1;
  _cfg_88.uStack_5c = uVar1;
  _cfg_88.uStack_5a = (short)param_4;
  _cfg_88.puStack_40 = &auStack_a8[0];
  _cfg_20.iStack_20 = param_1;
  _cfg_20.puStack_1c = &_cfg_88.uStack_88;
  _cfg_20.puStack_14 = &_cfg_88.uStack_88;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar7), 1);
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0xc) + 8), &_cfg_20.iStack_20, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar7), 1, (uint32_t *)(void *)(&_cfg_20.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar7), 1);
  _cfg_88.uStack_88 = 0x11;
  _cfg_88.pvStack_74 = (void *)param_5;
  _cfg_88.pvStack_70 = (void *)0x0;
  _cfg_88.pvStack_6c = (void *)0x0;
  _cfg_88.pvStack_68 = (void *)0x0;
  _cfg_88.uStack_58 = 0;
  _cfg_88.uStack_60 = (uint16_t)param_3;
  _cfg_88.uStack_48 = 0;
  _cfg_88.uStack_46 = 1;
  _cfg_88.uStack_52 = 0;
  _cfg_88.uStack_44 = 2;
  _cfg_88.uStack_54 = 0;
  _cfg_88.uStack_42 = 3;
  _cfg_88.uStack_56 = 0;
  _cfg_88.uStack_3c = 0;
  _cfg_88.uStack_3b = 0;
  _cfg_88.uStack_3a = 0;
  _cfg_20.uStack_18 = 0xa00006;
  _cfg_88.uStack_39 = 0;
  _cfg_88.pvStack_84 = pvVar2;
  _cfg_88.pvStack_80 = pvVar3;
  _cfg_88.pvStack_7c = pvVar4;
  _cfg_88.pvStack_78 = pvVar6;
  _cfg_88.uStack_64 = uVar1;
  _cfg_88.uStack_5c = uVar1;
  _cfg_88.uStack_5a = (short)param_4;
  _cfg_88.puStack_40 = &auStack_a8[0];
  _cfg_20.iStack_20 = param_1;
  _cfg_20.puStack_1c = &_cfg_88.uStack_88;
  _cfg_20.puStack_14 = &_cfg_88.uStack_88;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar7), 1);
  rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0xc) + 8), &_cfg_20.iStack_20, 0x2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar7), 1, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar7), 1);
  pvVar5 = (void *)get_system_heap();
  mempool_release_block((RtosHeapPool *)pvVar5,pvVar2);
  pvVar2 = (void *)get_system_heap();
  mempool_release_block((RtosHeapPool *)pvVar2,pvVar3);
  pvVar2 = (void *)get_system_heap();
  mempool_release_block((RtosHeapPool *)pvVar2,pvVar4);
  pvVar2 = (void *)get_system_heap();
  mempool_release_block((RtosHeapPool *)pvVar2,pvVar6);
  virtual_destructor_free_10428222(&_cfg_20.iStack_20,2);
  return;
}
