/* @k10d copy_word_from_global_to_offset_8 @ 0x1053197c
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies a 32-bit word from a global pointer's offset 0x20 into param_1+8 and calls a
 *   helper on param_1+0xc.
 * summary:
 *   Calls cpucom_channel_mgr_get_instance to obtain a pointer, dereferences offset
 *   0x20 of that pointer, and stores the result at param_1+8. Then calls wait_flg_obj with
 *   param_1+0xc and 0. Returns 1. The specific subsystem role is not determinable from the
 *   available callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "cpucom_channel_mgr.h"

uint32_t copy_word_from_global_to_offset_8(cls_1061e19c *param_1)

{
  int iVar1;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  param_1->field_0x8 = *(uint32_t *)(iVar1 + 0x20);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0xc), 0);
  return 1;
}
