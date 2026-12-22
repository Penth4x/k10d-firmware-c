/* AeBufferConfigOps (9 flat C AE/ev offset buffer allocation, image pipeline config,
 * pixel smoothing helpers) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_mgr_288.h"
#include "param_event_handler_101.h"
#include "mode_state_ctrl_107.h"
#include "prime_pipeline_clients.h"
#include "display_channel_manager.h"
#include "imgp_engine_scheduler.h"
#include "ae_buffer_config_ops.h"
#include "ae_ev_offset_control_ops.h"

/* @k10d allocate_and_configure_buffer_104f6c38 @ 0x104f6c38
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 260_ae_ev_offset_config (unit names are model-proposed)
 * purpose:
 *   Allocates a memory block from the system heap and initializes a local descriptor
 *   structure with specific flags and parameters.
 * summary:
 *   The function first calls aebuf_call_helper_with_128_128 with the input parameters. It then
 *   calculates a size based on fields in param_2 and allocates a block from the system heap
 *   using mempool_get_block. If allocation succeeds, it initializes a local stack structure
 *   with hardcoded values (0xff00, 0x100) and fields from param_2. It then calls
 *   aeev_init_event_struct_and_dispatch_104f8314 and aeev_register_event_handler_104f80dc, passing
 *   the allocated buffer and the initialized structure, before releasing the memory block
 *   via mempool_release_block.
 * @end */
#include "rtos_heap_pool.h"

void aebuf_allocate_and_configure_buffer_104f6c38(int param_1,int *param_2)

{
  ushort uVar1;
  ushort uVar2;
  uint16_t uVar3;
  void *pvVar4;
  void *pvVar5;
  int iVar6;
  uint8_t *puVar7;
  uint16_t *puVar7_h;
  uint32_t *puVar7_w;
  /* stock frame offsets 0x4c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_4c[8];
    uint8_t pad_0_[18];
    uint16_t auStack_1a[9];
  } frame_;
  puVar7 = (uint8_t *)frame_.auStack_4c;
  puVar7_h = (uint16_t *)frame_.auStack_4c;
  puVar7_w = (uint32_t *)frame_.auStack_4c;
  aebuf_call_helper_with_128_128(param_1,param_2);
  uVar1 = *(ushort *)(param_2 + 4);
  uVar2 = *(ushort *)((int)param_2 + 0x12);
  pvVar4 = (void *)get_system_heap();
  pvVar4 = (void *)mempool_get_block(pvVar4,(void *)((uint)uVar1 * (uint)uVar2),0);
  if (pvVar4 != 0) {
    frame_.auStack_1a[0] = 0xff00;
    frame_.auStack_1a[1] = 0;
    frame_.auStack_1a[2] = 0x100;
    frame_.auStack_1a[3] = 0xff00;
    frame_.auStack_1a[4] = 0;
    frame_.auStack_1a[5] = 0x100;
    frame_.auStack_1a[6] = 0xff00;
    frame_.auStack_1a[7] = 0;
    frame_.auStack_1a[8] = 0x100;
    iVar6 = param_2[1];
    uVar3 = *(uint16_t *)(param_2 + 4);
    puVar7_h[1] = *(uint16_t *)((int)param_2 + 0x12);
    *(uint16_t **)(puVar7 + 4) = &frame_.auStack_1a[0];
    puVar7_h[5] = 0;
    puVar7_h[7] = 0;
    puVar7_h[9] = 0;
    puVar7_h[11] = 0;
    puVar7[0x1b] = 1;
    puVar7_h[15] = 0x80;
    aeev_init_event_struct_and_dispatch_104f8314(param_1,iVar6,pvVar4,uVar3,puVar7_h[1],puVar7_w[1],
                 puVar7_h[5],puVar7_h[7],
                 puVar7_h[9],puVar7_h[11],puVar7[0x1b],
                 puVar7_h[15]);
    iVar6 = param_2[1];
    uVar3 = *(uint16_t *)(param_2 + 4);
    puVar7_h[1] = *(uint16_t *)((int)param_2 + 0x12);
    aeev_register_event_handler_104f80dc(param_1,pvVar4,iVar6,uVar3,puVar7_h[1]);
    pvVar5 = (void *)get_system_heap();
    mempool_release_block(pvVar5,pvVar4);
  }
  return;
}

/* @k10d allocate_and_configure_image_buffers @ 0x104f61c4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 260_ae_ev_offset_config (unit names are model-proposed)
 * purpose:
 *   Allocates two memory pools for image data and configures a large stack struct with
 *   dimensions and pointers for processing.
 * summary:
 *   The function reads width and height from param_2, allocates a buffer of size
 *   (width/8)*(height/8) and a second buffer of size width*height*2 from the system heap.
 *   It initializes a large local structure with these pointers, dimensions, and various
 *   flags, then calls several helper functions (aeev_init_event_struct_and_dispatch_104f827a,
 *   aeev_init_and_start_image_pipeline, aeev_send_three_payload_blocks) passing this structure and
 *   the allocated buffers. Finally, it releases both memory blocks and calls a virtual
 *   method on a class instance.
 * @end */
#include "rtos_event_flag.h"
#include "rtos_heap_pool.h"
#include "rtos_msg_task.h"

/* WARNING: Instruction at (ram,0x104f6312) overlaps instruction at (ram,0x104f6310)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aebuf_allocate_and_configure_image_buffers(int param_1,void *param_2,int param_3)

{
  struct {
    uint32_t uStack_84;
    uint32_t uStack_80;
    ushort uStack_7c;
    ushort uStack_7a;
    ushort uStack_78;
    void * pvStack_74;
    uint16_t uStack_70;
    uint16_t uStack_6e;
    uint16_t uStack_6c;
    uint16_t uStack_6a;
    uint16_t uStack_68;
    uint16_t uStack_66;
    uint16_t uStack_64;
    uint16_t uStack_62;
    uint8_t uStack_60;
    uint8_t uStack_5f;
    uint32_t uStack_5c;
    uint8_t uStack_58;
    uint8_t uStack_57;
    uint8_t uStack_56;
    uint16_t uStack_54;
    uint16_t uStack_52;
    uint8_t uStack_50;
    uint16_t uStack_4e;
    uint16_t uStack_4c;
    uint32_t uStack_48;
    void * pvStack_44;
    uint16_t uStack_40;
    uint16_t uStack_3e;
    uint16_t uStack_3c;
    void * pvStack_38;
    ushort uStack_34;
    ushort uStack_32;
    ushort uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint8_t uStack_24;
    uint8_t uStack_23;
    uint32_t uStack_20;
    uint8_t uStack_1c;
    uint8_t uStack_1b;
    uint8_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint8_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint32_t uStack_c;
  } _cfg_84;
  uint uVar1;
  ushort uVar2;
  ushort uVar3;
  int iVar4;
  int iVar5;
  uint32_t uVar6;
  uint32_t uVar7;
  uint32_t uVar8;
  uint16_t uVar10;
  uint16_t uVar11;
  uint16_t uVar12;
  uint16_t uVar13;
  uint32_t *puVar9;
  void *pvVar14;
  void *pvVar15;
  void *pvVar16;
  int iVar17;
  uint32_t *puVar18;
  uint32_t auStack_1cc[5];
  uint16_t auStack_116[9];
  struct {   /* stock frame layout: SP-0x104 .. SP-0xea (0x1a bytes) */
    uint32_t auStack_104[4];
    ushort uStack_f4;
    ushort uStack_f2;
    ushort uStack_f0;
    uint16_t uStack_ee;
    uint16_t uStack_ec;
  
  uint8_t tail_[2];
} _cfg_104;
  struct {   /* stock frame layout: SP-0xe8 .. SP-0xce (0x1a bytes) */
    uint32_t uStack_e8;  /* +0x00 */
    void *pvStack_e4;  /* +0x04 */
    void *pvStack_e0;  /* +0x08 */
    int iStack_dc;  /* +0x0c */
    ushort uStack_d8;  /* +0x10 */
    ushort uStack_d6;  /* +0x12 */
    ushort uStack_d4;  /* +0x14 */
    uint16_t uStack_d2;  /* +0x16 */
    uint16_t uStack_d0;  /* +0x18 */
  
  uint8_t tail_[4];
} _cfg_e8;
  struct {   /* stock frame layout: the callee reads past iStack_cc */
    int iStack_cc;
    uint32_t ** ppuStack_c8;
    uint32_t uStack_c4;
    uint32_t uStack_c0;
    void * puStack_bc;
    uint32_t * puStack_b8;
    uint32_t * puStack_b4;
    uint16_t uStack_b0;
    uint16_t uStack_ae;
    ushort uStack_ac;
    ushort uStack_aa;
    uint8_t uStack_a8;
    uint8_t uStack_a7;
    uint8_t pad_a6[2];
    uint32_t uStack_a4;
    uint32_t uStack_a0;
    uint32_t uStack_9c;
    uint32_t uStack_98;
    uint32_t uStack_94;
    uint32_t uStack_90;
    uint16_t uStack_8c;
    uint16_t uStack_8a;
    uint16_t uStack_88;
  
  uint8_t tail_[2];
} _cfg_cc;
  puVar18 = (uint32_t *)auStack_1cc;
  _cfg_cc.uStack_c4 = 0;
  _cfg_104.auStack_104[0] = 1;
  _cfg_e8.uStack_e8 = 1;
  _cfg_104.auStack_104[1] = 0;
  _cfg_104.auStack_104[2] = 0;
  _cfg_104.auStack_104[3] = 0;
  _cfg_104.uStack_f4 = 0;
  _cfg_104.uStack_f2 = 0;
  _cfg_104.uStack_f0 = 0;
  _cfg_104.uStack_ee = 0;
  _cfg_104.uStack_ec = 0;
  _cfg_e8.pvStack_e4 = (void *)0x0;
  _cfg_e8.pvStack_e0 = (void *)0x0;
  _cfg_e8.iStack_dc = 0;
  _cfg_e8.uStack_d8 = 0;
  _cfg_e8.uStack_d6 = 0;
  _cfg_e8.uStack_d4 = 0;
  _cfg_e8.uStack_d2 = 0;
  _cfg_e8.uStack_d0 = 0;
  _cfg_cc.puStack_bc = &DAT_1059e4d0/*ROM*/;
  _cfg_cc.iStack_cc = 0;
  _cfg_cc.ppuStack_c8 = (uint32_t **)0x0;
  _cfg_cc.uStack_c0 = 0;
  _cfg_cc.puStack_b8 = (uint32_t *)0x0;
  _cfg_cc.puStack_b4 = (uint32_t *)0x0;
  _cfg_cc.uStack_b0 = 0x100;
  _cfg_cc.uStack_ae = 0x100;
  _cfg_cc.uStack_ac = 0;
  _cfg_cc.uStack_aa = 0;
  _cfg_cc.uStack_a8 = 1;
  _cfg_cc.uStack_a7 = 0;
  _cfg_cc.uStack_a4 = 0;
  _cfg_cc.uStack_a0 = 0;
  _cfg_cc.uStack_9c = 0;
  _cfg_cc.uStack_98 = 0;
  _cfg_cc.uStack_94 = 0;
  _cfg_cc.uStack_90 = 0;
  _cfg_cc.uStack_8c = 0;
  _cfg_cc.uStack_8a = 0x80;
  _cfg_cc.uStack_88 = 0x80;
  _cfg_84.uStack_c = 0;
  uVar2 = *(ushort *)((int)param_2 + 0x10);
  uVar3 = *(ushort *)((int)param_2 + 0x12);
  iVar4 = (uint)(uVar2 >> 7) * 0x20;
  iVar5 = (uint)(uVar3 >> 7) * 0x20;
  pvVar14 = (void *)get_system_heap();
  pvVar14 = (void *)mempool_get_block((RtosHeapPool *)pvVar14,(void *)(iVar4 * iVar5),0);
  if (pvVar14 != 0) {
    pvVar15 = (void *)get_system_heap();
    uVar1 = (uint)uVar3 * (uint)uVar2;
    pvVar15 = (void *)mempool_get_block((RtosHeapPool *)pvVar15,(void *)(uVar1 * 2),0);
    if (pvVar15 != 0) {
      uVar6 = *(uint32_t *)((int)param_2 + 4);
      uVar7 = *(uint32_t *)((int)param_2 + 8);
      uVar8 = *(uint32_t *)((int)param_2 + 0xc);
      _cfg_84.uStack_66 = 0;
      pvVar16 = (void *)(uVar1 + (int)pvVar15);
      iVar17 = (uVar1 >> 1) + (int)pvVar16;
      _cfg_84.uStack_64 = 0;
      _cfg_84.uStack_84 = 0;
      _cfg_84.uStack_62 = 0;
      _cfg_84.uStack_5c = 0;
      _cfg_84.uStack_60 = 0;
      uVar10 = (uint16_t)(((uint)uVar2 + (uint)(uVar2 >> 7) * -0x80 >> 6) << 5);
      uVar11 = (uint16_t)(((uint)uVar3 + (uint)(uVar3 >> 7) * -0x80 >> 2) << 1);
      uVar12 = (uint16_t)iVar4;
      uVar13 = (uint16_t)iVar5;
      _cfg_84.uStack_56 = 1;
      puVar9 = (uint32_t *)(param_1 + 0x38);
      _cfg_84.uStack_54 = 0;
      _cfg_84.uStack_52 = 0;
      _cfg_84.uStack_4e = 0x400;
      _cfg_84.uStack_4c = 0x400;
      _cfg_84.uStack_80 = uVar6;
      _cfg_84.uStack_7c = uVar2;
      _cfg_84.uStack_7a = uVar2;
      _cfg_84.uStack_78 = uVar3;
      _cfg_84.pvStack_74 = pvVar14;
      _cfg_84.uStack_70 = uVar12;
      _cfg_84.uStack_6e = uVar12;
      _cfg_84.uStack_6c = uVar13;
      _cfg_84.uStack_6a = uVar10;
      _cfg_84.uStack_68 = uVar11;
      _cfg_84.uStack_5f = _cfg_84.uStack_60;
      _cfg_84.uStack_58 = _cfg_84.uStack_60;
      _cfg_84.uStack_57 = _cfg_84.uStack_60;
      _cfg_84.uStack_50 = _cfg_84.uStack_56;
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar9), 1);
      iVar4 = param_1 + 4;
      prime_rescon_sched_start_resize((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),(int)(1),(void *)(iVar4),(int *)(&_cfg_84.uStack_84));
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar9), 1, (uint32_t *)(void *)(&_cfg_84.uStack_c), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar9), 1);
      prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),1);
      auStack_116[0] = 0x1c;
      auStack_116[1] = 0x1c;
      auStack_116[2] = 0x1c;
      auStack_116[3] = 0x1c;
      auStack_116[4] = 0x20;
      auStack_116[5] = 0x1c;
      auStack_116[6] = 0x1c;
      auStack_116[7] = 0x1c;
      auStack_116[8] = 0x1c;
      *(uint16_t *)((int)puVar18 + 2) = uVar13;
      *(uint16_t **)((int)puVar18 + 4) = &auStack_116[0];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar14,pvVar14,uVar12,*(uint16_t *)((int)puVar18 + 2), *(uint32_t *)((int)puVar18 + 4));
      *(uint16_t *)((int)puVar18 + 2) = uVar13;
      *(uint16_t **)((int)puVar18 + 4) = &auStack_116[0];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar14,pvVar14,uVar12,*(uint16_t *)((int)puVar18 + 2), *(uint32_t *)((int)puVar18 + 4));
      *(uint16_t *)((int)puVar18 + 2) = uVar13;
      *(uint16_t **)((int)puVar18 + 4) = &auStack_116[0];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar14,pvVar14,uVar12,*(uint16_t *)((int)puVar18 + 2), *(uint32_t *)((int)puVar18 + 4));
      *(uint16_t *)((int)puVar18 + 2) = uVar13;
      *(uint16_t **)((int)puVar18 + 4) = &auStack_116[0];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar14,pvVar14,uVar12,*(uint16_t *)((int)puVar18 + 2), *(uint32_t *)((int)puVar18 + 4));
      *(uint16_t *)((int)puVar18 + 2) = uVar13;
      *(uint16_t **)((int)puVar18 + 4) = &auStack_116[0];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar14,pvVar14,uVar12,*(uint16_t *)((int)puVar18 + 2), *(uint32_t *)((int)puVar18 + 4));
      *(uint16_t *)((int)puVar18 + 2) = uVar13;
      *(uint16_t **)((int)puVar18 + 4) = &auStack_116[0];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar14,pvVar14,uVar12,*(uint16_t *)((int)puVar18 + 2), *(uint32_t *)((int)puVar18 + 4));
      *(uint16_t *)((int)puVar18 + 2) = uVar13;
      *(uint16_t **)((int)puVar18 + 4) = &auStack_116[0];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar14,pvVar14,uVar12,*(uint16_t *)((int)puVar18 + 2), *(uint32_t *)((int)puVar18 + 4));
      *(uint16_t *)((int)puVar18 + 2) = uVar13;
      *(uint16_t **)((int)puVar18 + 4) = &auStack_116[0];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar14,pvVar14,uVar12,*(uint16_t *)((int)puVar18 + 2), *(uint32_t *)((int)puVar18 + 4));
      _cfg_84.uStack_48 = 0;
      _cfg_84.uStack_24 = 0;
      _cfg_84.uStack_2e = 0;
      _cfg_84.uStack_2c = 0;
      _cfg_84.uStack_16 = 0;
      _cfg_84.uStack_18 = 0;
      _cfg_84.uStack_20 = 0;
      _cfg_84.uStack_26 = 0;
      _cfg_84.uStack_1a = 1;
      _cfg_84.uStack_12 = 0x40;
      _cfg_84.uStack_10 = 0x40;
      _cfg_84.pvStack_44 = pvVar14;
      _cfg_84.uStack_40 = uVar12;
      _cfg_84.uStack_3e = uVar12;
      _cfg_84.uStack_3c = uVar13;
      _cfg_84.pvStack_38 = pvVar15;
      _cfg_84.uStack_34 = uVar2;
      _cfg_84.uStack_32 = uVar2;
      _cfg_84.uStack_30 = uVar3;
      _cfg_84.uStack_2a = uVar10;
      _cfg_84.uStack_28 = uVar11;
      _cfg_84.uStack_23 = _cfg_84.uStack_24;
      _cfg_84.uStack_1c = _cfg_84.uStack_24;
      _cfg_84.uStack_1b = _cfg_84.uStack_24;
      _cfg_84.uStack_14 = _cfg_84.uStack_1a;
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar9), 1);
      prime_rescon_sched_start_resize((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),(int)(1),(void *)(iVar4),(int *)(&_cfg_84.uStack_48));
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar9), 1, (uint32_t *)(void *)(&_cfg_84.uStack_c), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar9), 1);
      prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),1);
      if (param_3 == 0) {
        uVar10 = 0x5c;
        uVar11 = 0x24;
      }
      else {
        uVar10 = 0x40;
        if (param_3 == 1) {
          uVar11 = 0x40;
        }
        else {
          uVar10 = 0x24;
          uVar11 = 0x5c;
        }
      }
      *(ushort *)((int)puVar18 + 2) = uVar2;
      *(ushort *)((int)puVar18 + 6) = uVar3;
      *(uint16_t *)((int)puVar18 + 10) = uVar10;
      *(uint16_t *)((int)puVar18 + 0xe) = uVar11;
      aeev_init_and_start_image_pipeline(param_1,uVar6,pvVar15,uVar6,*(uint16_t *)((int)puVar18 + 2), *(uint16_t *)((int)puVar18 + 6),*(uint16_t *)((int)puVar18 + 10), *(uint16_t *)((int)puVar18 + 0xe));
      _cfg_104.uStack_ee = 0;
      _cfg_104.uStack_ec = 0;
      _cfg_e8.uStack_d2 = 0;
      _cfg_e8.uStack_d0 = 0;
      _cfg_cc.uStack_b0 = 0xe8;
      _cfg_cc.uStack_ae = 0xe8;
      _cfg_104.auStack_104[0] = 1;
      _cfg_e8.uStack_e8 = 1;
      _cfg_cc.uStack_ac = uVar2 >> 1;
      _cfg_cc.uStack_aa = uVar3 >> 1;
      _cfg_cc.uStack_a8 = 1;
      _cfg_cc.uStack_a7 = 1;
      _cfg_cc.uStack_c4 = 0x1130001;
      _cfg_cc.uStack_c0 = 0;
      _cfg_104.auStack_104[1] = uVar6;
      _cfg_104.auStack_104[2] = uVar7;
      _cfg_104.auStack_104[3] = uVar8;
      _cfg_104.uStack_f4 = uVar2;
      _cfg_104.uStack_f2 = uVar3;
      _cfg_104.uStack_f0 = uVar2;
      _cfg_e8.pvStack_e4 = pvVar15;
      _cfg_e8.pvStack_e0 = pvVar16;
      _cfg_e8.iStack_dc = iVar17;
      _cfg_e8.uStack_d8 = uVar2;
      _cfg_e8.uStack_d6 = uVar3;
      _cfg_e8.uStack_d4 = uVar2;
      _cfg_cc.iStack_cc = iVar4;
      _cfg_cc.ppuStack_c8 = &_cfg_cc.puStack_b8;
      _cfg_cc.puStack_b8 = &_cfg_104.auStack_104[0];
      _cfg_cc.puStack_b4 = &_cfg_e8.uStack_e8;
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar9), 1);
      rtos_msg_task_send((RtosMsgTask *)(*(int *)(param_1 + 0x30) + 8), &_cfg_cc.iStack_cc, 0x2);
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar9), 1, (uint32_t *)(void *)(&_cfg_84.uStack_c), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar9), 1);
      *puVar18 = uVar6;
      puVar18[1] = uVar7;
      puVar18[2] = uVar8;
      *(ushort *)((int)puVar18 + 0xe) = uVar2;
      *(ushort *)((int)puVar18 + 0x12) = uVar3;
      aeev_send_three_payload_blocks((int)(param_1),(void *)(pvVar15),(void *)(pvVar16),(void *)(iVar17),(uint32_t)(*puVar18),(uint32_t)(puVar18[1]),(uint32_t)(puVar18[2]), (ushort)(*(ushort *)((int)puVar18 + 0xe)),(uint16_t)(*(uint16_t *)((int)puVar18 + 0x12)));
      pvVar16 = (void *)get_system_heap();
      mempool_release_block((RtosHeapPool *)pvVar16,pvVar15);
    }
    pvVar15 = (void *)get_system_heap();
    mempool_release_block((RtosHeapPool *)pvVar15,pvVar14);
  }
  virtual_destructor_free_10428222(&_cfg_cc.iStack_cc,2);
  return;
}

/* @k10d allocate_and_dispatch_three_blocks @ 0x104f4faa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 260_ae_ev_offset_config (unit names are model-proposed)
 * purpose:
 *   Allocates three memory blocks of a computed size, passes them to two handler functions,
 *   then releases them.
 * summary:
 *   The function calculates a block size from two 16-bit fields in param_2 (offsets 0x12
 *   and 0x14) and allocates three blocks of that size from the system heap via
 *   mempool_get_block. If all three allocations succeed, it builds a local struct
 *   containing the pointers and fields from param_2, calls aeev_init_event_queue_struct_104f84b4
 *   with that struct, then calls aeev_init_event_queue_struct_104f8648 with the pointers and an
 *   additional value selected from a table based on param_3 (0x74/0x78/0x7c). Finally, it
 *   releases all three blocks via mempool_release_block. On allocation failure, it releases
 *   any blocks that were successfully obtained.
 * @end */
#include "rtos_heap_pool.h"

void aebuf_allocate_and_dispatch_three_blocks(int param_1,int param_2,int param_3)

{
  uint16_t uVar1;
  uint16_t uVar2;
  void *pvVar3;
  void *pvVar4;
  void *pvVar5;
  void *pvVar6;
  int iVar7;
  uint32_t uVar8;
  uint32_t uVar9;
  uint32_t uVar10;
  int iVar11;
  uint32_t *puVar12;
  uint8_t local_48 [36];
  
  puVar12 = (uint32_t *)local_48;
  pvVar6 = (void *)((uint)*(ushort *)(param_2 + 0x14) * (uint)*(ushort *)(param_2 + 0x12));
  pvVar3 = (void *)get_system_heap();
  pvVar3 = (void *)mempool_get_block(pvVar3,pvVar6,0);
  pvVar4 = (void *)get_system_heap();
  pvVar4 = (void *)mempool_get_block(pvVar4,pvVar6,0);
  pvVar5 = (void *)get_system_heap();
  pvVar6 = (void *)mempool_get_block(pvVar5,pvVar6,0);
  if (pvVar3 != 0) {
    if ((pvVar4 != 0) && (pvVar6 != 0)) {
      uVar8 = *(uint32_t *)(param_2 + 4);
      uVar9 = *(uint32_t *)(param_2 + 8);
      uVar10 = *(uint32_t *)(param_2 + 0xc);
      uVar1 = *(uint16_t *)(param_2 + 0x10);
      uVar2 = *(uint16_t *)(param_2 + 0x12);
      *puVar12 = (uintptr_t)(pvVar3);
      puVar12[1] = (uintptr_t)(pvVar4);
      puVar12[2] = (uintptr_t)(pvVar6);
      *(uint16_t *)((int)puVar12 + 0xe) = uVar1;
      *(uint16_t *)((int)puVar12 + 0x12) = uVar2;
      puVar12[5] = 0;
      puVar12[6] = 0;
      puVar12[7] = 0;
      aeev_init_event_queue_struct_104f84b4(param_1,uVar8,uVar9,uVar10,*puVar12,puVar12[1],puVar12[2],
                   *(ushort *)((int)puVar12 + 0xe),*(uint16_t *)((int)puVar12 + 0x12),puVar12[5],
                   puVar12[6],puVar12[7]);
      iVar7 = get_or_init_sram_buffer_1052c5b8();
      if (param_3 == 2) {
        iVar11 = 0x78;
      }
      else if (param_3 == 3) {
        iVar11 = 0x7c;
      }
      else {
        iVar11 = 0x74;
      }
      uVar8 = *(uint32_t *)(iVar11 + iVar7);
      uVar10 = *(uint32_t *)(param_2 + 8);
      uVar9 = *(uint32_t *)(param_2 + 0xc);
      uVar1 = *(uint16_t *)(param_2 + 0x10);
      uVar2 = *(uint16_t *)(param_2 + 0x12);
      *puVar12 = *(uint32_t *)(param_2 + 4);
      puVar12[1] = uVar10;
      puVar12[2] = uVar9;
      *(uint16_t *)((int)puVar12 + 0xe) = uVar1;
      *(uint16_t *)((int)puVar12 + 0x12) = uVar2;
      puVar12[5] = 0;
      puVar12[6] = 0;
      puVar12[7] = 0;
      puVar12[8] = uVar8;
      aeev_init_event_queue_struct_104f8648(param_1,pvVar3,pvVar4,pvVar6,*puVar12,puVar12[1],puVar12[2],
                   *(ushort *)((int)puVar12 + 0xe),*(uint16_t *)((int)puVar12 + 0x12),puVar12[5],
                   puVar12[6],puVar12[7],(uint16_t *)puVar12[8]);
      pvVar5 = (void *)get_system_heap();
      mempool_release_block(pvVar5,pvVar3);
      pvVar3 = (void *)get_system_heap();
      mempool_release_block(pvVar3,pvVar4);
      pvVar3 = (void *)get_system_heap();
      mempool_release_block(pvVar3,pvVar6);
      return;
    }
    pvVar5 = (void *)get_system_heap();
    mempool_release_block(pvVar5,pvVar3);
  }
  if (pvVar4 != 0) {
    pvVar3 = (void *)get_system_heap();
    mempool_release_block(pvVar3,pvVar4);
  }
  if (pvVar6 != 0) {
    pvVar3 = (void *)get_system_heap();
    mempool_release_block(pvVar3,pvVar6);
  }
  return;
}

/* @k10d call_helper_with_128_128 @ 0x104f4f98
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 260_ae_ev_offset_config (unit names are model-proposed)
 * purpose:
 *   Calls aeev_send_two_param_updates with param_1, param_2, and two 0x80 constants.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   aeev_send_two_param_updates, appending the constant values 0x80 and 0x80 as the third and
 *   fourth parameters. It performs no other operations or side effects. The specific role
 *   of aeev_send_two_param_updates is unknown, so the camera subsystem context cannot be
 *   determined.
 * @end */

void aebuf_call_helper_with_128_128(int param_1,int *param_2)

{
  aeev_send_two_param_updates(param_1,param_2,0x80,0x80);
  return;
}

/* @k10d compute_scaled_pair_and_call @ 0x104f6a68
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 260_ae_ev_offset_config (unit names are model-proposed)
 * purpose:
 *   Selects a pair of shorts from a table based on param_3, scales them by (param_3%3)+2,
 *   and passes the result to a helper.
 * summary:
 *   The function initializes a local struct with several 0x100 and 0 fields. It calls
 *   get_or_init_sram_buffer_1052c5b8 to get a base pointer, then indexes into an array of
 *   pointers at offset 0x80 using param_3/3 to select one of six entries. It reads two
 *   consecutive shorts from the selected entry, multiplies both by (param_3 % 3) + 2,
 *   stores them in the local struct, and finally calls aeev_build_and_send_event_packet_104f87d0
 *   with param_1, param_2, and a pointer to the struct.
 * @end */

void aebuf_compute_scaled_pair_and_call(int param_1,int param_2,uint param_3)

{
  struct {
    uint16_t local_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    short sStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint16_t uStack_c;
    short sStack_a;
  } _cfg_20;
  uint32_t *puVar1;
  int iVar2;
  short sVar3;
  short sVar4;
  _cfg_20.local_20 = 0x100;
  _cfg_20.uStack_1e = 0;
  _cfg_20.uStack_1c = 0;
  _cfg_20.uStack_1a = 0;
  _cfg_20.uStack_18 = 0;
  _cfg_20.uStack_14 = 0;
  _cfg_20.sStack_12 = 0;
  _cfg_20.uStack_10 = 0;
  _cfg_20.uStack_e = 0;
  _cfg_20.sStack_a = 0;
  sVar3 = 0;
  _cfg_20.uStack_16 = 0x100;
  _cfg_20.uStack_c = 0x100;
  sVar4 = 0;
  iVar2 = get_or_init_sram_buffer_1052c5b8();
  puVar1 = *(uint32_t **)(iVar2 + 0x80);
  switch(param_3 / 3) {
  case 0:
    sVar3 = *(short *)*puVar1;
    sVar4 = ((short *)*puVar1)[1];
    break;
  case 1:
    sVar3 = *(short *)puVar1[1];
    sVar4 = ((short *)puVar1[1])[1];
    break;
  case 2:
    sVar3 = *(short *)puVar1[2];
    sVar4 = ((short *)puVar1[2])[1];
    break;
  case 3:
    sVar3 = *(short *)puVar1[3];
    sVar4 = ((short *)puVar1[3])[1];
    break;
  case 4:
    sVar3 = *(short *)puVar1[4];
    sVar4 = ((short *)puVar1[4])[1];
    break;
  case 5:
    sVar3 = *(short *)puVar1[5];
    sVar4 = ((short *)puVar1[5])[1];
  }
  _cfg_20.sStack_a = (short)(param_3 % 3) + 2;
  _cfg_20.sStack_12 = _cfg_20.sStack_a * sVar3;
  _cfg_20.sStack_a = _cfg_20.sStack_a * sVar4;
  aeev_build_and_send_event_packet_104f87d0(param_1,param_2,&_cfg_20.local_20);
  return;
}

/* @k10d configure_image_pipeline_buffers @ 0x104f51c6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 260_ae_ev_offset_config (unit names are model-proposed)
 * @end */
#include "rtos_event_flag.h"
#include "rtos_heap_pool.h"
#include "rtos_msg_task.h"
#include "ae_ev_offset_control_ops.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aebuf_configure_image_pipeline_buffers(int param_1,uint32_t *param_2,int param_3)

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
    aebuf_allocate_and_configure_image_buffers(param_1,param_2,param_3);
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
  aeev_init_event_queue_struct_104f84b4(param_1,uVar16,uVar17,uVar18,*puVar23,puVar23[1],puVar23[2],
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
  aeev_init_event_queue_struct_104f8648(param_1,pvVar10,pvVar11,pvVar13,*puVar23,puVar23[1],puVar23[2],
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
      prime_rescon_sched_start_resize((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),(int)(1),(void *)(iVar8),(int *)(&_cfg_cc.auStack_cc[0]));
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar15), 1, (uint32_t *)(void *)(&_cfg_11.uStack_10), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar15), 1);
      prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),1);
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
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
                   *(uint32_t *)((int)puVar23 + 4));
      *(uint16_t *)((int)puVar23 + 2) = _cfg_90.uStack_84;
      *(uint16_t **)((int)puVar23 + 4) = &auStack_186[12];
      aeev_init_event_struct_and_dispatch_104f827a(param_1,pvVar11,pvVar11,_cfg_90.uStack_88,*(uint16_t *)((int)puVar23 + 2),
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
      prime_rescon_sched_start_resize((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),(int)(1),(void *)(iVar8),(int *)(&_cfg_90.uStack_90));
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar15), 1, (uint32_t *)(void *)(&_cfg_11.uStack_10), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar15), 1);
      prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),1);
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
      imgp_sched_c_start((ImgpEngineScheduler *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x24))),(void *)(iVar9),(int *)(&_cfg_54.uStack_54));
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar15), 1, (uint32_t *)(void *)(&_cfg_11.uStack_10), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar15), 1);
      imgp_sched_c_stop((ImgpEngineScheduler *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)));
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

/* @k10d mark_invalid_pixel_pairs @ 0x104f6b86
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 260_ae_ev_offset_config (unit names are model-proposed)
 * @end */

void aebuf_mark_invalid_pixel_pairs(uint32_t param_1,int *param_2)

{
  int iVar1;
  byte *pbVar2;
  int iVar3;
  byte *pbVar4;
  int iVar5;
  
  compute_scaled_offset_sum(param_2);
  compute_scaled_sum_from_struct(param_2);
  iVar5 = 0;
  if (*(short *)((int)param_2 + 0x12) != 0) {
    do {
      iVar1 = compute_scaled_offset_sum(param_2);
      pbVar2 = (byte *)(iVar1 + iVar5 * ((int)(uint)*(ushort *)(param_2 + 5) >> 1));
      iVar3 = compute_scaled_sum_from_struct(param_2);
      iVar1 = 0;
      pbVar4 = (byte *)(iVar3 + iVar5 * ((int)(uint)*(ushort *)(param_2 + 5) >> 1));
      if ((int)(uint)*(ushort *)(param_2 + 4) >> 1 != 0) {
        do {
          if (DAT_105c3f20[(uint)*pbVar4 + (uint)*pbVar2 * 0x100] != '\x02') {
            *pbVar2 = 0x80;
            *pbVar4 = 0x80;
          }
          pbVar2 = pbVar2 + 1;
          iVar1 = iVar1 + 1;
          pbVar4 = pbVar4 + 1;
        } while (iVar1 < (int)(uint)*(ushort *)(param_2 + 4) >> 1);
      }
      iVar5 = iVar5 + 1;
    } while (iVar5 < (int)(uint)*(ushort *)((int)param_2 + 0x12));
  }
  return;
}

/* @k10d median_smooth_image_rows @ 0x104f673a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 260_ae_ev_offset_config (unit names are model-proposed)
 * purpose:
 *   Applies a 3x3 median-like smoothing filter to interior pixels of a 2D byte image
 *   buffer.
 * summary:
 *   Iterates over rows and columns of a byte array pointed to by *(param_2+4) with stride
 *   *(param_2+0x10). For each interior pixel, it computes the absolute difference between 8
 *   times the center value and the sum of its 8 neighbors. If the difference is below 0x30,
 *   it replaces the pixel with the integer average of the 3x3 neighborhood. The loop skips
 *   the first and last two rows and columns, processing two pixels per iteration in the
 *   inner loop.
 * @end */

/* WARNING: Instruction at (ram,0x104f675e) overlaps instruction at (ram,0x104f675c)
    */

void aebuf_median_smooth_image_rows(uint32_t param_1, int param_2, uint32_t param_x2)

{
  int iVar1;
  short sVar2;
  int iVar3;
  byte *pbVar4;
  byte *pbVar5;
  byte *pbVar6;
  uint uVar7;
  int iStack_3c;
  int iStack_1c;
  int iStack_18;
  
  iVar1 = *(int *)(param_2 + 4);
  uVar7 = (uint)*(ushort *)(param_2 + 0x10);
  iStack_18 = 2;
  iVar3 = *(ushort *)(param_2 + 0x12) - 1;
  if (2 < iVar3) {
    iStack_1c = uVar7 << 1;
    do {
      if (2 < (int)(uVar7 - 1)) {
        pbVar4 = (byte *)(iVar1 + iStack_1c + 2);
        pbVar6 = pbVar4 + -uVar7;
        iStack_3c = uVar7 - 5;
        if (1 < iStack_3c) {
          do {
            sVar2 = (ushort)*pbVar4 * 8 -
                    ((ushort)pbVar6[-1] + (ushort)pbVar6[1] +
                     (ushort)pbVar4[uVar7] + (ushort)pbVar4[1] +
                    (ushort)pbVar4[-1] + (ushort)*pbVar6 +
                    (ushort)pbVar4[uVar7 + 1] + (ushort)pbVar4[uVar7 - 1]);
            if (sVar2 < 0) {
              sVar2 = -sVar2;
            }
            if (sVar2 < 0x30) {
              *pbVar4 = (byte)(((uint)pbVar6[-1] + (uint)*pbVar6 + (uint)pbVar6[1] +
                                (uint)pbVar4[-1] + (uint)*pbVar4 + (uint)pbVar4[1] +
                                (uint)pbVar4[uVar7 - 1] + (uint)pbVar4[uVar7] +
                               (uint)pbVar4[uVar7 + 1]) / 9);
            }
            pbVar5 = pbVar4 + 1;
            sVar2 = (ushort)*pbVar5 * 8 -
                    ((ushort)*pbVar6 + (ushort)pbVar6[2] + (ushort)pbVar5[uVar7] + (ushort)pbVar4[2]
                    + (ushort)*pbVar4 + (ushort)pbVar6[1] +
                      (ushort)pbVar5[uVar7 + 1] + (ushort)pbVar5[uVar7 - 1]);
            if (sVar2 < 0) {
              sVar2 = -sVar2;
            }
            if (sVar2 < 0x30) {
              *pbVar5 = (byte)(((uint)*pbVar6 + (uint)pbVar6[1] + (uint)pbVar6[2] + (uint)*pbVar4 +
                                (uint)*pbVar5 + (uint)pbVar4[2] + (uint)pbVar5[uVar7 - 1] +
                                (uint)pbVar5[uVar7] + (uint)pbVar5[uVar7 + 1]) / 9);
            }
            pbVar4 = pbVar4 + 2;
            pbVar6 = pbVar6 + 2;
            iStack_3c = iStack_3c + -2;
          } while (-1 < iStack_3c);
        }
        for (iStack_3c = iStack_3c + 1; -1 < iStack_3c; iStack_3c = iStack_3c + -1) {
          sVar2 = (ushort)*pbVar4 * 8 -
                  ((ushort)pbVar6[-1] + (ushort)pbVar6[1] +
                   (ushort)pbVar4[uVar7] + (ushort)pbVar4[1] +
                  (ushort)pbVar4[-1] + (ushort)*pbVar6 +
                  (ushort)pbVar4[uVar7 + 1] + (ushort)pbVar4[uVar7 - 1]);
          if (sVar2 < 0) {
            sVar2 = -sVar2;
          }
          if (sVar2 < 0x30) {
            *pbVar4 = (byte)(((uint)pbVar6[-1] + (uint)*pbVar6 + (uint)pbVar6[1] + (uint)pbVar4[-1]
                              + (uint)*pbVar4 + (uint)pbVar4[1] + (uint)pbVar4[uVar7 - 1] +
                              (uint)pbVar4[uVar7] + (uint)pbVar4[uVar7 + 1]) / 9);
          }
          pbVar4 = pbVar4 + 1;
          pbVar6 = pbVar6 + 1;
        }
      }
      iStack_18 = iStack_18 + 1;
      iStack_1c = iStack_1c + uVar7;
    } while (iStack_18 < iVar3);
  }
  return;
}

/* @k10d select_pair_by_two_flags @ 0x104f5130
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 260_ae_ev_offset_config (unit names are model-proposed)
 * purpose:
 *   Selects a pair of 16-bit values from one of six slots in a global struct based on two
 *   bits of param_3, then forwards them to a helper.
 * summary:
 *   Calls get_or_init_sram_buffer_1052c5b8 to obtain a base pointer. Uses bit 31 of param_3
 *   and whether (param_3 & 0x4fffffff) is zero or one to index into offsets 0x84, 0x88,
 *   0x8c, 0x90, 0x94, or 0x98. Reads a pointer at the chosen offset, then dereferences it
 *   to get two 16-bit values (uVar3, uVar4). Passes param_1, param_2, uVar3, and uVar4 to
 *   aeev_send_two_param_updates. The specific camera subsystem is not identifiable from the
 *   available information.
 * @end */

void aebuf_select_pair_by_two_flags(int param_1,int *param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  uint16_t uVar3;
  uint16_t uVar4;
  
  iVar2 = get_or_init_sram_buffer_1052c5b8();
  uVar1 = param_3 & 0x4fffffff;
  if ((param_3 & 0x80000000/*SDRAM*/) == 0x80000000/*SDRAM*/) {
    if (uVar1 != 0) {
      if (uVar1 == 1) {
        uVar3 = **(uint16_t **)(iVar2 + 0x94);
        uVar4 = (*(uint16_t **)(iVar2 + 0x94))[1];
      }
      else {
        uVar3 = **(uint16_t **)(iVar2 + 0x98);
        uVar4 = (*(uint16_t **)(iVar2 + 0x98))[1];
      }
    }
    else {
      uVar3 = **(uint16_t **)(iVar2 + 0x90);
      uVar4 = (*(uint16_t **)(iVar2 + 0x90))[1];
    }
  }
  else if (uVar1 != 0) {
    if (uVar1 == 1) {
      uVar3 = **(uint16_t **)(iVar2 + 0x88);
      uVar4 = (*(uint16_t **)(iVar2 + 0x88))[1];
    }
    else {
      uVar3 = **(uint16_t **)(iVar2 + 0x8c);
      uVar4 = (*(uint16_t **)(iVar2 + 0x8c))[1];
    }
  }
  else {
    uVar3 = **(uint16_t **)(iVar2 + 0x84);
    uVar4 = (*(uint16_t **)(iVar2 + 0x84))[1];
  }
  aeev_send_two_param_updates(param_1,param_2,uVar3,uVar4);
  return;
}
