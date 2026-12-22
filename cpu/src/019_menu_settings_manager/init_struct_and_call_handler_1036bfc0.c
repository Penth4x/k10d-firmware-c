/* @k10d init_struct_and_call_handler_1036bfc0 @ 0x1036bfc0
 * name: model (proposed by the local model from the decompile, confidence 0.30)
 * unit: 019_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a field in a struct and calls a handler with the struct and additional
 *   parameters.
 * summary:
 *   The function sets the field at offset 0xc of the struct pointed to by param_1 to
 *   0x8000. It then calls eventflag_clr_flg with constants 0x80018088 and 0x8000. Finally,
 *   it calls init_object_with_params_104c4a00 with a global pointer, the struct, and the
 *   remaining parameters. The specific roles of the callees and the struct are not
 *   determinable from the provided information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
#include "sensor_pipe_buf_ops.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void init_struct_and_call_handler_1036bfc0(cls_105579a8 *mode_mgr, uint16_t obj_id, uint8_t sub_id, uint8_t setting_val)

{
  uint8_t arg5_buf[4];

  *(uint32_t *)((uint8_t *)mode_mgr + 0xc) = 0x8000;
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)0x80018088), 0x8000);
  arg5_buf[3] = setting_val;
  init_object_with_params_104c4a00(_DAT_8000439c, (int)mode_mgr, obj_id, sub_id, arg5_buf[3]);
  return;
}
