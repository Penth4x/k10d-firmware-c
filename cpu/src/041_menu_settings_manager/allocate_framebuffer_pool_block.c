/* @k10d allocate_framebuffer_pool_block @ 0x1039d89a
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 041_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a large memory pool block and initializes framebuffer-like geometry fields in
 *   the object.
 * summary:
 *   The function calls rtos_task_alloc_and_create and wait_flg_obj on object sub-structures,
 *   then allocates a 0x96100-byte block from the system heap pool 0. It stores the pointer
 *   at offset 0x98 and sets up a series of offsets and dimensions (0x280, 0x1e0) at offsets
 *   0xa0-0xb8, resembling a framebuffer or buffer descriptor initialization. Finally, it
 *   calls rtos_alarm_create on offset 0x20 and returns 1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_heap_pool.h"
#include "rtos_task.h"
#include "rtos_alarm.h"

uint32_t allocate_framebuffer_pool_block(cls_10564150 *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2c1c),0x10,0x1000,4);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0xcc), 0);
  pvVar1 = (void *)get_system_heap();
  uVar2 = mempool_get_block((RtosHeapPool *)pvVar1,(void *)0x96100,0);
  param_1->field_0x98 = uVar2;
  param_1->field_0xa0 = 2;
  param_1->field_0xa4 = param_1->field_0x98;
  param_1->field_0xa8 = param_1->field_0x98 + 0x4b000;
  param_1->field_0xac = param_1->field_0x98 + 0x5dc00;
  param_1->field_0xb0 = 0x280;
  param_1->field_0xb2 = 0x1e0;
  param_1->field_0xb4 = 0x280;
  param_1->field_0xb6 = 0;
  param_1->field_0xb8 = 0;
  rtos_alarm_create((RtosAlarm *)(&param_1->field_0x20));
  return 1;
}
