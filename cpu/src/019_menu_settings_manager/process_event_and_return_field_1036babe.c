/* @k10d process_event_and_return_field_1036babe @ 0x1036babe
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 019_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a buffer, processes an event via a helper, finalizes the buffer, and
 *   returns a field from the input structure.
 * summary:
 *   The function calls eventflag_clr_flg to initialize a 0x10-byte buffer at 0x80018088. It
 *   then calls init_object_with_three_fields_104c469e with the buffer address, param_1, and
 *   param_2, likely to process or store event data. Finally, it calls eventflag_wai_flg to
 *   finalize the buffer state and returns the value at offset 8 of the structure pointed to
 *   by param_1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
#include "sensor_pipe_buf_ops.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t process_event_and_return_field_1036babe(void *obj_ptr, uint32_t event_id)

{
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(0x80018088/*SDRAM*/)), (uint)(0x10));
  init_object_with_three_fields_104c469e(_DAT_8000439c/*SDRAM*/, obj_ptr, event_id);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)0x80018088/*SDRAM*/), 0x10, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(0x80018088/*SDRAM*/)), (uint)(0x10));
  return *(uint32_t *)((int)obj_ptr + 8);
}
