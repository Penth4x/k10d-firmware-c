/* @k10d init_object_fields_and_buffers @ 0x10412fc0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Initializes a large object by copying a value from a global and calling helper
 *   functions to set up internal buffers and fields.
 * summary:
 *   The function takes a pointer to an object (param_1) and performs initialization. It
 *   calls camera_settings_mgr_get_instance to get a base address, copies a 4-byte
 *   value from offset 8 of that address to offset 0x7c of the object. It then calls
 *   rtos_task_alloc_and_create with parameters suggesting buffer setup (offset 0x1c, size
 *   0xc, 0x2000, 4). It calls wait_flg_obj three times to zero out or initialize fields at
 *   offsets 0x1538, 0x1540, and 0x1548. It calls forward_three_args_to_helper_10459d64
 *   twice to initialize fields at 0x1550 and 0x1558 with values 1 and 0x1f. Finally, it
 *   calls set_field_and_call_helper_1050b06c to initialize a field at 0x14bc with value
 *   0x1e. The function returns 1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_mutex.h"
#include "rtos_task.h"
#include "camera_settings_mgr.h"

uint32_t init_object_fields_and_buffers(cls_1059c10c *param_1)

{
  int iVar1;
  
  iVar1 = camera_settings_mgr_get_instance();
  param_1->field_0x7c = *(uint32_t *)(iVar1 + 8);
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2c1c),0xc,0x2000,4);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1[1].field_0x580), 0);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1[1].field_0x588), 0);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1[1].field_0x590), 0);
  rtos_mutex_create_auto((RtosMutex *)(void *)(uintptr_t)(&param_1[1].field_0x598), 1, 0x1f);
  rtos_mutex_create_auto((RtosMutex *)(void *)(uintptr_t)(&param_1[1].field_0x5a0), 1, 0x1f);
  set_field_and_call_helper_1050b06c(&param_1[1].field_0x504,0x1e);
  return 1;
}
