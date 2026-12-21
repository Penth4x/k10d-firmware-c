/* @k10d process_event_and_release @ 0x104313b0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_semaphore.h"
#include "top_lcd_ctrl.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void process_event_and_release(int param_1,uint32_t *param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint uVar3;
  uint32_t uVar4;
  
  set_flag_and_conditional_call(*(uint32_t *)(param_1 + 0x30),1,1);
  if (*(char *)(param_2 + 0xb) != '\0') {
    *(uint8_t *)(param_1 + 0x2c) = 1;
    top_lcd_ctrl_set_backlight((TopLcdCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x34)),param_2[0xc],1);
  }
  iVar1 = alloc_and_init_event_node(*(uint32_t *)(param_1 + 0x38),param_2);
  if (iVar1 != 0) {
    rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x7c)), 8, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x7c)), 8);
  }
  if (param_2 != (uint32_t *)0x0) {
    cls_1059f170_destructor(param_2 + 5,2);
    cls_1059f170_destructor(param_2,2);
    heap_free((void *)param_2);
  }
  set_flag_and_conditional_call(*(uint32_t *)(param_1 + 0x30),0,1);
  uVar4 = *(uint32_t *)(param_1 + 0x38);
  uVar2 = read_field_at_offset_0x44(uVar4);
  uVar3 = get_field_at_offset_eight(uVar4,uVar2);
  if ((uVar3 & 1) != 0) {
    release_sem_and_set_flag((uint32_t *)(param_1 + 0x44));
  }
  top_lcd_ctrl_start_timer((TopLcdCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x34)));
  rtos_semaphore_signal((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x6c)));
  return;
}
