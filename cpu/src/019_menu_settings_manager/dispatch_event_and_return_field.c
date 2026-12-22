/* @k10d dispatch_event_and_return_field @ 0x1036b9ac
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 019_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sends an event to a queue at 0x80018088, calls a handler with param_1/param_2, and
 *   returns the 4th word of param_1.
 * summary:
 *   The function calls eventflag_clr_flg twice with the address 0x80018088 and value 2,
 *   likely to lock or signal a shared resource. It invokes
 *   init_object_with_three_fields_104c4608 with a global pointer, param_1, and param_2,
 *   then calls eventflag_wai_flg with the same address and a constant pointer. Finally, it
 *   returns the value stored at offset 8 of the object pointed to by param_1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
#include "sensor_pipe_buf_ops.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t dispatch_event_and_return_field(void *obj, uint32_t event_id)

{
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(0x80018088/*SDRAM*/)), (uint)(2));
  init_object_with_three_fields_104c4608(_DAT_8000439c/*SDRAM*/, (int)obj, event_id);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)0x80018088/*SDRAM*/), 2, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(0x80018088/*SDRAM*/)), (uint)(2));
  return ((uint32_t *)obj)[2];
}
