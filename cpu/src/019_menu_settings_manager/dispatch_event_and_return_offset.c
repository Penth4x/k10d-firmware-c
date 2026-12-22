/* @k10d dispatch_event_and_return_offset @ 0x1036bbc8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 019_menu_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
#include "sensor_pipe_buf_ops.h"
uint32_t dispatch_event_and_return_offset(cls_10557c88_hdr *_self_p1, void *result_ptr, uint32_t dispatch_mode)
{
  uint32_t *event_obj = (uint32_t *)(void *)_self_p1;
  rtos_event_flag_clear((RtosEventFlag *)(void *)((void *)0x80018088), 0x80);
  init_object_with_two_ids_104c4728(_DAT_8000439c, (int)event_obj, result_ptr, dispatch_mode);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)0x80018088), 0x80, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((void *)0x80018088), 0x80);
  return event_obj[2];
}
