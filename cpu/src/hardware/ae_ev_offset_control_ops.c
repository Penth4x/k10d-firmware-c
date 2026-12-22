/* AeEvOffsetControlOps (47 flat C AE/EV offset control helpers) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_mgr_288.h"
#include "ae_settings_mgr_277.h"
#include "prime_pipeline_clients.h"
#include "display_channel_manager.h"
#include "imgp_engine_scheduler.h"
#include "prime_sys_irq_driver.h"
#include "prime_isp_sub_20cc_driver.h"
#include "event_dispatcher_ops.h"
#include "ae_ev_offset_control_ops.h"

/* @k10d allocate_and_configure_buffer_regions @ 0x104f6d08
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Allocates a large memory block and configures three sub-regions via a sequence of
 *   helper calls.
 * summary:
 *   Allocates a 0x180000 byte block from the system memory pool. It then performs a series
 *   of configuration operations on three distinct sub-regions (offsets 0, 0xc0000,
 *   0x120000) using helpers eventflag_clr_flg, build_sensor_readout_params,
 *   eventflag_wai_flg, and configure_timer_channel_state. It also executes a nested loop
 *   that processes data within the allocated block using insertion_sort_bytes before
 *   releasing the memory block.
 * @end */
#include "rtos_event_flag.h"
#include "rtos_heap_pool.h"

/* WARNING: Instruction at (ram,0x104f6d4e) overlaps instruction at (ram,0x104f6d4c)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aeev_allocate_and_configure_buffer_regions(int param_1, int param_2, uint32_t param_x2)

{
  struct {
    uint32_t uStack_48;
    void * pvStack_44;
    ushort uStack_40;
    ushort uStack_3e;
    uint16_t uStack_3c;
    void * pvStack_38;
    ushort uStack_34;
    ushort uStack_32;
    uint16_t uStack_30;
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
  } _cfg_48;
  ushort uVar1;
  uint16_t uVar2;
  bool bVar3;
  ushort uVar4;
  uint32_t uVar5;
  uint32_t uVar6;
  uint32_t uVar7;
  int iVar8;
  void *pvVar9;
  uint32_t *puVar10;
  void *pvVar11;
  uint8_t *puVar12;
  uint8_t *puVar13;
  int iVar14;
  int iVar15;
  int iStack_ac;
  int iStack_a8;
  uint8_t auStack_51[9];
  _cfg_48.uStack_c = 0;
  uVar1 = *(ushort *)(param_2 + 0x10);
  uVar2 = *(uint16_t *)(param_2 + 0x12);
  pvVar9 = (void *)get_system_heap();
  pvVar9 = (void *)mempool_get_block(pvVar9,(void *)0x180000,0);
  if (pvVar9 != 0) {
    uVar5 = *(uint32_t *)(param_2 + 4);
    uVar6 = *(uint32_t *)(param_2 + 8);
    uVar7 = *(uint32_t *)(param_2 + 0xc);
    _cfg_48.uStack_18 = 0;
    _cfg_48.uStack_16 = 0;
    _cfg_48.uStack_12 = 0;
    _cfg_48.uStack_10 = 0;
    _cfg_48.uStack_2e = 0;
    _cfg_48.uStack_34 = 0x400;
    _cfg_48.uStack_32 = 0x400;
    _cfg_48.uStack_30 = 0x300;
    _cfg_48.uStack_2a = 0;
    _cfg_48.uStack_24 = 0;
    puVar10 = (uint32_t *)(param_1 + 0x38);
    _cfg_48.uStack_23 = 0;
    _cfg_48.uStack_20 = 0;
    _cfg_48.uStack_1c = 0;
    _cfg_48.uStack_1b = 0;
    _cfg_48.uStack_1a = 0;
    _cfg_48.uStack_14 = 0;
    _cfg_48.uStack_48 = 3;
    _cfg_48.pvStack_44 = (void *)uVar5;
    _cfg_48.uStack_40 = uVar1;
    _cfg_48.uStack_3e = uVar1;
    _cfg_48.uStack_3c = uVar2;
    _cfg_48.pvStack_38 = pvVar9;
    _cfg_48.uStack_2c = _cfg_48.uStack_2e;
    _cfg_48.uStack_28 = _cfg_48.uStack_2a;
    _cfg_48.uStack_26 = _cfg_48.uStack_2a;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar10), 1);
    iVar8 = param_1 + 4;
    prime_rescon_sched_start_resize((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),(int)(1),(void *)(iVar8),(int *)(&_cfg_48.uStack_48));
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar10), 1, (uint32_t *)(void *)(&_cfg_48.uStack_c), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar10), 1);
    prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),1);
    uVar4 = uVar1 >> 1;
    _cfg_48.uStack_2e = 0;
    _cfg_48.uStack_34 = 0x200;
    _cfg_48.uStack_32 = 0x200;
    _cfg_48.uStack_30 = 0x300;
    _cfg_48.uStack_2a = 0;
    _cfg_48.pvStack_44 = (void *)uVar6;
    _cfg_48.uStack_40 = uVar4;
    _cfg_48.uStack_3e = uVar4;
    _cfg_48.uStack_3c = uVar2;
    _cfg_48.pvStack_38 = (void *)((int)pvVar9 + 0xc0000);
    _cfg_48.uStack_2c = _cfg_48.uStack_2e;
    _cfg_48.uStack_28 = _cfg_48.uStack_2a;
    _cfg_48.uStack_26 = _cfg_48.uStack_2a;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar10), 1);
    prime_rescon_sched_start_resize((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),(int)(1),(void *)(iVar8),(int *)(&_cfg_48.uStack_48));
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar10), 1, (uint32_t *)(void *)(&_cfg_48.uStack_c), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar10), 1);
    prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),1);
    _cfg_48.pvStack_44 = (void *)uVar7;
    _cfg_48.pvStack_38 = (void *)((int)pvVar9 + 0x120000);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar10), 1);
    prime_rescon_sched_start_resize((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),(int)(1),(void *)(iVar8),(int *)(&_cfg_48.uStack_48));
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar10), 1, (uint32_t *)(void *)(&_cfg_48.uStack_c), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar10), 1);
    prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),1);
    iStack_a8 = 2;
    iStack_ac = 0x800;
    do {
      puVar12 = (uint8_t *)((int)pvVar9 + iStack_ac + 2);
      puVar13 = (uint8_t *)((int)pvVar9 + iStack_ac + -0x3fe);
      iVar14 = 0x3fd;
      do {
        auStack_51[0] = puVar13[-1];
        auStack_51[1] = *puVar13;
        auStack_51[2] = puVar13[1];
        auStack_51[3] = puVar12[-1];
        auStack_51[4] = *puVar12;
        auStack_51[5] = puVar12[1];
        auStack_51[6] = puVar12[0x3ff];
        auStack_51[7] = puVar12[0x400];
        auStack_51[8] = puVar12[0x401];
        aeev_insertion_sort_bytes(param_1,&auStack_51[0],9);
        puVar13 = puVar13 + 1;
        *puVar12 = auStack_51[4];
        iVar15 = iVar14 + -1;
        bVar3 = 0 < iVar14;
        puVar12 = puVar12 + 1;
        iVar14 = iVar15;
      } while (bVar3 && iVar15 != 0);
      iStack_a8 = iStack_a8 + 1;
      iStack_ac = iStack_ac + 0x400;
    } while (iStack_a8 < 0x2ff);
    _cfg_48.uStack_40 = 0x400;
    _cfg_48.uStack_2e = 0;
    _cfg_48.pvStack_44 = pvVar9;
    _cfg_48.uStack_3e = _cfg_48.uStack_40;
    _cfg_48.uStack_3c = 0x300;
    _cfg_48.pvStack_38 = (void *)uVar5;
    _cfg_48.uStack_34 = uVar1;
    _cfg_48.uStack_32 = uVar1;
    _cfg_48.uStack_30 = uVar2;
    _cfg_48.uStack_2c = _cfg_48.uStack_2e;
    _cfg_48.uStack_2a = _cfg_48.uStack_2e;
    _cfg_48.uStack_28 = _cfg_48.uStack_2e;
    _cfg_48.uStack_26 = _cfg_48.uStack_2e;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar10), 1);
    prime_rescon_sched_start_resize((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),(int)(1),(void *)(iVar8),(int *)(&_cfg_48.uStack_48));
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar10), 1, (uint32_t *)(void *)(&_cfg_48.uStack_c), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar10), 1);
    prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),1);
    _cfg_48.uStack_40 = 0x200;
    _cfg_48.uStack_2e = 0;
    _cfg_48.pvStack_44 = (void *)((int)pvVar9 + 0xc0000);
    _cfg_48.uStack_3e = _cfg_48.uStack_40;
    _cfg_48.uStack_3c = 0x300;
    _cfg_48.pvStack_38 = (void *)uVar6;
    _cfg_48.uStack_34 = uVar4;
    _cfg_48.uStack_32 = uVar4;
    _cfg_48.uStack_30 = uVar2;
    _cfg_48.uStack_2c = _cfg_48.uStack_2e;
    _cfg_48.uStack_2a = _cfg_48.uStack_2e;
    _cfg_48.uStack_28 = _cfg_48.uStack_2e;
    _cfg_48.uStack_26 = _cfg_48.uStack_2e;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar10), 1);
    prime_rescon_sched_start_resize((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),(int)(1),(void *)(iVar8),(int *)(&_cfg_48.uStack_48));
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar10), 1, (uint32_t *)(void *)(&_cfg_48.uStack_c), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar10), 1);
    prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),1);
    _cfg_48.pvStack_44 = (void *)((int)pvVar9 + 0x120000);
    _cfg_48.pvStack_38 = (void *)uVar7;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar10), 1);
    prime_rescon_sched_start_resize((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),(int)(1),(void *)(iVar8),(int *)(&_cfg_48.uStack_48));
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar10), 1, (uint32_t *)(void *)(&_cfg_48.uStack_c), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar10), 1);
    prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),1);
    pvVar11 = (void *)get_system_heap();
    mempool_release_block(pvVar11,pvVar9);
  }
  return;
}

/* @k10d allocate_and_configure_three_buffers_104f7774 @ 0x104f7774
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * @end */
#include "rtos_heap_pool.h"

void aeev_allocate_and_configure_three_buffers_104f7774(int param_1,int param_2,int param_3)

{
  uint16_t uVar1;
  uint16_t uVar2;
  uint uVar3;
  uint uVar4;
  void *pvVar5;
  void *pvVar6;
  void *pvVar7;
  void *pvVar8;
  int iVar9;
  uint32_t uVar10;
  uint32_t uVar11;
  uint32_t uVar12;
  uint32_t *puVar13;
  uint8_t local_78 [36];
  short local_38 [24];
  
  puVar13 = (uint32_t *)local_78;
  pvVar8 = (void *)((uint)*(ushort *)(param_2 + 0x14) * (uint)*(ushort *)(param_2 + 0x12));
  pvVar5 = (void *)get_system_heap();
  pvVar5 = (void *)mempool_get_block(pvVar5,pvVar8,0);
  pvVar6 = (void *)get_system_heap();
  pvVar6 = (void *)mempool_get_block(pvVar6,pvVar8,0);
  pvVar7 = (void *)get_system_heap();
  pvVar8 = (void *)mempool_get_block(pvVar7,pvVar8,0);
  if (pvVar5 != 0) {
    if ((pvVar6 != 0) && (pvVar8 != 0)) {
      uVar10 = *(uint32_t *)(param_2 + 4);
      uVar11 = *(uint32_t *)(param_2 + 8);
      uVar12 = *(uint32_t *)(param_2 + 0xc);
      uVar1 = *(uint16_t *)(param_2 + 0x10);
      uVar2 = *(uint16_t *)(param_2 + 0x12);
      *puVar13 = (uintptr_t)(pvVar5);
      puVar13[1] = (uintptr_t)(pvVar6);
      puVar13[2] = (uintptr_t)(pvVar8);
      *(uint16_t *)((int)puVar13 + 0xe) = uVar1;
      *(uint16_t *)((int)puVar13 + 0x12) = uVar2;
      puVar13[5] = 0;
      puVar13[6] = 0;
      puVar13[7] = 0;
      aeev_init_event_queue_struct_104f84b4(param_1,uVar10,uVar11,uVar12,*puVar13,puVar13[1],puVar13[2],
                   *(ushort *)((int)puVar13 + 0xe),*(uint16_t *)((int)puVar13 + 0x12),puVar13[5],
                   puVar13[6],puVar13[7]);
      iVar9 = get_or_init_sram_buffer_1052c5b8();
      local_38[0] = 0x100;
      local_38[1] = 0;
      local_38[2] = 0;
      local_38[3] = 0;
      local_38[4] = 0;
      local_38[5] = 0x100;
      local_38[6] = 0;
      local_38[7] = 0x100;
      local_38[8] = 0;
      local_38[9] = 0;
      local_38[10] = 0x100;
      local_38[0xb] = 0x100;
      local_38[0xc] = 0x4c;
      local_38[0xd] = 0x96;
      local_38[0xe] = 0x1e;
      local_38[0xf] = 0;
      local_38[0x10] = 0xffd5;
      local_38[0x11] = 0xffab;
      local_38[0x12] = 0x80;
      local_38[0x14] = 0x80;
      local_38[0x13] = 0x100;
      local_38[0x17] = 0x100;
      local_38[0x15] = 0xff95;
      local_38[0x16] = 0xffeb;
      param_3 = param_3 * 2;
      uVar4 = 0;
      do {
        uVar3 = uVar4 + 1 & 0xff;
        local_38[uVar4] =
             (short)((int)local_38[uVar4 + 0xc] *
                     (uint)*(ushort *)(*(int *)(iVar9 + 0x9c) + param_3) >> 8);
        uVar4 = uVar3;
      } while (uVar3 < 3);
      uVar4 = 4;
      do {
        uVar3 = uVar4 + 1 & 0xff;
        local_38[uVar4] =
             (short)((int)local_38[uVar4 + 0xc] *
                     (uint)*(ushort *)(*(int *)(iVar9 + 0xa0) + param_3) >> 8);
        uVar4 = uVar3;
      } while (uVar3 < 7);
      uVar4 = 8;
      do {
        uVar3 = uVar4 + 1 & 0xff;
        local_38[uVar4] =
             (short)((int)local_38[uVar4 + 0xc] *
                     (uint)*(ushort *)(*(int *)(iVar9 + 0xa0) + param_3) >> 8);
        uVar4 = uVar3;
      } while (uVar3 < 0xb);
      uVar10 = *(uint32_t *)(param_2 + 8);
      uVar11 = *(uint32_t *)(param_2 + 0xc);
      uVar1 = *(uint16_t *)(param_2 + 0x10);
      uVar2 = *(uint16_t *)(param_2 + 0x12);
      *puVar13 = *(uint32_t *)(param_2 + 4);
      puVar13[1] = uVar10;
      puVar13[2] = uVar11;
      *(uint16_t *)((int)puVar13 + 0xe) = uVar1;
      *(uint16_t *)((int)puVar13 + 0x12) = uVar2;
      puVar13[5] = 0;
      puVar13[6] = 0;
      puVar13[7] = 0;
      puVar13[8] = (uintptr_t)(local_38);
      aeev_init_event_queue_struct_104f8648(param_1,pvVar5,pvVar6,pvVar8,*puVar13,puVar13[1],puVar13[2],
                   *(ushort *)((int)puVar13 + 0xe),*(uint16_t *)((int)puVar13 + 0x12),puVar13[5],
                   puVar13[6],puVar13[7],(uint16_t *)puVar13[8]);
      pvVar7 = (void *)get_system_heap();
      mempool_release_block(pvVar7,pvVar5);
      pvVar5 = (void *)get_system_heap();
      mempool_release_block(pvVar5,pvVar6);
      pvVar5 = (void *)get_system_heap();
      mempool_release_block(pvVar5,pvVar8);
      return;
    }
    pvVar7 = (void *)get_system_heap();
    mempool_release_block(pvVar7,pvVar5);
  }
  if (pvVar6 != 0) {
    pvVar5 = (void *)get_system_heap();
    mempool_release_block(pvVar5,pvVar6);
  }
  if (pvVar8 != 0) {
    pvVar5 = (void *)get_system_heap();
    mempool_release_block(pvVar5,pvVar8);
  }
  return;
}

/* @k10d allocate_and_init_buffer_struct_104f711e @ 0x104f711e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * @end */
#include "rtos_event_flag.h"
#include "rtos_heap_pool.h"

/* WARNING: Instruction at (ram,0x104f715a) overlaps instruction at (ram,0x104f7158)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aeev_allocate_and_init_buffer_struct_104f711e(int param_1, int param_2, uint32_t param_x2)

{
  struct {
    uint32_t uStack_5c;
    uint32_t uStack_58;
    uint16_t uStack_54;
    void * pvStack_50;
    uint16_t uStack_4c;
    uint16_t uStack_4a;
    uint16_t uStack_48;
    uint16_t uStack_46;
    uint16_t uStack_44;
    uint16_t uStack_42;
    uint16_t uStack_40;
    uint16_t * puStack_3c;
    uint16_t uStack_38;
    uint16_t uStack_36;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint8_t uStack_2c;
    uint32_t uStack_28;
    void * pvStack_24;
    uint32_t uStack_20;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint32_t uStack_c;
  } _cfg_5c;
  ushort uVar1;
  ushort uVar2;
  void *pvVar3;
  void *pvVar4;
  uint32_t *puVar5;
  uint16_t auStack_6e[9];
  uVar1 = *(ushort *)(param_2 + 0x10);
  uVar2 = *(ushort *)(param_2 + 0x12);
  pvVar3 = (void *)get_system_heap();
  pvVar3 = (void *)mempool_get_block(pvVar3,(void *)((uint)uVar1 * (uint)uVar2),0);
  if (pvVar3 != 0) {
    _cfg_5c.uStack_46 = 0;
    _cfg_5c.uStack_44 = 0;
    _cfg_5c.uStack_42 = 0;
    _cfg_5c.uStack_40 = 0;
    _cfg_5c.uStack_2c = 0;
    _cfg_5c.uStack_28 = 0;
    _cfg_5c.uStack_5c = 1;
    _cfg_5c.uStack_58 = *(uint32_t *)(param_2 + 4);
    _cfg_5c.uStack_54 = *(uint16_t *)(param_2 + 0x14);
    _cfg_5c.uStack_4c = *(uint16_t *)(param_2 + 0x10);
    _cfg_5c.uStack_4a = *(uint16_t *)(param_2 + 0x10);
    _cfg_5c.uStack_48 = *(uint16_t *)(param_2 + 0x12);
    auStack_6e[0] = 0xff80;
    auStack_6e[1] = 0xff80;
    auStack_6e[2] = 0xff80;
    auStack_6e[3] = 0xff80;
    auStack_6e[4] = 0x100;
    auStack_6e[5] = 0xff80;
    auStack_6e[6] = 0xff80;
    auStack_6e[7] = 0xff80;
    auStack_6e[8] = 0xff80;
    _cfg_5c.puStack_3c = &auStack_6e[0];
    puVar5 = (uint32_t *)(param_1 + 0x38);
    _cfg_5c.uStack_36 = 0;
    _cfg_5c.uStack_34 = 0;
    _cfg_5c.uStack_32 = 0;
    _cfg_5c.uStack_30 = 0;
    _cfg_5c.uStack_2e = 0;
    _cfg_5c.uStack_38 = 0;
    _cfg_5c.uStack_c = 0;
    _cfg_5c.pvStack_50 = pvVar3;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar5), 1);
    prime_rescon_sched_start_filter_b((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),(int)(0),(char *)(param_1 + 4),(int *)(&_cfg_5c.uStack_5c));
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar5), 1, (uint32_t *)(void *)(&_cfg_5c.uStack_c), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar5), 1);
    prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),0);
    _cfg_5c.uStack_14 = 0;
    _cfg_5c.uStack_12 = 0;
    _cfg_5c.uStack_10 = 0;
    _cfg_5c.uStack_e = 0;
    _cfg_5c.uStack_20 = *(uint32_t *)(param_2 + 4);
    _cfg_5c.uStack_1c = *(uint16_t *)(param_2 + 0x10);
    _cfg_5c.uStack_1a = *(uint16_t *)(param_2 + 0x12);
    _cfg_5c.uStack_18 = *(uint16_t *)(param_2 + 0x10);
    _cfg_5c.uStack_16 = *(uint16_t *)(param_2 + 0x14);
    _cfg_5c.pvStack_24 = pvVar3;
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar5), 1);
    imgp_sched_a_blit_start((ImgpEngineScheduler *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x24))),(char *)(param_1 + 4),(uint32_t *)(&_cfg_5c.pvStack_24));
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar5), 1, (uint32_t *)(void *)(&_cfg_5c.uStack_c), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar5), 1);
    imgp_sched_a_stop((ImgpEngineScheduler *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)));
    pvVar4 = (void *)get_system_heap();
    mempool_release_block(pvVar4,pvVar3);
  }
  return;
}

/* @k10d build_and_send_event_packet_104f83ee @ 0x104f83ee
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Constructs a 0x38-byte event structure on the stack and dispatches it via a queue or
 *   message interface.
 * summary:
 *   The function initializes a local stack buffer with parameters, setting a type field (3,
 *   4, or 5) based on param_5 and param_6. It then calls eventflag_clr_flg,
 *   apply_param_struct_to_object, eventflag_wai_flg, and reset_object_three_fields, passing
 *   the stack buffer and a pointer derived from param_1. The pattern suggests preparing a
 *   message or event for an RTOS queue or IPC mechanism.
 * @end */

#include "rtos_event_flag.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aeev_build_and_send_event_packet_104f83ee(int param_1,uint32_t param_2,uint16_t param_3,uint16_t param_4,int param_5,
                 int param_6,uint32_t param_7)

{
  struct {
    uint32_t uStack_34;
    uint32_t uStack_30;
    uint8_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint32_t uStack_24;
    uint16_t uStack_20;
    uint32_t uStack_1c;
    int iStack_18;
    uint32_t uStack_14;
    int iStack_10;
    uint32_t uStack_c;
  } _cfg_34;
  uint32_t *puVar1;
  if (param_5 == 0) {
    _cfg_34.uStack_34 = 4;
  }
  else if (param_6 == 0) {
    _cfg_34.uStack_34 = 5;
  }
  else {
    _cfg_34.uStack_34 = 3;
  }
  _cfg_34.iStack_18 = param_6;
  puVar1 = (uint32_t *)(param_1 + 0x38);
  _cfg_34.uStack_30 = 0;
  _cfg_34.uStack_2c = 0;
  _cfg_34.uStack_14 = param_7;
  _cfg_34.iStack_10 = param_5;
  _cfg_34.uStack_c = 0;
  _cfg_34.uStack_2a = param_3;
  _cfg_34.uStack_28 = param_3;
  _cfg_34.uStack_26 = param_4;
  _cfg_34.uStack_24 = param_2;
  _cfg_34.uStack_20 = param_3;
  _cfg_34.uStack_1c = param_2;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  prime_resize_dma_sched_start_job((PrimeResizeDmaSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x2c)),(char *)(param_1 + 4),(int *)(&_cfg_34.uStack_34));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)(&_cfg_34.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  prime_resize_dma_sched_stop_job((PrimeResizeDmaSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x2c)));
  return;
}

/* @k10d build_and_send_event_packet_104f87d0 @ 0x104f87d0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Constructs a stack-based event structure from input parameters and dispatches it via a
 *   queue or message interface.
 * summary:
 *   The function initializes a large stack buffer, populating it with fields copied from
 *   param_2 (including 32-bit and 16-bit values) and the pointer param_3. It then calls
 *   eventflag_clr_flg, build_and_send_structured_packet, eventflag_wai_flg, and
 *   configure_timer_channel_state, passing the constructed buffer and a pointer derived
 *   from param_1 (offset 0x38 and 0x28). The pattern suggests preparing a message or event
 *   packet and submitting it to a system handler or queue.
 * @end */

#include "rtos_event_flag.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aeev_build_and_send_event_packet_104f87d0(int param_1,int param_2,void *param_3)

{
  struct {
    uint32_t uStack_74;
    uint32_t uStack_70;
    uint32_t uStack_6c;
    uint32_t uStack_68;
    uint32_t uStack_64;
    uint32_t uStack_60;
    uint32_t uStack_5c;
    uint32_t uStack_58;
    uint32_t uStack_54;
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
    void * pvStack_2c;
    uint8_t uStack_28;
    uint8_t uStack_27;
    uint8_t uStack_26;
    uint8_t uStack_25;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint32_t uStack_1c;
    uint32_t uStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_74;
  uint32_t *puVar1;
  _cfg_74.uStack_64 = 0;
  _cfg_74.uStack_54 = 0;
  _cfg_74.uStack_28 = 0;
  _cfg_74.uStack_27 = 0;
  _cfg_74.uStack_26 = 0;
  _cfg_74.uStack_25 = 0;
  _cfg_74.uStack_24 = 0;
  _cfg_74.uStack_22 = 0;
  _cfg_74.uStack_20 = 0;
  _cfg_74.uStack_1e = 0;
  _cfg_74.uStack_1c = 0;
  _cfg_74.uStack_18 = 0;
  _cfg_74.uStack_14 = 0;
  _cfg_74.uStack_10 = 0;
  _cfg_74.uStack_74 = 0;
  _cfg_74.uStack_70 = *(uint32_t *)(param_2 + 4);
  _cfg_74.uStack_6c = *(uint32_t *)(param_2 + 8);
  _cfg_74.uStack_68 = *(uint32_t *)(param_2 + 0xc);
  _cfg_74.uStack_60 = *(uint32_t *)(param_2 + 4);
  _cfg_74.uStack_5c = *(uint32_t *)(param_2 + 8);
  _cfg_74.uStack_58 = *(uint32_t *)(param_2 + 0xc);
  _cfg_74.uStack_50 = *(uint16_t *)(param_2 + 0x14);
  _cfg_74.uStack_4e = (uint16_t)((int)(uint)*(ushort *)(param_2 + 0x14) >> 1);
  _cfg_74.uStack_4c = *(uint16_t *)(param_2 + 0x14);
  puVar1 = (uint32_t *)(param_1 + 0x38);
  _cfg_74.uStack_4a = (uint16_t)((int)(uint)*(ushort *)(param_2 + 0x14) >> 1);
  _cfg_74.uStack_48 = *(uint16_t *)(param_2 + 0x10);
  _cfg_74.uStack_46 = *(uint16_t *)(param_2 + 0x12);
  _cfg_74.uStack_44 = *(uint16_t *)(param_2 + 0x16);
  _cfg_74.uStack_42 = *(uint16_t *)(param_2 + 0x18);
  _cfg_74.uStack_40 = 0;
  _cfg_74.uStack_3e = 0;
  _cfg_74.uStack_34 = 0;
  _cfg_74.uStack_32 = 0;
  _cfg_74.uStack_30 = 0;
  _cfg_74.uStack_2e = 0;
  _cfg_74.uStack_3c = 0;
  _cfg_74.uStack_3a = 0;
  _cfg_74.uStack_38 = 0;
  _cfg_74.uStack_36 = 0;
  _cfg_74.uStack_c = 0;
  _cfg_74.pvStack_2c = param_3;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  prime_rescon_sched_start_packed((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),(int)(1),(char *)(param_1 + 4),(uint32_t *)(&_cfg_74.uStack_74));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)(&_cfg_74.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),1);
  return;
}

/* @k10d build_and_send_param_block @ 0x104f907e
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Copies a parameter array into a local struct and passes it to a handler function.
 * summary:
 *   The function takes a pointer to a parameter array (param_2) and copies its fields into
 *   a local stack structure, normalizing the first two fields via switch/if chains. It then
 *   calls apply_param_struct_to_object with a pointer from param_1 and the local structure,
 *   followed by calls to eventflag_clr_flg, eventflag_wai_flg, and
 *   reset_object_three_fields. The specific subsystem is not identifiable from the
 *   available callee names.
 * @end */

#include "rtos_event_flag.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aeev_build_and_send_param_block(int param_1,uint32_t *param_2)

{
  struct {
    uint32_t uStack_34;
    uint32_t uStack_30;
    uint8_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint32_t uStack_24;
    uint16_t uStack_20;
    uint32_t uStack_1c;
    uint32_t uStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_34;
  int iVar1;
  uint32_t *puVar2;
  _cfg_34.uStack_34 = 2;
  _cfg_34.uStack_30 = 0;
  switch(*param_2) {
  case 0:
    _cfg_34.uStack_34 = 0;
    break;
  case 1:
    _cfg_34.uStack_34 = 1;
    break;
  case 2:
    _cfg_34.uStack_34 = 2;
    break;
  case 3:
    _cfg_34.uStack_34 = 3;
    break;
  case 4:
    _cfg_34.uStack_34 = 4;
    break;
  case 5:
    _cfg_34.uStack_34 = 5;
  }
  iVar1 = param_2[1];
  if (iVar1 == 0) {
    _cfg_34.uStack_30 = 0;
  }
  else if (iVar1 == 1) {
    _cfg_34.uStack_30 = 1;
  }
  else if (iVar1 == 2) {
    _cfg_34.uStack_30 = 2;
  }
  else if (iVar1 == 3) {
    _cfg_34.uStack_30 = 3;
  }
  _cfg_34.uStack_2c = *(uint8_t *)(param_2 + 2);
  _cfg_34.uStack_2a = *(uint16_t *)((int)param_2 + 10);
  _cfg_34.uStack_28 = *(uint16_t *)(param_2 + 3);
  _cfg_34.uStack_26 = *(uint16_t *)((int)param_2 + 0xe);
  _cfg_34.uStack_24 = param_2[4];
  _cfg_34.uStack_20 = *(uint16_t *)(param_2 + 5);
  _cfg_34.uStack_1c = param_2[6];
  _cfg_34.uStack_18 = param_2[7];
  _cfg_34.uStack_14 = param_2[8];
  _cfg_34.uStack_10 = param_2[9];
  puVar2 = (uint32_t *)(param_1 + 0x2c);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
  prime_resize_dma_sched_start_job((PrimeResizeDmaSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),(char *)(param_1 + 4),(int *)(&_cfg_34.uStack_34));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 1, (uint32_t *)(void *)(&_cfg_34.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
  prime_resize_dma_sched_stop_job((PrimeResizeDmaSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)));
  return;
}

/* @k10d call_function_with_offset_0x10c @ 0x104fa054
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * @end */

void aeev_call_function_with_offset_0x10c(int param_1)

{
  prime_isp_sub20cc_get_ctrl_bit6((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10c)));
  return;
}

/* @k10d call_helper_on_flagged_param @ 0x104f8b7c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Calls a helper with a derived pointer and constants when param_2 matches a magic value
 *   and param_3 has specific bits set.
 * summary:
 *   Checks if param_2 equals 0x80000015 (as a signed int, -0x7fffffeb) and if param_3 has
 *   any of bits 0, 2, 4, or 31 set. If both conditions are true, it calls
 *   invoke_virtual_slot_two_104272e4 with param_1 + 0x14, 0x10c0000, and 0. Returns 0
 *   unconditionally. The role of the callee and the specific meaning of the magic values
 *   are not determinable from the provided context.
 * @end */
#include "async_listener_slot.h"

/* WARNING: Struct "cls_105d40b0": ignoring multiple overlapping fields */

uint32_t aeev_call_helper_on_flagged_param(cls_105d40b0 *param_1,int param_2,uint param_3)

{
  if ((param_2 == -0x7fffffeb) && ((param_3 & 0x80000015/*SDRAM*/) != 0)) {
    async_listener_slot_notify((AsyncListenerSlot *)(AsyncListenerSlot *)&param_1->field_0x14,0x10c0000,0);
  }
  return 0;
}

/* @k10d call_helper_with_two_args_104f8d1a @ 0x104f8d1a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Gets a pointer from get_or_init_singleton_object_1051d40e and passes it with constants
 *   0x12 and 0 to update_camera_state_flags.
 * summary:
 *   The function calls get_or_init_singleton_object_1051d40e to obtain a pointer, then
 *   calls update_camera_state_flags with that pointer, the constant 0x12, and 0. It returns
 *   1. The specific roles of the callees are unknown, so the operation is described
 *   mechanically.
 * @end */

uint32_t aeev_call_helper_with_two_args_104f8d1a(void)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  update_camera_state_flags(pvVar1,0x12,0);
  return 1;
}

/* @k10d cls_105d40b0_delete @ 0x104f8aa0
 * name: verified (structural evidence: stores vtable 0x105d40b0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d40b0 (vtable 0x105d40b0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d40b0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "object_base.h"
#include "irq_dispatcher.h"
#include "async_listener_slot.h"

/* WARNING: Struct "cls_105d40b0": ignoring multiple overlapping fields */

void aeev_cls_105d40b0_delete(cls_105d40b0 *param_1,uint param_2)

{
  if (param_1 != (cls_105d40b0 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d40b0/*ROM*/);
    ((uint32_t *)&(param_1->field_0x4))[0] = (uint32_t)((void *)0x105d40e0/*ROM*/);
    async_listener_slot_delete((AsyncListenerSlot *)(AsyncListenerSlot *)&param_1->field_0x14,2);
    irq_source_slot_delete((IrqSourceSlot *)&param_1->field_0x4,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105d40b0_new @ 0x104f8a40
 * name: verified (structural evidence: heap_alloc(0x2c) when NULL; stores vtable 0x105d40b0; returns param_1)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d40b0 (vtable 0x105d40b0, 0x2c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x2c) when NULL; stores vtable 0x105d40b0; returns param_1
 * @end */
#include "object_base.h"
#include "irq_dispatcher.h"
#include "async_listener_slot.h"

uint32_t * aeev_cls_105d40b0_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x2c), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    irq_source_slot_new((IrqSourceSlot *)((param_1 + 1)));
    *param_1 = 0x105d40b0/*ROM*/;
    param_1[1] = 0x105d40e0/*ROM*/;
    param_1[3] = 0;
    param_1[4] = 0;
    async_listener_slot_new((AsyncListenerSlot *)(AsyncListenerSlot *)((param_1 + 5)));
  }
  return param_1;
}

/* @k10d cls_105d4108_delete @ 0x104f8c76
 * name: verified (structural evidence: stores vtable 0x105d4108 to *this; heap_free(this) under (param_2 & 1))
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d4108 (vtable 0x105d4108): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d4108 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_msg_task.h"

void aeev_cls_105d4108_delete(cls_105d4108 *param_1,uint param_2)

{
  if (param_1 != (cls_105d4108 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d4108/*ROM*/);
    param_1->field_0x4 = 0x105d4140/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[4] = (uint32_t)((void *)0x105d4158/*ROM*/);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x2c), 2);
    rtos_msg_task_delete((RtosMsgTask *)&param_1->field_0x8,0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105d4108_new @ 0x104f8c00
 * name: verified (structural evidence: heap_alloc(0x34) when NULL; stores vtable 0x105d4108; returns param_1)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d4108 (vtable 0x105d4108, 0x34 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x34) when NULL; stores vtable 0x105d4108; returns param_1
 * @end */
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_msg_task.h"

uint32_t * aeev_cls_105d4108_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x34), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 1));
    rtos_msg_task_new((RtosMsgTask *)((param_1 + 2)));
    *param_1 = 0x105d4108/*ROM*/;
    param_1[1] = 0x105d4140/*ROM*/;
    param_1[6] = 0x105d4158/*ROM*/;
    param_1[9] = 0;
    param_1[10] = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)((param_1 + 0xb))));
  }
  return param_1;
}

/* @k10d cls_105d4190_delete @ 0x104f9212
 * name: verified (structural evidence: stores vtable 0x105d4190 to *this; heap_free(this) under (param_2 & 1))
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d4190 (vtable 0x105d4190): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d4190 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "object_base.h"
#include "rtos_mutex.h"
#include "irq_dispatcher.h"

void aeev_cls_105d4190_delete(cls_105d4190 *param_1,uint param_2)

{
  if (param_1 != (cls_105d4190 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d4190/*ROM*/);
    ((uint32_t *)&(param_1->field_0x4))[0] = (uint32_t)((void *)0x105d41c0/*ROM*/);
    rtos_mutex_delete((RtosMutex *)(void *)&param_1->field_0x118, 2);
    irq_dispatcher_delete((IrqDispatcher *)&param_1->field_0x4, 0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105d4190_new @ 0x104f91a4
 * name: verified (structural evidence: heap_alloc(0x120) when NULL; stores vtable 0x105d4190; returns param_1)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d4190 (vtable 0x105d4190, 0x120 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x120) when NULL; stores vtable 0x105d4190; returns param_1
 * @end */
#include "object_base.h"
#include "rtos_mutex.h"
#include "irq_dispatcher.h"

uint32_t * aeev_cls_105d4190_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x120), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    irq_dispatcher_new((IrqDispatcher *)(param_1 + 1));
    *param_1 = 0x105d4190/*ROM*/;
    param_1[1] = 0x105d41c0/*ROM*/;
    param_1[0x42] = 0;
    param_1[0x43] = 0;
    param_1[0x44] = 0;
    param_1[0x45] = 0;
    rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)((param_1 + 0x46))));
  }
  return param_1;
}

/* @k10d copy_struct_and_dispatch @ 0x104f8e72
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Copies a 28-byte structure from param_2 to the stack and passes it to a series of
 *   helper functions.
 * summary:
 *   The function copies 14 fields (28 bytes) from the pointer param_2 into local stack
 *   variables. It then calls eventflag_clr_flg, build_and_send_param_struct_1050584a
 *   (passing the stack data), eventflag_wai_flg, and configure_timer_channel_state. The
 *   specific roles of these callees are unknown, but the pattern suggests a data transfer
 *   or event dispatch operation.
 * @end */

#include "rtos_event_flag.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aeev_copy_struct_and_dispatch(int param_1,int *param_2)

{
  struct {
    uint uStack_38;
    int iStack_34;
    uint16_t uStack_30;
    int iStack_2c;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    int iStack_18;
    uint16_t uStack_14;
    uint8_t uStack_12;
    int iStack_10;
    uint32_t uStack_c;
  } _cfg_38;
  uint32_t *puVar1;
  _cfg_38.uStack_38 = (uint)(*param_2 != 0);
  _cfg_38.iStack_34 = param_2[1];
  _cfg_38.uStack_30 = *(uint16_t *)(param_2 + 2);
  _cfg_38.iStack_2c = param_2[3];
  _cfg_38.uStack_28 = *(uint16_t *)(param_2 + 4);
  _cfg_38.uStack_26 = *(uint16_t *)((int)param_2 + 0x12);
  _cfg_38.uStack_24 = *(uint16_t *)(param_2 + 5);
  _cfg_38.uStack_22 = *(uint16_t *)((int)param_2 + 0x16);
  _cfg_38.uStack_20 = *(uint16_t *)(param_2 + 6);
  _cfg_38.uStack_1e = *(uint16_t *)((int)param_2 + 0x1a);
  _cfg_38.uStack_1c = *(uint16_t *)(param_2 + 7);
  _cfg_38.iStack_18 = param_2[8];
  _cfg_38.uStack_14 = *(uint16_t *)(param_2 + 9);
  _cfg_38.uStack_12 = *(uint8_t *)((int)param_2 + 0x26);
  _cfg_38.iStack_10 = param_2[10];
  puVar1 = (uint32_t *)(param_1 + 0x2c);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  prime_rescon_sched_start_filter_a((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)),(int)(1),(char *)(param_1 + 4),(int *)(&_cfg_38.uStack_38));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)(&_cfg_38.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)),1);
  return;
}

/* @k10d copy_struct_and_dispatch_event @ 0x104f8f64
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Copies a 0x34-byte structure from param_2 to the stack and passes it to a series of
 *   handler functions.
 * summary:
 *   The function copies 26 fields from the structure pointed to by param_2 into local stack
 *   variables. It then calls four helper functions (eventflag_clr_flg,
 *   build_and_send_param_struct_10505a10, eventflag_wai_flg, configure_timer_channel_state)
 *   using pointers derived from param_1 and the copied data. The specific roles of the
 *   helpers and the data structure are not identifiable from the provided context.
 * @end */

#include "rtos_event_flag.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aeev_copy_struct_and_dispatch_event(int param_1,int *param_2)

{
  struct {
    uint uStack_44;
    int iStack_40;
    uint16_t uStack_3c;
    int iStack_38;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    int iStack_24;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint8_t uStack_14;
    int iStack_10;
    uint32_t uStack_c;
  } _cfg_44;
  uint32_t *puVar1;
  _cfg_44.uStack_44 = (uint)(*param_2 != 0);
  _cfg_44.iStack_40 = param_2[1];
  _cfg_44.uStack_3c = *(uint16_t *)(param_2 + 2);
  _cfg_44.iStack_38 = param_2[3];
  _cfg_44.uStack_34 = *(uint16_t *)(param_2 + 4);
  _cfg_44.uStack_32 = *(uint16_t *)((int)param_2 + 0x12);
  _cfg_44.uStack_30 = *(uint16_t *)(param_2 + 5);
  _cfg_44.uStack_2e = *(uint16_t *)((int)param_2 + 0x16);
  _cfg_44.uStack_2c = *(uint16_t *)(param_2 + 6);
  _cfg_44.uStack_2a = *(uint16_t *)((int)param_2 + 0x1a);
  _cfg_44.uStack_28 = *(uint16_t *)(param_2 + 7);
  _cfg_44.iStack_24 = param_2[8];
  _cfg_44.uStack_1e = *(uint16_t *)((int)param_2 + 0x26);
  _cfg_44.uStack_1c = *(uint16_t *)(param_2 + 10);
  _cfg_44.uStack_1a = *(uint16_t *)((int)param_2 + 0x2a);
  _cfg_44.uStack_18 = *(uint16_t *)(param_2 + 0xb);
  _cfg_44.uStack_16 = *(uint16_t *)((int)param_2 + 0x2e);
  _cfg_44.uStack_20 = *(uint16_t *)(param_2 + 9);
  _cfg_44.uStack_14 = *(uint8_t *)(param_2 + 0xc);
  _cfg_44.iStack_10 = param_2[0xd];
  puVar1 = (uint32_t *)(param_1 + 0x2c);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  prime_rescon_sched_start_filter_b((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)),(int)(1),(char *)(param_1 + 4),(int *)(&_cfg_44.uStack_44));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)(&_cfg_44.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)),1);
  return;
}

/* @k10d deactivate_dual_object_pair @ 0x104f9392
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Performs a symmetric teardown sequence on two sub-objects stored at offsets 0x110 and
 *   0x114 of the parent object.
 * summary:
 *   The function calls two unknown setup/flag functions (write_field_at_offset_0x10c,
 *   issue_sequential_channel_commands) on the parent object. It then iterates over two sub-
 *   objects (at +0x110 and +0x114), invoking virtual slots 2 and 3 on each, calling
 *   clear_flag_if_active on each, invoking virtual slot 0 with specific integer arguments
 *   (0x10 and 0x11), and finally invoking virtual slot 1 on each. The symmetric structure
 *   and the use of distinct integer identifiers suggest a cleanup or deactivation routine
 *   for a pair of related components.
 * @end */
#include "ext_irq_pin_driver.h"

uint32_t aeev_deactivate_dual_object_pair(cls_105d4190 *param_1)

{
  int iVar1;
  
  aeev_write_field_at_offset_0x10c(param_1,1);
  aeev_issue_sequential_channel_commands(param_1,0);
  iVar1 = *(int *)(param_1->field_0x110 + 4);
  (((vtbl_entry*)(iVar1))[12].fn)(param_1->field_0x110 + (int)((vtbl_entry*)(iVar1))[12].adj);
  iVar1 = *(int *)(param_1->field_0x110 + 4);
  (((vtbl_entry*)(iVar1))[16].fn)(param_1->field_0x110 + (int)((vtbl_entry*)(iVar1))[16].adj);
  ext_irq_pin_driver_pin_set_input((ExtIrqPinDriver *)(void *)(uintptr_t)(param_1->field_0x110));
  iVar1 = *(int *)(param_1->field_0x114 + 4);
  (((vtbl_entry*)(iVar1))[12].fn)(param_1->field_0x114 + (int)((vtbl_entry*)(iVar1))[12].adj);
  iVar1 = *(int *)(param_1->field_0x114 + 4);
  (((vtbl_entry*)(iVar1))[16].fn)(param_1->field_0x114 + (int)((vtbl_entry*)(iVar1))[16].adj);
  ext_irq_pin_driver_pin_set_input((ExtIrqPinDriver *)(void *)(uintptr_t)(param_1->field_0x114));
  iVar1 = *(int *)(param_1->field_0x110 + 8);
  (((vtbl_entry*)(iVar1))[3].fn)
            (param_1->field_0x110 + 8 + (int)((vtbl_entry*)(iVar1))[3].adj,&param_1->field_0x4,0x10);
  iVar1 = *(int *)(param_1->field_0x114 + 8);
  (((vtbl_entry*)(iVar1))[3].fn)
            (param_1->field_0x114 + 8 + (int)((vtbl_entry*)(iVar1))[3].adj,&param_1->field_0x4,0x11);
  iVar1 = *(int *)(param_1->field_0x110 + 4);
  (((vtbl_entry*)(iVar1))[10].fn)(param_1->field_0x110 + (int)((vtbl_entry*)(iVar1))[10].adj);
  iVar1 = *(int *)(param_1->field_0x114 + 4);
  (((vtbl_entry*)(iVar1))[10].fn)(param_1->field_0x114 + (int)((vtbl_entry*)(iVar1))[10].adj);
  return 1;
}

/* @k10d dispatch_imgp_irq_control @ 0x104f9de2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Dispatches a command ID to a specific image-processor IRQ control routine via a switch
 *   statement.
 * summary:
 *   The function takes a command ID in param_2 and an object pointer in param_1. It
 *   extracts a sub-object pointer from offset 0x108 of param_1 and passes it to one of
 *   several callees based on the command ID. Two callees are explicitly named
 *   imgp_irq_enable and rescon0_irq_enable, indicating this manages interrupts for the
 *   image processor (PRIME) and resource controllers. The return value is the result of the
 *   selected callee, often a boolean status.
 * @end */
#include "asic_irq_regs.h"

/* WARNING: Instruction at (ram,0x104f9dfc) overlaps instruction at (ram,0x104f9dfa)
    */

uint aeev_dispatch_imgp_irq_control(int param_1,uint32_t param_2)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = 0;
  switch(param_2) {
  case 0x80000001/*SDRAM*/:
    uVar1 = prime_sys_irq_read_40128002_209e((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)));
    break;
  case 0x80000002/*SDRAM*/:
    uVar1 = prime_sys_irq_imgp_irq_enable((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)));
    break;
  case 0x80000003/*SDRAM*/:
    uVar1 = prime_sys_irq_read_4000c210_211e((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)));
    break;
  case 0x80000004/*SDRAM*/:
    uVar1 = prime_sys_irq_read_4000c310_2140((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)));
    break;
  case 0x80000005/*SDRAM*/:
    uVar1 = prime_sys_irq_read_4000c410_2162((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)));
    break;
  case 0x80000006/*SDRAM*/:
    uVar1 = prime_sys_irq_read_4000c510_2184((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)));
    break;
  case 0x80000007/*SDRAM*/:
    uVar1 = prime_sys_irq_read_4000c610_2240((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)));
    break;
  case 0x80000008/*SDRAM*/:
    uVar1 = prime_sys_irq_read_4000c710_229e((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)));
    break;
  case 0x80000009/*SDRAM*/:
    uVar1 = prime_sys_irq_read_4000c810_22fc((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)));
    break;
  case 0x8000000a/*SDRAM*/:
    uVar1 = prime_sys_irq_read_40000006_2464((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)));
    break;
  case 0x8000000b/*SDRAM*/:
    uVar1 = prime_sys_irq_read_40004006_248a((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)));
    break;
  case 0x8000000c/*SDRAM*/:
    uVar1 = prime_sys_irq_read_40008006_24b0((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)));
    break;
  case 0x8000000d/*SDRAM*/:
    iVar2 = prime_sys_irq_read_400a0030_2554((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)));
    uVar1 = (uint)(iVar2 != 0);
  case 0x8000001a/*SDRAM*/:
  case 0x8000001b/*SDRAM*/:
LAB_104fa03c:
    break;
  case 0x8000000e/*SDRAM*/:
    uVar1 = prime_sys_irq_read_40030ff4_259e((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)));
    break;
  case 0x8000000f/*SDRAM*/:
    uVar1 = prime_sys_irq_read_40030402_25e4((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)));
    break;
  case 0x80000010/*SDRAM*/:
    uVar1 = prime_sys_irq_read_4003000e_263a((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)));
    break;
  case 0x80000011/*SDRAM*/:
    uVar1 = prime_sys_irq_rescon0_irq_enable((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)));
    break;
  case 0x80000012/*SDRAM*/:
    uVar1 = prime_sys_irq_rescon1_irq_enable((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)));
    break;
  case 0x80000013/*SDRAM*/:
    iVar2 = prime_sys_irq_read_40090004_281c((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)));
    uVar1 = (uint)(iVar2 != 0);
    goto LAB_104fa03c;
  case 0x80000014/*SDRAM*/:
    iVar2 = prime_sys_irq_read_400d0004_286c((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)));
    uVar1 = (uint)(iVar2 != 0);
    goto LAB_104fa03c;
  case 0x80000015/*SDRAM*/:
    uVar1 = prime_sys_irq_rtc_read_reg_pair_0106((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)));
    break;
  case 0x80000016/*SDRAM*/:
    iVar2 = prime_sys_irq_read_400e0014_2964((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)));
    uVar1 = (uint)(iVar2 != 0);
    goto LAB_104fa03c;
  case 0x80000017/*SDRAM*/:
    iVar2 = asic_irq_4007_is_enabled(*(uint32_t *)(param_1 + 0x108));
    uVar1 = (uint)(iVar2 != 0);
    goto LAB_104fa03c;
  case 0x80000018/*SDRAM*/:
    uVar1 = asic_irq_4005_get_mask(*(uint32_t *)(param_1 + 0x108));
    break;
  case 0x80000019/*SDRAM*/:
    uVar1 = asic_irq_4004_get_mask(*(uint32_t *)(param_1 + 0x108));
    goto LAB_104fa03c;
  default:
    uVar1 = 0;
    goto LAB_104fa03c;
  }
  return uVar1;
}

/* @k10d dispatch_three_event_types @ 0x104f8d78
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Dispatches one of three event types (0x10f0001-3) to a specific handler and a virtual
 *   object method.
 * summary:
 *   Checks the event type in param_2[2] and branches to one of three handlers
 *   (copy_struct_and_dispatch, copy_struct_and_dispatch_event, build_and_send_param_block)
 *   based on the value. In each branch, it calls get_or_init_singleton_object_1051d40e and
 *   update_camera_state_flags with a specific index (1, 2, or 3), then invokes a virtual
 *   method (slot 2) on the object pointed to by *param_2, passing the event type and
 *   param_2[3]. Finally, it calls update_camera_state_flags with index 0 to signal
 *   completion or reset state.
 * @end */

void aeev_dispatch_three_event_types(cls_105d4108 *param_1,int *param_2)

{
  int iVar1;
  void *pvVar2;
  
  if (param_2 != (int *)0x0) {
    iVar1 = param_2[2];
    if (iVar1 == 0x10f0001) {
      pvVar2 = (void *)get_or_init_singleton_object_1051d40e();
      update_camera_state_flags(pvVar2,0x12,1);
      aeev_copy_struct_and_dispatch((int)(param_1),(int *)(param_2[1]));
      iVar1 = *(int *)*param_2;
      (((vtbl_entry*)(iVar1))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar1))[2].adj,0x10f0001,param_2[3]);
    }
    else if (iVar1 == 0x10f0002) {
      pvVar2 = (void *)get_or_init_singleton_object_1051d40e();
      update_camera_state_flags(pvVar2,0x12,2);
      aeev_copy_struct_and_dispatch_event((int)(param_1),(int *)(param_2[1]));
      iVar1 = *(int *)*param_2;
      (((vtbl_entry*)(iVar1))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar1))[2].adj,0x10f0002,param_2[3]);
    }
    else if (iVar1 == 0x10f0003) {
      pvVar2 = (void *)get_or_init_singleton_object_1051d40e();
      update_camera_state_flags(pvVar2,0x12,3);
      aeev_build_and_send_param_block((int)(param_1),(uint32_t *)(param_2[1]));
      iVar1 = *(int *)*param_2;
      (((vtbl_entry*)(iVar1))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar1))[2].adj,0x10f0003,param_2[3]);
    }
    pvVar2 = (void *)get_or_init_singleton_object_1051d40e();
    update_camera_state_flags(pvVar2,0x12,0);
  }
  return;
}

/* @k10d empty_stub_104f7eb4 @ 0x104f7eb4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 261_ae_ev_offset_control (address-natural: after allocate_and_configure_three_buffers_104f7774 0x104f7774)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void aeev_empty_stub_104f7eb4(void)

{
  return;
}

/* @k10d empty_stub_104f8d36 @ 0x104f8d36
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 261_ae_ev_offset_control (address-natural: after call_helper_with_two_args_104f8d1a 0x104f8d1a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t aeev_empty_stub_104f8d36(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_104f949e @ 0x104f949e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 261_ae_ev_offset_control (address-natural: after deactivate_dual_object_pair 0x104f9392)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t aeev_empty_stub_104f949e(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d filter_3x3_pixels_by_threshold @ 0x104f8954
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Applies a 3x3 neighborhood filter to a 2D byte array, replacing pixels where the
 *   absolute difference from the mean of 8 neighbors is below a threshold.
 * summary:
 *   Iterates over rows and columns of a 2D byte buffer (param_2) with dimensions param_3 x
 *   param_4. For each interior pixel, it calculates the absolute difference between the
 *   pixel value times 8 and the sum of its 8 surrounding neighbors. If this difference is
 *   less than param_5, it calls insertion_sort_bytes with the 3x3 neighborhood data and
 *   updates the current pixel with the center value from the local stack buffer. This is a
 *   classic median or mean-based noise reduction or edge detection filter.
 * @end */

void aeev_filter_3x3_pixels_by_threshold(uint32_t param_1,int param_2,int param_3,int param_4,short param_5)

{
  struct {
    byte bStack_11;
    byte bStack_10;
    byte bStack_f;
    byte bStack_e;
    byte bStack_d;
    byte bStack_c;
    byte bStack_b;
    byte bStack_a;
    byte bStack_9;
  } _cfg_11;
  bool bVar1;
  short sVar2;
  byte *pbVar3;
  byte *pbVar4;
  int iVar5;
  int iVar6;
  int iStack_2c;
  int iStack_28;
  iStack_28 = 2;
  if (2 < param_4 + -1) {
    iStack_2c = param_3 << 1;
    do {
      pbVar3 = (byte *)(param_2 + iStack_2c + 2);
      if (2 < param_3 + -1) {
        pbVar4 = pbVar3 + -param_3;
        iVar5 = param_3 + -3;
        do {
          _cfg_11.bStack_11 = pbVar4[-1];
          sVar2 = (ushort)*pbVar3 * 8 -
                  ((ushort)pbVar4[1] + (ushort)_cfg_11.bStack_11 +
                   (ushort)pbVar3[param_3] + (ushort)pbVar3[1] +
                  (ushort)pbVar3[-1] + (ushort)*pbVar4 +
                  (ushort)pbVar3[param_3 + 1] + (ushort)pbVar3[param_3 + -1]);
          if (sVar2 < 0) {
            sVar2 = -sVar2;
          }
          if (sVar2 < param_5) {
            _cfg_11.bStack_10 = *pbVar4;
            _cfg_11.bStack_f = pbVar4[1];
            _cfg_11.bStack_e = pbVar3[-1];
            _cfg_11.bStack_d = *pbVar3;
            _cfg_11.bStack_c = pbVar3[1];
            _cfg_11.bStack_b = pbVar3[param_3 + -1];
            _cfg_11.bStack_a = pbVar3[param_3];
            _cfg_11.bStack_9 = pbVar3[param_3 + 1];
            aeev_insertion_sort_bytes(param_1,&_cfg_11.bStack_11,9);
            *pbVar3 = _cfg_11.bStack_d;
          }
          pbVar3 = pbVar3 + 1;
          iVar6 = iVar5 + -1;
          bVar1 = 0 < iVar5;
          pbVar4 = pbVar4 + 1;
          iVar5 = iVar6;
        } while (bVar1 && iVar6 != 0);
      }
      iStack_28 = iStack_28 + 1;
      iStack_2c = iStack_2c + param_3;
    } while (iStack_28 < param_4 + -1);
  }
  return;
}

/* @k10d hw_irq_source_demux @ 0x104f94a0
 * name: verified (structural evidence: d313: decompile switch; vector n -> source n-16 (vec31 src 0xf, vec35 0x13, vec39/40 0x17/0x18, vec41 0x19))
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Per-interrupt-source dispatcher: source 0x10..0x1c -> its status reader/poster (0x13
 *   image processor, 0x17/0x18 resolution converters, 0x19 watch counter ...).
 * summary:
 *   VERIFIED: d313: decompile switch; vector n -> source n-16 (vec31 src 0xf, vec35 0x13,
 *   vec39/40 0x17/0x18, vec41 0x19)
 * @end */
#include "asic_irq_handlers.h"

uint32_t aeev_hw_irq_source_demux(cls_105d4190 *param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  switch(param_2) {
  case 0x10:
    uVar1 = edsp_call_helper_with_fixed_args_104fb03c(param_1);
    break;
  case 0x11:
    uVar1 = edsp_call_helper_with_fixed_args_104fb04c(param_1);
  default:
    break;
  case 0x12:
    uVar1 = edsp_clock_tick_post_a(param_1);
    break;
  case 0x13:
    uVar1 = edsp_imgp_irq_post(param_1);
    break;
  case 0x14:
    uVar1 = edsp_clock_tick_post_c(param_1);
    break;
  case 0x15:
    uVar1 = edsp_check_and_acknowledge_irq_source_104fac34(param_1);
    break;
  case 0x16:
    uVar1 = edsp_poll_three_irq_status_words(param_1);
    break;
  case 0x17:
    uVar1 = edsp_rescon0_irq_post(param_1);
    break;
  case 0x18:
    uVar1 = edsp_rescon1_irq_post(param_1);
    break;
  case 0x19:
    uVar1 = asic_irq_handle_watch_counter(param_1);
    break;
  case 0x1a:
    uVar1 = asic_irq_handle_400d(param_1);
    break;
  case 0x1b:
    uVar1 = asic_irq_handle_rtc(param_1);
    break;
  case 0x1c:
    uVar1 = asic_irq_handle_400e(param_1);
    break;
  case 0x1f:
    asic_irq_handle_4004(param_1);
    asic_irq_handle_4005(param_1);
    uVar1 = asic_irq_handle_4007(param_1);
  }
  return uVar1;
}

/* @k10d init_and_start_image_pipeline @ 0x104f7eba
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Initializes a pipeline control block with default parameters and triggers the image
 *   processing start sequence.
 * summary:
 *   The function sets up a local configuration structure on the stack, initializing several
 *   fields to 0x80 and others to 0 or 1. It writes this configuration into the object at
 *   param_1 + 0x38 via eventflag_clr_flg. It then calls imgp_c_program_and_start, passing a
 *   pointer from param_1 + 0x24 and the stack configuration, which suggests programming and
 *   starting an image processing unit (likely the PRIME DSP). Finally, it calls
 *   eventflag_wai_flg and imgp_c_start_and_ack, likely for cleanup or status updates.
 * @end */

#include "rtos_event_flag.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aeev_init_and_start_image_pipeline(int param_1,uint32_t param_2,void *param_3,uint32_t param_4,uint16_t param_5
                 ,uint16_t param_6,uint16_t param_7,uint16_t param_8)

{
  struct {
    uint32_t uStack_4c;
    uint16_t uStack_48;
    uint16_t uStack_46;
    uint16_t uStack_44;
    uint16_t uStack_42;
    uint16_t uStack_40;
    uint32_t uStack_3c;
    void * pvStack_38;
    uint32_t uStack_34;
    uint32_t uStack_30;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint8_t uStack_14;
    uint8_t uStack_13;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_4c;
  uint32_t *puVar1;
  _cfg_4c.uStack_30 = 0;
  _cfg_4c.uStack_28 = 0x80;
  _cfg_4c.uStack_26 = 0x80;
  _cfg_4c.uStack_24 = 0x80;
  _cfg_4c.uStack_22 = 0x80;
  _cfg_4c.uStack_20 = 0x80;
  _cfg_4c.uStack_1e = 0x80;
  _cfg_4c.uStack_1c = 0x80;
  _cfg_4c.uStack_1a = 0x80;
  _cfg_4c.uStack_14 = 0;
  _cfg_4c.uStack_13 = 1;
  _cfg_4c.uStack_4c = 2;
  _cfg_4c.uStack_48 = param_5;
  _cfg_4c.uStack_44 = param_5;
  _cfg_4c.uStack_42 = param_5;
  _cfg_4c.uStack_40 = param_5;
  _cfg_4c.uStack_18 = 0;
  _cfg_4c.uStack_16 = 0;
  _cfg_4c.uStack_2c = param_7;
  puVar1 = (uint32_t *)(param_1 + 0x38);
  _cfg_4c.uStack_10 = 0;
  _cfg_4c.uStack_46 = param_6;
  _cfg_4c.uStack_2a = param_8;
  _cfg_4c.uStack_c = 0;
  _cfg_4c.uStack_3c = param_2;
  _cfg_4c.pvStack_38 = param_3;
  _cfg_4c.uStack_34 = param_4;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  imgp_sched_c_start((ImgpEngineScheduler *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x24))),(char *)(param_1 + 4),(int *)(&_cfg_4c.uStack_4c));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)(&_cfg_4c.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  imgp_sched_c_stop((ImgpEngineScheduler *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)));
  return;
}

/* @k10d init_event_queue_struct_104f84b4 @ 0x104f84b4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Initializes a queue control block on the stack and registers it with a queue management
 *   subsystem.
 * summary:
 *   The function constructs a large structure on the stack (auStack_8c[0]) containing fixed
 *   constants (0x100, 0x167, 0xfe99) and copies parameters into specific fields. It then
 *   calls eventflag_clr_flg, build_and_send_structured_packet, eventflag_wai_flg, and
 *   configure_timer_channel_state, passing pointers to the stack structure and fields from
 *   param_1 (offsets 0x28 and 0x38). The pattern of initializing a block with a pointer to
 *   a constant table (_DAT_105a2af0) and calling a sequence of setup/teardown functions
 *   suggests the creation and registration of a kernel object, likely a message queue or
 *   event queue, given the REALOS context.
 * @end */

#include "rtos_event_flag.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aeev_init_event_queue_struct_104f84b4(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5,uint32_t param_6,uint32_t param_7,ushort param_8,
                 uint16_t param_9,int param_10,int param_11,int param_12)

{
  struct {
    uint32_t uStack_74;
    uint32_t uStack_70;
    uint32_t uStack_6c;
    uint32_t uStack_68;
    uint32_t uStack_64;
    uint32_t uStack_60;
    uint32_t uStack_5c;
    uint32_t uStack_58;
    uint32_t uStack_54;
    ushort uStack_50;
    uint16_t uStack_4e;
    ushort uStack_4c;
    ushort uStack_4a;
    ushort uStack_48;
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
    uint8_t uStack_28;
    uint8_t uStack_27;
    uint8_t uStack_26;
    uint8_t uStack_25;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    int iStack_1c;
    int iStack_18;
    int iStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_74;
  uint32_t *puVar1;
  uint16_t auStack_8c[12];
  _cfg_74.uStack_54 = 0;
  _cfg_74.uStack_1e = 0;
  _cfg_74.uStack_10 = 0;
  _cfg_74.uStack_74 = 1;
  _cfg_74.uStack_64 = 0;
  _cfg_74.uStack_60 = param_5;
  _cfg_74.uStack_5c = param_6;
  _cfg_74.uStack_25 = 0;
  _cfg_74.uStack_58 = param_7;
  _cfg_74.uStack_50 = param_8;
  _cfg_74.uStack_44 = 0;
  _cfg_74.uStack_42 = 0;
  _cfg_74.uStack_40 = 0;
  _cfg_74.uStack_4e = (uint16_t)((int)(uint)param_8 >> 1);
  _cfg_74.uStack_3e = 0;
  _cfg_74.uStack_4c = param_8;
  _cfg_74.uStack_4a = param_8;
  _cfg_74.uStack_48 = param_8;
  _cfg_74.uStack_34 = 0;
  _cfg_74.uStack_32 = 0;
  _cfg_74.uStack_30 = 0;
  _cfg_74.uStack_46 = param_9;
  _cfg_74.uStack_28 = param_10 != 0;
  _cfg_74.uStack_2e = 0;
  _cfg_74.uStack_27 = param_11 != 0;
  _cfg_74.uStack_26 = param_12 != 0;
  _cfg_74.uStack_22 = 1;
  _cfg_74.uStack_20 = 2;
  _cfg_74.uStack_24 = 0;
  _cfg_74.iStack_1c = param_10;
  _cfg_74.iStack_18 = param_11;
  _cfg_74.iStack_14 = param_12;
  auStack_8c[0] = 0x100;
  auStack_8c[1] = 0;
  auStack_8c[2] = 0x167;
  auStack_8c[3] = 0xfe99;
  auStack_8c[4] = 0x100;
  auStack_8c[5] = 0xffa8;
  auStack_8c[6] = 0xff49;
  auStack_8c[7] = 0x10f;
  auStack_8c[8] = 0x100;
  auStack_8c[9] = 0x1c6;
  auStack_8c[10] = 0;
  auStack_8c[11] = 0xfe3a;
  _cfg_74.puStack_2c = &auStack_8c[0];
  _cfg_74.uStack_c = 0;
  puVar1 = (uint32_t *)(param_1 + 0x38);
  _cfg_74.uStack_3c = 0;
  _cfg_74.uStack_3a = 0;
  _cfg_74.uStack_38 = 0;
  _cfg_74.uStack_36 = 0;
  _cfg_74.uStack_70 = param_2;
  _cfg_74.uStack_6c = param_3;
  _cfg_74.uStack_68 = param_4;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  prime_rescon_sched_start_packed((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),(int)(1),(char *)(param_1 + 4),(uint32_t *)(&_cfg_74.uStack_74));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)(&_cfg_74.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),1);
  return;
}

/* @k10d init_event_queue_struct_104f8648 @ 0x104f8648
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Initializes a large stack-based event or message structure and registers it with a
 *   queue manager.
 * summary:
 *   The function populates a local stack buffer with a mix of zeroed fields, constants
 *   (0x4d, 0x97, 0x100), and values derived from the 13 input parameters. It then calls
 *   four helper functions (eventflag_clr_flg, build_and_send_structured_packet,
 *   eventflag_wai_flg, configure_timer_channel_state) passing pointers to the object at
 *   param_1 and the initialized stack buffer. The pattern of zeroing fields and passing a
 *   pointer to a manager suggests initialization of a kernel object, likely a message queue
 *   or event structure, given the REALOS context.
 * @end */

#include "rtos_event_flag.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aeev_init_event_queue_struct_104f8648(int param_1,void *param_2,void *param_3,void *param_4,uint32_t param_5, uint32_t param_6,uint32_t param_7,ushort param_8,uint16_t param_9, int param_10,int param_11,int param_12,uint16_t *param_13)

{
  struct {
    uint32_t uStack_74;
    void * pvStack_70;
    void * pvStack_6c;
    void * pvStack_68;
    uint32_t uStack_64;
    uint32_t uStack_60;
    uint32_t uStack_5c;
    uint32_t uStack_58;
    uint32_t uStack_54;
    ushort uStack_50;
    ushort uStack_4e;
    ushort uStack_4c;
    uint16_t uStack_4a;
    ushort uStack_48;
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
    uint8_t uStack_28;
    uint8_t uStack_27;
    uint8_t uStack_26;
    uint8_t uStack_25;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    int iStack_1c;
    int iStack_18;
    int iStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_74;
  uint32_t *puVar1;
  uint16_t auStack_8c[12];
  _cfg_74.uStack_54 = 0;
  _cfg_74.uStack_1e = 0;
  _cfg_74.uStack_10 = 0;
  _cfg_74.uStack_74 = 6;
  _cfg_74.uStack_64 = 0;
  _cfg_74.uStack_60 = param_5;
  _cfg_74.uStack_5c = param_6;
  _cfg_74.uStack_25 = 0;
  _cfg_74.uStack_58 = param_7;
  _cfg_74.uStack_50 = param_8;
  _cfg_74.uStack_44 = 0;
  _cfg_74.uStack_42 = 0;
  _cfg_74.uStack_40 = 0;
  _cfg_74.uStack_4a = (uint16_t)((int)(uint)param_8 >> 1);
  _cfg_74.uStack_3e = 0;
  _cfg_74.uStack_4e = param_8;
  _cfg_74.uStack_4c = param_8;
  _cfg_74.uStack_48 = param_8;
  _cfg_74.uStack_34 = 0;
  _cfg_74.uStack_32 = 0;
  _cfg_74.uStack_30 = 0;
  _cfg_74.uStack_46 = param_9;
  _cfg_74.uStack_28 = param_10 != 0;
  _cfg_74.uStack_2e = 0;
  _cfg_74.uStack_27 = param_11 != 0;
  _cfg_74.uStack_26 = param_12 != 0;
  _cfg_74.uStack_22 = 1;
  _cfg_74.uStack_20 = 2;
  _cfg_74.uStack_24 = 0;
  _cfg_74.iStack_1c = param_10;
  _cfg_74.iStack_18 = param_11;
  _cfg_74.iStack_14 = param_12;
  auStack_8c[0] = 0x4d;
  auStack_8c[1] = 0x97;
  auStack_8c[2] = 0x1c;
  auStack_8c[3] = 0;
  auStack_8c[4] = 0;
  auStack_8c[5] = 0;
  auStack_8c[6] = 0;
  auStack_8c[7] = 0x100;
  auStack_8c[8] = 0;
  auStack_8c[9] = 0;
  auStack_8c[10] = 0;
  auStack_8c[11] = 0x100;
  if (param_13 == (uint16_t *)0x0) {
    param_13 = &auStack_8c[0];
  }
  _cfg_74.uStack_c = 0;
  puVar1 = (uint32_t *)(param_1 + 0x38);
  _cfg_74.puStack_2c = param_13;
  _cfg_74.uStack_3c = 0;
  _cfg_74.uStack_3a = 0;
  _cfg_74.uStack_38 = 0;
  _cfg_74.uStack_36 = 0;
  _cfg_74.pvStack_70 = param_2;
  _cfg_74.pvStack_6c = param_3;
  _cfg_74.pvStack_68 = param_4;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  prime_rescon_sched_start_packed((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),(int)(1),(char *)(param_1 + 4),(uint32_t *)(&_cfg_74.uStack_74));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)(&_cfg_74.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),1);
  return;
}

/* @k10d init_event_struct_and_dispatch_104f827a @ 0x104f827a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * @end */

#include "rtos_event_flag.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aeev_init_event_struct_and_dispatch_104f827a(int param_1,void *param_2,void *param_3,uint16_t param_4,uint16_t param_5, uint32_t param_6)

{
  struct {
    uint32_t uStack_38;
    void * pvStack_34;
    uint16_t uStack_30;
    void * pvStack_2c;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint32_t uStack_18;
    uint16_t uStack_14;
    uint8_t uStack_12;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_38;
  uint32_t *puVar1;
  _cfg_38.uStack_12 = 0;
  _cfg_38.uStack_38 = 0;
  _cfg_38.uStack_24 = param_5;
  _cfg_38.uStack_22 = 0;
  _cfg_38.uStack_20 = 0;
  _cfg_38.uStack_1e = 0;
  _cfg_38.uStack_1c = 0;
  _cfg_38.uStack_14 = 0;
  _cfg_38.uStack_10 = 0;
  puVar1 = (uint32_t *)(param_1 + 0x38);
  _cfg_38.uStack_18 = param_6;
  _cfg_38.uStack_c = 0;
  _cfg_38.pvStack_34 = param_2;
  _cfg_38.uStack_30 = param_4;
  _cfg_38.pvStack_2c = param_3;
  _cfg_38.uStack_28 = param_4;
  _cfg_38.uStack_26 = param_4;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  prime_rescon_sched_start_filter_a((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),(int)(1),(char *)(param_1 + 4),(int *)(&_cfg_38.uStack_38));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)(&_cfg_38.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),1);
  return;
}

/* @k10d init_event_struct_and_dispatch_104f8314 @ 0x104f8314
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Initializes a struct at param_1+0x38 with provided parameters and triggers a sequence
 *   of handler calls.
 * summary:
 *   The function writes a local stack buffer containing the input parameters (param_2
 *   through param_12) into the struct pointed to by param_1+0x38. It then calls
 *   eventflag_clr_flg, build_and_send_param_struct_10505a10, eventflag_wai_flg, and
 *   configure_timer_channel_state in sequence, passing the struct pointer and the value at
 *   param_1+0x28. The specific roles of these callees are unknown, but the pattern suggests
 *   event creation or state initialization followed by notification or processing.
 * @end */

#include "rtos_event_flag.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aeev_init_event_struct_and_dispatch_104f8314(int param_1,uint32_t param_2,void *param_3,uint16_t param_4,uint16_t param_5
                 ,uint32_t param_6,uint16_t param_7,uint16_t param_8,uint16_t param_9,
                 uint16_t param_10,char param_11,uint16_t param_12)

{
  struct {
    uint uStack_44;
    uint32_t uStack_40;
    uint16_t uStack_3c;
    void * pvStack_38;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint32_t uStack_24;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint8_t uStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_44;
  uint32_t *puVar1;
  _cfg_44.uStack_14 = 0;
  _cfg_44.uStack_10 = 0;
  _cfg_44.uStack_44 = (uint)(param_11 != '\0');
  _cfg_44.uStack_30 = param_5;
  _cfg_44.uStack_1e = param_7;
  _cfg_44.uStack_1c = param_8;
  puVar1 = (uint32_t *)(param_1 + 0x38);
  _cfg_44.uStack_1a = param_9;
  _cfg_44.uStack_18 = param_10;
  _cfg_44.uStack_2e = 0;
  _cfg_44.uStack_2c = 0;
  _cfg_44.uStack_2a = 0;
  _cfg_44.uStack_28 = 0;
  _cfg_44.uStack_24 = param_6;
  _cfg_44.uStack_16 = param_12;
  _cfg_44.uStack_20 = 0;
  _cfg_44.uStack_c = 0;
  _cfg_44.uStack_40 = param_2;
  _cfg_44.uStack_3c = param_4;
  _cfg_44.pvStack_38 = param_3;
  _cfg_44.uStack_34 = param_4;
  _cfg_44.uStack_32 = param_4;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  prime_rescon_sched_start_filter_b((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),(int)(0),(char *)(param_1 + 4),(int *)(&_cfg_44.uStack_44));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)(&_cfg_44.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),0);
  return;
}

/* @k10d init_object_from_config @ 0x104f9270
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Initializes object fields at offsets 0x108-0x118 by reading values from a configuration
 *   source and registering sub-objects.
 * summary:
 *   The function calls forward_three_args_to_helper_10459d64 to initialize a sub-structure
 *   at offset 0x118. It retrieves a pointer via get_or_init_sram_buffer_104277bc and reads
 *   four values (keys 0xbb, 0xbc, 10, 0xb) using read_table_entry_field, storing them at
 *   offsets 0x108, 0x10c, 0x110, and 0x114. It then obtains another object via
 *   irq_dispatch_prologue and calls irq_table_register_slot twelve times with keys
 *   0x12-0x1f, passing the address of param_1+4 as the third argument. Returns 1 on
 *   success.
 * @end */
#include "rtos_mutex.h"
#include "irq_dispatcher.h"
#include "service_registry.h"

uint32_t aeev_init_object_from_config(cls_105d4190 *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  cls_1059e430 *pcVar3;
  
  rtos_mutex_create_auto((RtosMutex *)(void *)&param_1->field_0x118, 1, 0x1f);
  pvVar1 = (void *)service_registry_get_instance();
  uVar2 = service_registry_lookup(pvVar1,0xbb);
  param_1->field_0x108 = uVar2;
  uVar2 = service_registry_lookup(pvVar1,0xbc);
  param_1->field_0x10c = uVar2;
  uVar2 = service_registry_lookup(pvVar1,10);
  param_1->field_0x110 = uVar2;
  uVar2 = service_registry_lookup(pvVar1,0xb);
  param_1->field_0x114 = uVar2;
  uVar2 = irq_dispatch_prologue();
  pcVar3 = (cls_1059e430 *)&param_1->field_0x4;
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x12),(void *)((uint32_t)(pcVar3)));
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x13),(void *)((uint32_t)(pcVar3)));
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x14),(void *)((uint32_t)(pcVar3)));
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x15),(void *)((uint32_t)(pcVar3)));
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x16),(void *)((uint32_t)(pcVar3)));
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x17),(void *)((uint32_t)(pcVar3)));
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x18),(void *)((uint32_t)(pcVar3)));
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x19),(void *)((uint32_t)(pcVar3)));
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x1a),(void *)((uint32_t)(pcVar3)));
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x1b),(void *)((uint32_t)(pcVar3)));
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x1c),(void *)((uint32_t)(pcVar3)));
  irq_table_register_slot((uint32_t)(uVar2),(int)(0x1f),(void *)((uint32_t)(pcVar3)));
  return 1;
}

/* @k10d init_object_with_two_fields @ 0x104f8ba8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Initializes an object by writing to two fields at offsets 0x10 and 0x14.
 * summary:
 *   The function takes an object pointer (param_1) and a value (param_2). It calls
 *   set_pointer_and_clear_flag with the field at offset 0x14 and param_2, then calls
 *   set_irq_enable_bit with the field at offset 0x10 and the constants -0x7fffffeb
 *   (0x80000005) and 0. The specific roles of the callees and the object are unknown.
 * @end */
#include "async_listener_slot.h"

void aeev_init_object_with_two_fields(int param_1,void *param_2)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x14),param_2);
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x10),-0x7fffffeb,0);
  return;
}

/* @k10d init_object_with_two_helpers_104f8cea @ 0x104f8cea
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling two helper functions on its member fields.
 * summary:
 *   The function takes an object pointer (param_1) and calls wait_flg_obj on the field at
 *   offset 0x2c with a zero argument. It then calls rtos_task_alloc_and_create on the field
 *   at offset 8 with arguments 0xf, 0x1000, and 4. It returns 1. The specific roles of the
 *   callees and the object class are not determinable from the provided information.
 * @end */
#include "rtos_event_flag.h"
#include "rtos_task.h"

uint32_t aeev_init_object_with_two_helpers_104f8cea(cls_105d4108 *param_1)

{
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x2c), 0);
  rtos_task_alloc_and_create((RtosTask *)&param_1->field_0x8,0xf,0x1000,4);
  return 1;
}

/* @k10d init_object_with_two_ids_104f8bd4 @ 0x104f8bd4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling two helpers on fields at offsets 0x10 and 0x14.
 * summary:
 *   The function takes a pointer to an object and invokes set_irq_mask_by_channel with the
 *   value at offset 0x10 and constants -0x7fffffeb and 0. It then calls
 *   delete_signal_semaphore with the address of the field at offset 0x14. The specific
 *   roles of the callees and the object are not determinable from the provided pseudocode
 *   and brief.
 * @end */
#include "async_listener_slot.h"

void aeev_init_object_with_two_ids_104f8bd4(int param_1)

{
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x10),-0x7fffffeb,0);
  async_listener_slot_detach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x14));
  return;
}

/* @k10d init_object_with_virtual_call_104f8afc @ 0x104f8afc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Initializes an object by storing a value from a helper and invoking a virtual method on
 *   a sub-object.
 * summary:
 *   The function calls get_or_init_sram_buffer_104277bc to get a pointer, then passes it to
 *   read_table_entry_field with argument 0xcc, storing the result at offset 0xc of the
 *   input object. It then performs a virtual call on an object pointed to by *(param_1 +
 *   0x10) + 4, using slot 3 (offset 0x1c) with arguments derived from the object and the
 *   constant 0x80000015. Finally, it calls forward_three_args_to_helper_10459edc with
 *   param_1 + 0x18 and returns 1.
 * @end */
#include "rtos_semaphore.h"
#include "service_registry.h"

/* WARNING: Struct "cls_105d40b0": ignoring multiple overlapping fields */

uint32_t aeev_init_object_with_virtual_call_104f8afc(cls_105d40b0 *param_1)

{
  void *pvVar1;
  void *puVar2;
  int iVar3;
  
  pvVar1 = (void *)service_registry_get_instance();
  puVar2 = (void *)service_registry_lookup(pvVar1,0xcc);
  ((uint32_t *)&(param_1->field_0x4))[2] = (uint32_t)(puVar2);
  puVar2 = (void *)(((uint32_t *)&(param_1->field_0x4))[3]);
  iVar3 = *(int *)((char*)puVar2 + 4);
  (((vtbl_entry*)(iVar3))[3].fn)((char*)puVar2 + ((vtbl_entry*)(iVar3))[3].adj + 4,&param_1->field_0x4,0x80000015/*SDRAM*/);
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)(&((uint32_t *)&(param_1->field_0x14))[1]), 1, 1);
  return 1;
}

/* @k10d insertion_sort_bytes @ 0x104f8910
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * @end */

void aeev_insertion_sort_bytes(uint32_t param_1,void *param_2,int param_3)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar5 = 1;
  if (1 < param_3) {
    iVar4 = 0;
    do {
      bVar1 = *(byte *)((int)param_2 + iVar5);
      iVar2 = iVar4;
      if ((-1 < iVar4) && (bVar1 < *(byte *)((int)param_2 + iVar4))) {
        iVar3 = iVar4 + 1;
        do {
          *(uint8_t *)((int)param_2 + iVar3) = *(uint8_t *)((int)param_2 + iVar2);
          iVar2 = iVar2 + -1;
          iVar3 = iVar3 + -1;
          if (iVar2 < 0) break;
        } while (bVar1 < *(byte *)((int)param_2 + iVar2));
      }
      *(byte *)((int)param_2 + iVar2 + 1) = bVar1;
      iVar5 = iVar5 + 1;
      iVar4 = iVar4 + 1;
    } while (iVar5 < param_3);
  }
  return;
}

/* @k10d invoke_virtual_slot_on_nested_object_104f8b58 @ 0x104f8b58
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * @end */

/* WARNING: Struct "cls_105d40b0": ignoring multiple overlapping fields */

void aeev_invoke_virtual_slot_on_nested_object_104f8b58(cls_105d40b0 *param_1)

{
  int iVar1;
  void *puVar2;
  
  puVar2 = (void *)(((uint32_t *)&(param_1->field_0x4))[3]);
  iVar1 = *(int *)((char*)puVar2 + 4);
  (((vtbl_entry*)(iVar1))[4].fn)((char*)puVar2 + ((vtbl_entry*)(iVar1))[4].adj + 4,&param_1->field_0x4);
  return;
}

/* @k10d issue_sequential_channel_commands @ 0x104fa068
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Sends a mode-dependent sequence of command codes and data values to a sub-object via
 *   write_nibble_to_gpio_port.
 * summary:
 *   The function takes a base object pointer and a mode parameter (0, 1, or 2). It
 *   retrieves a sub-object pointer from offset 0x10c of the base object. It first calls
 *   write_key_port_masked with 0, likely to reset or initialize the channel. It then issues
 *   a long series of calls to write_nibble_to_gpio_port with specific command codes
 *   (ranging from 0 to 0x22) and data values (mostly 0, some 5). The specific sequence of
 *   commands and data values varies slightly depending on the mode parameter, suggesting
 *   different configuration states or modes for the peripheral. The final command in the
 *   sequence also varies by mode.
 * @end */

void aeev_issue_sequential_channel_commands(void *param_1,int param_2)

{
  uint32_t uVar1;
  uint32_t uVar2;
  
  if (param_2 == 0) {
    prime_isp_sub20cc_set_arb_mask((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),10,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0xb,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x12,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x13,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x14,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),5,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),3,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),1,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),9,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),8,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),7,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),6,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),4,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),2,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x21,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x22,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0xc,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0xd,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x10,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x11,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0xe,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0xf,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x15,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x1f,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x20,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x1d,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x1e,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x16,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x1b,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x1c,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x18,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x19,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x1a,0);
    uVar1 = 0x17;
    uVar2 = 0;
  }
  else if (param_2 == 1) {
    prime_isp_sub20cc_set_arb_mask((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),10,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0xb,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x12,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x13,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x14,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),5,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),3,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),1,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),9,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),8,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),7,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),6,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),4,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),2,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x21,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x22,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0xc,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0xd,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x10,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x11,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0xe,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0xf,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x15,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x1f,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x20,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x1d,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x1e,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x16,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x1b,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x1c,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x18,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x19,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x1a,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x17,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x1f,5);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x20,5);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x1d,5);
    uVar1 = 0x1e;
    uVar2 = 5;
  }
  else {
    if (param_2 != 2) {
      return;
    }
    prime_isp_sub20cc_set_arb_mask((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),10,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0xb,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x12,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x13,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x14,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),5,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),3,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),1,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),9,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),8,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),7,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),6,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),4,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),2,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x21,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x22,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0xc,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0xd,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x10,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x11,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0xe,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0xf,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x15,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x1f,5);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x20,5);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x1d,5);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x1e,5);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x16,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x1b,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x1c,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x18,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x19,0);
    prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),0x1a,0);
    uVar1 = 0x17;
    uVar2 = 0;
  }
  prime_isp_sub20cc_set_arb_slot((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),uVar1,uVar2);
  return;
}

/* @k10d process_sensor_buffer_blocks @ 0x104f72f4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Allocates two large memory pools, configures DMA-like transfer descriptors for three
 *   buffer regions, and processes pixel data in a nested loop.
 * summary:
 *   The function allocates two 0x180000-byte blocks from the system memory pool. It then
 *   sets up a series of transfer descriptors (via build_sensor_readout_params and
 *   eventflag_wai_flg) pointing to three distinct regions within the first buffer (offsets
 *   0, 0xc0000, 0x120000) and a corresponding region in the second buffer. A nested loop
 *   iterates over these regions, calling insertion_sort_bytes on 9-byte chunks of data,
 *   suggesting a pixel or line-by-line processing step. Finally, it releases the allocated
 *   memory blocks.
 * @end */
#include "rtos_event_flag.h"
#include "rtos_heap_pool.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aeev_process_sensor_buffer_blocks(int param_1, int param_2, uint32_t param_x2)

{
  struct {
    uint32_t uStack_48;
    void * pvStack_44;
    ushort uStack_40;
    ushort uStack_3e;
    uint16_t uStack_3c;
    void * pvStack_38;
    ushort uStack_34;
    ushort uStack_32;
    uint16_t uStack_30;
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
  } _cfg_48;
  ushort uVar1;
  uint16_t uVar2;
  bool bVar3;
  ushort uVar4;
  uint32_t uVar5;
  uint32_t uVar6;
  uint32_t uVar7;
  int iVar8;
  int iVar9;
  void *pvVar10;
  void *pvVar11;
  void *pvVar12;
  uint32_t *puVar13;
  uint8_t *puVar14;
  uint8_t *puVar15;
  uint8_t *puVar16;
  int iStack_b8;
  int iStack_ac;
  int iStack_a8;
  uint8_t auStack_51[9];
  _cfg_48.uStack_c = 0;
  uVar1 = *(ushort *)(param_2 + 0x10);
  uVar2 = *(uint16_t *)(param_2 + 0x12);
  pvVar10 = (void *)get_system_heap();
  pvVar10 = (void *)mempool_get_block(pvVar10,(void *)0x180000,0);
  pvVar11 = (void *)get_system_heap();
  pvVar11 = (void *)mempool_get_block(pvVar11,(void *)0x180000,0);
  if (pvVar10 != 0) {
    if (pvVar11 != 0) {
      uVar5 = *(uint32_t *)(param_2 + 4);
      uVar6 = *(uint32_t *)(param_2 + 8);
      uVar7 = *(uint32_t *)(param_2 + 0xc);
      _cfg_48.uStack_18 = 0;
      _cfg_48.uStack_16 = 0;
      _cfg_48.uStack_12 = 0;
      _cfg_48.uStack_10 = 0;
      _cfg_48.uStack_2e = 0;
      _cfg_48.uStack_34 = 0x400;
      _cfg_48.uStack_32 = 0x400;
      _cfg_48.uStack_30 = 0x300;
      _cfg_48.uStack_2a = 0;
      puVar13 = (uint32_t *)(param_1 + 0x38);
      _cfg_48.uStack_24 = 0;
      _cfg_48.uStack_23 = 0;
      _cfg_48.uStack_20 = 0;
      _cfg_48.uStack_1c = 0;
      _cfg_48.uStack_1b = 0;
      _cfg_48.uStack_1a = 0;
      _cfg_48.uStack_14 = 0;
      _cfg_48.uStack_48 = 3;
      _cfg_48.pvStack_44 = (void *)uVar5;
      _cfg_48.uStack_40 = uVar1;
      _cfg_48.uStack_3e = uVar1;
      _cfg_48.uStack_3c = uVar2;
      _cfg_48.pvStack_38 = pvVar10;
      _cfg_48.uStack_2c = _cfg_48.uStack_2e;
      _cfg_48.uStack_28 = _cfg_48.uStack_2a;
      _cfg_48.uStack_26 = _cfg_48.uStack_2a;
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar13), 1);
      iVar8 = param_1 + 4;
      prime_rescon_sched_start_resize((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),(int)(1),(void *)(iVar8),(int *)(&_cfg_48.uStack_48));
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar13), 1, (uint32_t *)(void *)(&_cfg_48.uStack_c), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar13), 1);
      prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),1);
      uVar4 = uVar1 >> 1;
      _cfg_48.uStack_2e = 0;
      _cfg_48.uStack_34 = 0x200;
      _cfg_48.uStack_32 = 0x200;
      _cfg_48.uStack_30 = 0x300;
      _cfg_48.uStack_2a = 0;
      _cfg_48.pvStack_44 = (void *)uVar6;
      _cfg_48.uStack_40 = uVar4;
      _cfg_48.uStack_3e = uVar4;
      _cfg_48.uStack_3c = uVar2;
      _cfg_48.pvStack_38 = (void *)((int)pvVar10 + 0xc0000);
      _cfg_48.uStack_2c = _cfg_48.uStack_2e;
      _cfg_48.uStack_28 = _cfg_48.uStack_2a;
      _cfg_48.uStack_26 = _cfg_48.uStack_2a;
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar13), 1);
      prime_rescon_sched_start_resize((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),(int)(1),(void *)(iVar8),(int *)(&_cfg_48.uStack_48));
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar13), 1, (uint32_t *)(void *)(&_cfg_48.uStack_c), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar13), 1);
      prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),1);
      _cfg_48.pvStack_44 = (void *)uVar7;
      _cfg_48.pvStack_38 = (void *)((int)pvVar10 + 0x120000);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar13), 1);
      prime_rescon_sched_start_resize((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),(int)(1),(void *)(iVar8),(int *)(&_cfg_48.uStack_48));
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar13), 1, (uint32_t *)(void *)(&_cfg_48.uStack_c), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar13), 1);
      prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),1);
      iStack_a8 = 2;
      iStack_ac = 0x800;
      do {
        puVar14 = (uint8_t *)((int)pvVar10 + iStack_ac + 2);
        puVar16 = (uint8_t *)((int)pvVar11 + iStack_ac + 2);
        iStack_b8 = 0x3fd;
        puVar15 = (uint8_t *)((int)pvVar10 + iStack_ac + -0x3fe);
        do {
          auStack_51[0] = puVar15[-1];
          auStack_51[1] = *puVar15;
          auStack_51[2] = puVar15[1];
          auStack_51[3] = puVar14[-1];
          auStack_51[4] = *puVar14;
          auStack_51[5] = puVar14[1];
          auStack_51[6] = puVar14[0x3ff];
          auStack_51[7] = puVar14[0x400];
          auStack_51[8] = puVar14[0x401];
          aeev_insertion_sort_bytes(param_1,&auStack_51[0],9);
          puVar14 = puVar14 + 1;
          *puVar16 = auStack_51[0];
          puVar15 = puVar15 + 1;
          puVar16 = puVar16 + 1;
          iVar9 = iStack_b8 + -1;
          bVar3 = 0 < iStack_b8;
          iStack_b8 = iVar9;
        } while (bVar3 && iVar9 != 0);
        iStack_a8 = iStack_a8 + 1;
        iStack_ac = iStack_ac + 0x400;
      } while (iStack_a8 < 0x2ff);
      _cfg_48.uStack_40 = 0x400;
      _cfg_48.uStack_2e = 0;
      _cfg_48.pvStack_44 = pvVar11;
      _cfg_48.uStack_3e = _cfg_48.uStack_40;
      _cfg_48.uStack_3c = 0x300;
      _cfg_48.pvStack_38 = (void *)uVar5;
      _cfg_48.uStack_34 = uVar1;
      _cfg_48.uStack_32 = uVar1;
      _cfg_48.uStack_30 = uVar2;
      _cfg_48.uStack_2c = _cfg_48.uStack_2e;
      _cfg_48.uStack_2a = _cfg_48.uStack_2e;
      _cfg_48.uStack_28 = _cfg_48.uStack_2e;
      _cfg_48.uStack_26 = _cfg_48.uStack_2e;
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar13), 1);
      prime_rescon_sched_start_resize((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),(int)(1),(void *)(iVar8),(int *)(&_cfg_48.uStack_48));
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar13), 1, (uint32_t *)(void *)(&_cfg_48.uStack_c), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar13), 1);
      prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),1);
      _cfg_48.uStack_40 = 0x200;
      _cfg_48.uStack_2e = 0;
      _cfg_48.pvStack_44 = (void *)((int)pvVar10 + 0xc0000);
      _cfg_48.uStack_3e = _cfg_48.uStack_40;
      _cfg_48.uStack_3c = 0x300;
      _cfg_48.pvStack_38 = (void *)uVar6;
      _cfg_48.uStack_34 = uVar4;
      _cfg_48.uStack_32 = uVar4;
      _cfg_48.uStack_30 = uVar2;
      _cfg_48.uStack_2c = _cfg_48.uStack_2e;
      _cfg_48.uStack_2a = _cfg_48.uStack_2e;
      _cfg_48.uStack_28 = _cfg_48.uStack_2e;
      _cfg_48.uStack_26 = _cfg_48.uStack_2e;
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar13), 1);
      prime_rescon_sched_start_resize((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),(int)(1),(void *)(iVar8),(int *)(&_cfg_48.uStack_48));
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar13), 1, (uint32_t *)(void *)(&_cfg_48.uStack_c), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar13), 1);
      prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),1);
      _cfg_48.pvStack_44 = (void *)((int)pvVar10 + 0x120000);
      _cfg_48.pvStack_38 = (void *)uVar7;
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar13), 1);
      prime_rescon_sched_start_resize((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),(int)(1),(void *)(iVar8),(int *)(&_cfg_48.uStack_48));
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar13), 1, (uint32_t *)(void *)(&_cfg_48.uStack_c), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar13), 1);
      prime_rescon_sched_stop_ch((PrimeResconSched *)(uintptr_t)(*(uint32_t *)(param_1 + 0x28)),1);
      pvVar12 = (void *)get_system_heap();
      mempool_release_block(pvVar12,pvVar10);
      pvVar10 = (void *)get_system_heap();
      mempool_release_block(pvVar10,pvVar11);
      return;
    }
    pvVar12 = (void *)get_system_heap();
    mempool_release_block(pvVar12,pvVar10);
  }
  if (pvVar11 != 0) {
    pvVar11 = (void *)get_system_heap();
    mempool_release_block(pvVar11,pvVar10);
  }
  return;
}

/* @k10d register_event_handler_104f80dc @ 0x104f80dc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Registers a callback handler for an event by building a local descriptor and calling a
 *   registration routine.
 * summary:
 *   The function constructs a local structure on the stack containing the provided
 *   parameters (param_2, param_3, param_4, param_5) and zero-initialized fields. It then
 *   calls imgp_c_program_and_start_104fe5ce, passing a pointer to this local structure,
 *   likely to register it with an event system or queue associated with the object at
 *   param_1. It also interacts with an object at offset 0x38 of param_1 via
 *   eventflag_clr_flg and eventflag_wai_flg, and calls imgp_a_stop_and_reset on the object
 *   at offset 0x24, possibly to finalize or notify the registration.
 * @end */

#include "rtos_event_flag.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aeev_register_event_handler_104f80dc(int param_1,void *param_2,uint32_t param_3,uint16_t param_4,uint16_t param_5
                 )

{
  struct {
    void * pvStack_24;
    uint32_t uStack_20;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint32_t uStack_c;
  } _cfg_24;
  uint32_t *puVar1;
  puVar1 = (uint32_t *)(param_1 + 0x38);
  _cfg_24.uStack_14 = 0;
  _cfg_24.uStack_12 = 0;
  _cfg_24.uStack_10 = 0;
  _cfg_24.uStack_e = 0;
  _cfg_24.uStack_1a = param_5;
  _cfg_24.uStack_c = 0;
  _cfg_24.pvStack_24 = param_2;
  _cfg_24.uStack_20 = param_3;
  _cfg_24.uStack_1c = param_4;
  _cfg_24.uStack_18 = param_4;
  _cfg_24.uStack_16 = param_4;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  imgp_sched_a_blit_start((ImgpEngineScheduler *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x24))),(char *)(param_1 + 4),(uint32_t *)(&_cfg_24.pvStack_24));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)(&_cfg_24.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  imgp_sched_a_stop((ImgpEngineScheduler *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)));
  return;
}

/* @k10d return_1_stub_104f8b54 @ 0x104f8b54
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 261_ae_ev_offset_control (address-natural: after init_object_with_virtual_call_104f8afc 0x104f8afc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t aeev_return_1_stub_104f8b54(void)

{
  return 1;
}

/* @k10d send_three_payload_blocks @ 0x104f7f80
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Transmits three sequential data blocks via a helper routine using a shared context
 *   object.
 * summary:
 *   The function iterates through three sets of parameters (param_2/5, param_3/6,
 *   param_4/7), constructing a stack-based payload structure for each. It calls
 *   eventflag_clr_flg, imgp_c_program_and_start_104fe5ce, eventflag_wai_flg, and
 *   imgp_a_stop_and_reset in a fixed sequence for each block, passing pointers derived from
 *   param_1 (specifically offsets 0x24 and 0x38) as context. The pattern suggests a
 *   communication or command dispatch mechanism where each block is prepared and sent
 *   through the same pipeline.
 * @end */

#include "rtos_event_flag.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aeev_send_three_payload_blocks(int param_1,void *param_2,void *param_3,void *param_4,uint32_t param_5,
                 uint32_t param_6,uint32_t param_7,ushort param_8,uint16_t param_9)

{
  struct {
    void * pvStack_24;
    uint32_t uStack_20;
    ushort uStack_1c;
    uint16_t uStack_1a;
    ushort uStack_18;
    ushort uStack_16;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint32_t uStack_c;
  } _cfg_24;
  int iVar1;
  uint32_t *puVar2;
  _cfg_24.uStack_20 = param_5;
  puVar2 = (uint32_t *)(param_1 + 0x38);
  _cfg_24.uStack_14 = 0;
  _cfg_24.uStack_12 = 0;
  _cfg_24.uStack_10 = 0;
  _cfg_24.uStack_e = 0;
  _cfg_24.uStack_1c = param_8;
  _cfg_24.uStack_1a = param_9;
  _cfg_24.uStack_18 = param_8;
  _cfg_24.uStack_16 = param_8;
  _cfg_24.uStack_c = 0;
  _cfg_24.pvStack_24 = param_2;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
  iVar1 = param_1 + 4;
  imgp_sched_a_blit_start((ImgpEngineScheduler *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x24))),(void *)(iVar1),(uint32_t *)(&_cfg_24.pvStack_24));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 1, (uint32_t *)(void *)(&_cfg_24.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
  imgp_sched_a_stop((ImgpEngineScheduler *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)));
  _cfg_24.uStack_1c = (ushort)((int)(uint)param_8 >> 1);
  _cfg_24.uStack_20 = param_6;
  _cfg_24.uStack_1a = param_9;
  _cfg_24.uStack_14 = 0;
  _cfg_24.uStack_12 = 0;
  _cfg_24.uStack_10 = 0;
  _cfg_24.uStack_e = 0;
  _cfg_24.pvStack_24 = param_3;
  _cfg_24.uStack_18 = _cfg_24.uStack_1c;
  _cfg_24.uStack_16 = _cfg_24.uStack_1c;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
  imgp_sched_a_blit_start((ImgpEngineScheduler *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x24))),(void *)(iVar1),(uint32_t *)(&_cfg_24.pvStack_24));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 1, (uint32_t *)(void *)(&_cfg_24.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
  imgp_sched_a_stop((ImgpEngineScheduler *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)));
  _cfg_24.uStack_20 = param_7;
  _cfg_24.pvStack_24 = param_4;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
  imgp_sched_a_blit_start((ImgpEngineScheduler *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x24))),(void *)(iVar1),(uint32_t *)(&_cfg_24.pvStack_24));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 1, (uint32_t *)(void *)(&_cfg_24.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
  imgp_sched_a_stop((ImgpEngineScheduler *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)));
  return;
}

/* @k10d send_two_param_updates @ 0x104f8166
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Builds and sends two sequential update packets containing values derived from param_2
 *   and param_3/param_4.
 * summary:
 *   The function constructs a local struct (_cfg_1c.uStack_1c) by calling compute_scaled_offset_sum
 *   and compute_scaled_sum_from_struct on param_2, and copying fields from param_2 (offsets
 *   0x08, 0x0a, 0x12). It then performs two similar sequences: it calls eventflag_clr_flg
 *   on a pointer at param_1+0x38, sends the struct via imgp_b_program_and_start_104fe680
 *   using a pointer at param_1+0x24, calls eventflag_wai_flg with a constant _DAT_105a2af0,
 *   and finally calls imgp_a_stop_and_reset. The first sequence uses param_3, the second
 *   uses param_4. The specific subsystem is not identifiable from the provided callees.
 * @end */

#include "rtos_event_flag.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aeev_send_two_param_updates(int param_1,int *param_2,uint16_t param_3,uint16_t param_4)

{
  struct {
    uint32_t uStack_1c;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint32_t uStack_c;
  } _cfg_1c;
  uint32_t *puVar1;
  _cfg_1c.uStack_1c = 0;
  _cfg_1c.uStack_16 = 0;
  _cfg_1c.uStack_12 = 0;
  _cfg_1c.uStack_10 = 0;
  _cfg_1c.uStack_e = 0;
  _cfg_1c.uStack_18 = (uint16_t)((int)(uint)*(ushort *)(param_2 + 4) >> 1);
  _cfg_1c.uStack_14 = (uint16_t)((int)(uint)*(ushort *)(param_2 + 5) >> 1);
  _cfg_1c.uStack_1c = compute_scaled_offset_sum(param_2);
  _cfg_1c.uStack_16 = *(uint16_t *)((int)param_2 + 0x12);
  _cfg_1c.uStack_c = 0;
  puVar1 = (uint32_t *)(param_1 + 0x38);
  _cfg_1c.uStack_e = param_3;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  imgp_sched_a_fill_start((ImgpEngineScheduler *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x24))),(char *)(param_1 + 4),(uint32_t *)(&_cfg_1c.uStack_1c));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)(&_cfg_1c.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  imgp_sched_a_stop((ImgpEngineScheduler *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)));
  _cfg_1c.uStack_1c = compute_scaled_sum_from_struct(param_2);
  _cfg_1c.uStack_e = param_4;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  imgp_sched_a_fill_start((ImgpEngineScheduler *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x24))),(char *)(param_1 + 4),(uint32_t *)(&_cfg_1c.uStack_1c));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)(&_cfg_1c.uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  imgp_sched_a_stop((ImgpEngineScheduler *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)));
  return;
}

/* @k10d set_flag_on_two_event_codes @ 0x104f8d38
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * @end */

#include "rtos_event_flag.h"
uint32_t aeev_set_flag_on_two_event_codes(cls_105d4108 *param_1,int param_2)

{
  if ((param_2 == 0x300002) || (param_2 == 0x1010000)) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0x2c), 0x1);
  }
  return 0;
}

/* @k10d set_irq_enable_bit @ 0x104f9596
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * @end */
#include "asic_irq_regs.h"
#include "rtos_mutex.h"

void aeev_set_irq_enable_bit(int param_1,int param_2,uint param_3)

{
  uint uVar1;
  uint32_t uVar2;
  int iVar3;
  
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x118)));
  switch(param_2) {
  case -0x7fffffff:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_40128002_209e((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_40128002_208e((PrimeSysIrqDriver *)(uintptr_t)(uVar2),(uVar1 | param_3) & 0xffff);
    break;
  case -0x7ffffffe:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_imgp_irq_enable((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_imgp_irq_enable_set((PrimeSysIrqDriver *)(uintptr_t)(uVar2),(uVar1 | param_3) & 0xffff);
    break;
  case -0x7ffffffd:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_4000c210_211e((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_imgp_irq_mask_write((PrimeSysIrqDriver *)(uintptr_t)(uVar2),(uVar1 | param_3) & 0xffff);
    break;
  case -0x7ffffffc:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_4000c310_2140((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_4000c310_2130((PrimeSysIrqDriver *)(uintptr_t)(uVar2),(uVar1 | param_3) & 0xffff);
    break;
  case -0x7ffffffb:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_4000c410_2162((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_4000c410_2152((PrimeSysIrqDriver *)(uintptr_t)(uVar2),(uVar1 | param_3) & 0xffff);
    break;
  case -0x7ffffffa:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_4000c510_2184((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_4000c510_2174((PrimeSysIrqDriver *)(uintptr_t)(uVar2),(uVar1 | param_3) & 0xffff);
    break;
  case -0x7ffffff9:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_4000c610_2240((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_4000c610_221e((PrimeSysIrqDriver *)(uintptr_t)(uVar2),(uVar1 | param_3) & 0xffff);
    break;
  case -0x7ffffff8:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_4000c710_229e((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_4000c710_227c((PrimeSysIrqDriver *)(uintptr_t)(uVar2),(uVar1 | param_3) & 0xffff);
    break;
  case -0x7ffffff7:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_4000c810_22fc((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_4000c810_22da((PrimeSysIrqDriver *)(uintptr_t)(uVar2),(uVar1 | param_3) & 0xffff);
    break;
  case -0x7ffffff6:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_40000006_2464((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_40000006_2452((PrimeSysIrqDriver *)(uintptr_t)(uVar2),(uVar1 | param_3) & 0xffff);
    break;
  case -0x7ffffff5:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_40004006_248a((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_40004006_2478((PrimeSysIrqDriver *)(uintptr_t)(uVar2),(uVar1 | param_3) & 0xffff);
    break;
  case -0x7ffffff4:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_40008006_24b0((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_40008006_249e((PrimeSysIrqDriver *)(uintptr_t)(uVar2),(uVar1 | param_3) & 0xffff);
    break;
  case -0x7ffffff3:
    prime_sys_irq_write_400a0030_253e((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)),1);
    break;
  case -0x7ffffff2:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_40030ff4_259e((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_40030ff4_258e((PrimeSysIrqDriver *)(uintptr_t)(uVar2),(uVar1 | param_3) & 0xffff);
    break;
  case -0x7ffffff1:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_40030402_25e4((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_40030402_25d2((PrimeSysIrqDriver *)(uintptr_t)(uVar2),(uVar1 | param_3) & 0xffff);
    break;
  case -0x7ffffff0:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_4003000e_263a((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_4003000e_2630((PrimeSysIrqDriver *)(uintptr_t)(uVar2),uVar1 & 0xff | param_3 & 0xff);
    break;
  case -0x7fffffef:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_rescon0_irq_enable((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_rescon0_irq_set_enable((PrimeSysIrqDriver *)(uintptr_t)(uVar2),(uVar1 | param_3) & 0xffff);
    break;
  case -0x7fffffee:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_rescon1_irq_enable((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_rescon1_irq_enable_set((PrimeSysIrqDriver *)(uintptr_t)(uVar2),(uVar1 | param_3) & 0xffff);
    break;
  case -0x7fffffed:
    prime_sys_irq_write_40090004_2806((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)),1);
    break;
  case -0x7fffffec:
    prime_sys_irq_write_400d0004_2856((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)),1);
    break;
  case -0x7fffffeb:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_rtc_read_reg_pair_0106((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_401c0106_28a6((PrimeSysIrqDriver *)(uintptr_t)(uVar2),(uVar1 | param_3) & 0xffff);
    break;
  case -0x7fffffea:
    prime_sys_irq_write_400e0014_294e((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)),1);
    break;
  case -0x7fffffe9:
    asic_irq_4007_set_enable(*(uint32_t *)(param_1 + 0x108),1);
    break;
  case -0x7fffffe8:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = asic_irq_4005_get_mask(uVar2);
    asic_irq_4005_set_mask(uVar2,(uVar1 | param_3) & 0xffff);
    break;
  case -0x7fffffe7:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = asic_irq_4004_get_mask(uVar2);
    asic_irq_4004_set_mask(uVar2,(uVar1 | param_3) & 0xffff);
    break;
  case -0x7fffffe6:
    iVar3 = *(int *)(*(int *)(param_1 + 0x110) + 4);
    (((vtbl_entry*)(iVar3))[13].fn)(*(int *)(param_1 + 0x110) + (int)((vtbl_entry*)(iVar3))[13].adj,1);
    break;
  case -0x7fffffe5:
    iVar3 = *(int *)(*(int *)(param_1 + 0x114) + 4);
    (((vtbl_entry*)(iVar3))[13].fn)(*(int *)(param_1 + 0x114) + (int)((vtbl_entry*)(iVar3))[13].adj,1);
    break;
  default:
  }
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x118)));
  return;
}

/* @k10d set_irq_mask_by_channel @ 0x104f9982
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Updates the interrupt mask for a specific channel by reading the current state and
 *   applying a bitwise AND with the provided mask.
 * summary:
 *   The function locks a resource (via call_kernel_with_short_id), then dispatches on
 *   param_2 to select a specific interrupt channel. For most cases, it reads the current
 *   interrupt status/mask from a helper function, performs a bitwise AND with param_3
 *   (masked to 16 or 8 bits), and writes the result back using a corresponding setter
 *   function. Two cases invoke virtual methods on objects stored at offsets 0x110 and
 *   0x114. The function unlocks the resource (via check_kernel_call_success_10459d88)
 *   before returning. The pattern of read-modify-write on interrupt masks suggests this is
 *   a low-level IRQ control routine.
 * @end */
#include "asic_irq_regs.h"
#include "rtos_mutex.h"

void aeev_set_irq_mask_by_channel(int param_1,int param_2,uint param_3)

{
  uint uVar1;
  uint32_t uVar2;
  int iVar3;
  
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x118)));
  switch(param_2) {
  case -0x7fffffff:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_40128002_209e((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_40128002_208e((PrimeSysIrqDriver *)(uintptr_t)(uVar2),uVar1 & (param_3 ^ 0xffffffff) & 0xffff);
    break;
  case -0x7ffffffe:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_imgp_irq_enable((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_imgp_irq_enable_set((PrimeSysIrqDriver *)(uintptr_t)(uVar2),uVar1 & (param_3 ^ 0xffffffff) & 0xffff);
    break;
  case -0x7ffffffd:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_4000c210_211e((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_imgp_irq_mask_write((PrimeSysIrqDriver *)(uintptr_t)(uVar2),uVar1 & (param_3 ^ 0xffffffff) & 0xffff);
    break;
  case -0x7ffffffc:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_4000c310_2140((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_4000c310_2130((PrimeSysIrqDriver *)(uintptr_t)(uVar2),uVar1 & (param_3 ^ 0xffffffff) & 0xffff);
    break;
  case -0x7ffffffb:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_4000c410_2162((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_4000c410_2152((PrimeSysIrqDriver *)(uintptr_t)(uVar2),uVar1 & (param_3 ^ 0xffffffff) & 0xffff);
    break;
  case -0x7ffffffa:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_4000c510_2184((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_4000c510_2174((PrimeSysIrqDriver *)(uintptr_t)(uVar2),uVar1 & (param_3 ^ 0xffffffff) & 0xffff);
    break;
  case -0x7ffffff9:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_4000c610_2240((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_4000c610_221e((PrimeSysIrqDriver *)(uintptr_t)(uVar2),uVar1 & (param_3 ^ 0xffffffff) & 0xffff);
    break;
  case -0x7ffffff8:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_4000c710_229e((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_4000c710_227c((PrimeSysIrqDriver *)(uintptr_t)(uVar2),uVar1 & (param_3 ^ 0xffffffff) & 0xffff);
    break;
  case -0x7ffffff7:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_4000c810_22fc((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_4000c810_22da((PrimeSysIrqDriver *)(uintptr_t)(uVar2),uVar1 & (param_3 ^ 0xffffffff) & 0xffff);
    break;
  case -0x7ffffff6:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_40000006_2464((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_40000006_2452((PrimeSysIrqDriver *)(uintptr_t)(uVar2),uVar1 & (param_3 ^ 0xffffffff) & 0xffff);
    break;
  case -0x7ffffff5:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_40004006_248a((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_40004006_2478((PrimeSysIrqDriver *)(uintptr_t)(uVar2),uVar1 & (param_3 ^ 0xffffffff) & 0xffff);
    break;
  case -0x7ffffff4:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_40008006_24b0((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_40008006_249e((PrimeSysIrqDriver *)(uintptr_t)(uVar2),uVar1 & (param_3 ^ 0xffffffff) & 0xffff);
    break;
  case -0x7ffffff3:
    prime_sys_irq_write_400a0030_253e((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)),0);
    break;
  case -0x7ffffff2:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_40030ff4_259e((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_40030ff4_258e((PrimeSysIrqDriver *)(uintptr_t)(uVar2),uVar1 & (param_3 ^ 0xffffffff) & 0xffff);
    break;
  case -0x7ffffff1:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_40030402_25e4((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_40030402_25d2((PrimeSysIrqDriver *)(uintptr_t)(uVar2),uVar1 & (param_3 ^ 0xffffffff) & 0xffff);
    break;
  case -0x7ffffff0:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_read_4003000e_263a((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_4003000e_2630((PrimeSysIrqDriver *)(uintptr_t)(uVar2),uVar1 & (param_3 & 0xff ^ 0xffffffff) & 0xff);
    break;
  case -0x7fffffef:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_rescon0_irq_enable((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_rescon0_irq_set_enable((PrimeSysIrqDriver *)(uintptr_t)(uVar2),uVar1 & (param_3 ^ 0xffffffff) & 0xffff);
    break;
  case -0x7fffffee:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_rescon1_irq_enable((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_rescon1_irq_enable_set((PrimeSysIrqDriver *)(uintptr_t)(uVar2),uVar1 & (param_3 ^ 0xffffffff) & 0xffff);
    break;
  case -0x7fffffed:
    prime_sys_irq_write_40090004_2806((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)),0);
    break;
  case -0x7fffffec:
    prime_sys_irq_write_400d0004_2856((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)),0);
    break;
  case -0x7fffffeb:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = prime_sys_irq_rtc_read_reg_pair_0106((PrimeSysIrqDriver *)(uintptr_t)(uVar2));
    prime_sys_irq_write_401c0106_28a6((PrimeSysIrqDriver *)(uintptr_t)(uVar2),uVar1 & (param_3 ^ 0xffffffff) & 0xffff);
    break;
  case -0x7fffffea:
    prime_sys_irq_write_400e0014_294e((PrimeSysIrqDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x108)),0);
    break;
  case -0x7fffffe9:
    asic_irq_4007_set_enable(*(uint32_t *)(param_1 + 0x108),0);
    break;
  case -0x7fffffe8:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = asic_irq_4005_get_mask(uVar2);
    asic_irq_4005_set_mask(uVar2,uVar1 & (param_3 ^ 0xffffffff) & 0xffff);
    break;
  case -0x7fffffe7:
    uVar2 = *(uint32_t *)(param_1 + 0x108);
    uVar1 = asic_irq_4004_get_mask(uVar2);
    asic_irq_4004_set_mask(uVar2,uVar1 & (param_3 ^ 0xffffffff) & 0xffff);
    break;
  case -0x7fffffe6:
    iVar3 = *(int *)(*(int *)(param_1 + 0x110) + 4);
    (((vtbl_entry*)(iVar3))[12].fn)(*(int *)(param_1 + 0x110) + (int)((vtbl_entry*)(iVar3))[12].adj);
    break;
  case -0x7fffffe5:
    iVar3 = *(int *)(*(int *)(param_1 + 0x114) + 4);
    (((vtbl_entry*)(iVar3))[12].fn)(*(int *)(param_1 + 0x114) + (int)((vtbl_entry*)(iVar3))[12].adj);
    break;
  default:
  }
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x118)));
  return;
}

/* @k10d write_field_at_offset_0x10c @ 0x104fa040
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Writes param_2 into the field at offset 0x10c of the object pointed to by param_1 via a
 *   helper.
 * summary:
 *   The function dereferences param_1, adds offset 0x10c, and passes that address along
 *   with param_2 to set_gpio_key_port_bit6. It acts as a thin setter for a specific member
 *   of the object. The caller is virtual method slot 3 of class cls_105d4190, suggesting
 *   this is a virtual setter implementation.
 * @end */

void aeev_write_field_at_offset_0x10c(void *param_1,int param_2)

{
  prime_isp_sub20cc_set_ctrl_bit6((PrimeIspSub20ccDriver *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10c)),param_2);
  return;
}
