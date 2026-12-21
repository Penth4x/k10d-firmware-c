/* @k10d allocate_and_init_buffer_struct_104f711e @ 0x104f711e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 261_ae_ev_offset_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_heap_pool.h"

/* WARNING: Instruction at (ram,0x104f715a) overlaps instruction at (ram,0x104f7158)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void allocate_and_init_buffer_struct_104f711e(int param_1, int param_2, uint32_t param_x2)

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
    build_and_send_param_struct_10505a10((int)(*(uint32_t *)(param_1 + 0x28)),(int)(0),(char *)(param_1 + 4),(int *)(&_cfg_5c.uStack_5c));
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar5), 1, (uint32_t *)(void *)(&_cfg_5c.uStack_c), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar5), 1);
    configure_timer_channel_state(*(uint32_t *)(param_1 + 0x28),0);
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
    imgp_c_program_and_start_104fe5ce((int)(*(uint32_t *)(param_1 + 0x24)),(char *)(param_1 + 4),(uint32_t *)(&_cfg_5c.pvStack_24));
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar5), 1, (uint32_t *)(void *)(&_cfg_5c.uStack_c), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar5), 1);
    imgp_a_stop_and_reset(*(uint32_t *)(param_1 + 0x24));
    pvVar4 = (void *)get_system_heap();
    mempool_release_block(pvVar4,pvVar3);
  }
  return;
}
