/* @k10d configure_object_via_pointer_table @ 0x10501908
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "async_listener_slot.h"

void configure_object_via_pointer_table(int param_1,void *param_2,uint8_t *param_3)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x14),param_2);
  FUN_104537f0((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (int)(1));
  FUN_104537f0((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (int)(0));
  FUN_104538e2((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (int)(param_3[1]));
  FUN_104538a2((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (int)(param_3[2]));
  FUN_1045385e((uint32_t)(*(uint32_t *)(param_1 + 0xc)), (int)(*param_3));
  return;
}
