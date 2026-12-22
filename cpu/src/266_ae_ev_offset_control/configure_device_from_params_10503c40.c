/* @k10d configure_device_from_params_10503c40 @ 0x10503c40
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "async_listener_slot.h"
#include "ae_ev_offset_control_ops.h"

void configure_device_from_params_10503c40(int param_1,int param_2,void *param_3)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x14),(void *)param_2);
  FUN_10456f92((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (int)(1));
  FUN_10456f92((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (int)(0));
  FUN_1045700a((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (int)(0));
  FUN_10457084((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (ushort)(*(uint16_t *)((int)param_3 + 0x34)));
  FUN_104570a6((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (ushort)(*(uint16_t *)((int)param_3 + 0x36)));
  FUN_104570c8((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (uint)(*(uint32_t *)((int)param_3 + 0x38)));
  FUN_104570ec((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (uint)(*(uint32_t *)((int)param_3 + 0x3c)));
  FUN_1045742a((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (uint)(*(uint32_t *)((int)param_3 + 0x40)));
  populate_param_block_and_call_driver(param_1,param_3,*(uint8_t *)((int)param_3 + 0x50));
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x10),-0x7fffffed,1);
  FUN_10456fbe((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (short)(1));
  return;
}
