/* @k10d init_struct_and_call_handler_1036c1fe @ 0x1036c1fe
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 019_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a struct field and calls a handler with a stack-constructed argument block.
 * summary:
 *   The function writes the constant 0x80000 to offset 0xc of the object pointed to by
 *   param_1. It calls eventflag_clr_flg with a fixed SDRAM address and the same constant.
 *   It then constructs a 16-byte structure on the stack using params 4-7 and passes it,
 *   along with params 1-3, to init_object_with_seven_params.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
#include "sensor_pipe_buf_ops.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void init_struct_and_call_handler_1036c1fe(cls_105577f8 *mode_obj, uint32_t arg2, uint32_t arg3,
                                           uint32_t arg4, uint32_t arg5, uint32_t arg6, uint8_t arg7)
{
  uint32_t *stack_block;
  uint8_t stack_buf[16];

  stack_block = (uint32_t *)stack_buf;
  *(uint32_t *)((int)mode_obj + 0xc) = 0x80000;
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)0x80018088), (uint)0x80000);
  *stack_block = arg4;
  stack_block[1] = arg5;
  stack_block[2] = arg6;
  *(uint8_t *)((int)stack_block + 0xf) = arg7;
  init_object_with_seven_params(_DAT_8000439c, (int)mode_obj, arg2, arg3,
                                *stack_block, stack_block[1], stack_block[2],
                                *(uint8_t *)((int)stack_block + 0xf));
}
