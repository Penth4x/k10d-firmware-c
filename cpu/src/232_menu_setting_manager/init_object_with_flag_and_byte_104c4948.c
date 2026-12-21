/* @k10d init_object_with_flag_and_byte_104c4948 @ 0x104c4948
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "async_listener_slot.h"

void init_object_with_flag_and_byte_104c4948(int param_1,void *param_2,uint8_t param_3)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint8_t *)(param_1 + 0xa0) = param_3;
  *(uint8_t *)(param_1 + 0x9c) = 1;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x2000);
  return;
}
