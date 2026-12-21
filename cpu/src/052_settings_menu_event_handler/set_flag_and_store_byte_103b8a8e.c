/* @k10d set_flag_and_store_byte_103b8a8e @ 0x103b8a8e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 052_settings_menu_event_handler (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
void set_flag_and_store_byte_103b8a8e(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 100) = param_2;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x48)), 0x20);
  return;
}
