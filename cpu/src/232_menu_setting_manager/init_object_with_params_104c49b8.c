/* @k10d init_object_with_params_104c49b8 @ 0x104c49b8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "async_listener_slot.h"

void init_object_with_params_104c49b8(int param_1,int param_2,uint16_t param_3,uint8_t param_4,uint8_t param_5)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),(void *)param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint16_t *)(param_1 + 0xa2) = param_3;
  *(uint8_t *)(param_1 + 0xa4) = param_4;
  *(uint8_t *)(param_1 + 0xa5) = param_5;
  *(uint8_t *)(param_1 + 0x9c) = 0;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x8000);
  return;
}
