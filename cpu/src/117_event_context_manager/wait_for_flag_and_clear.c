/* @k10d wait_for_flag_and_clear @ 0x10431ff6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 117_event_context_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
bool wait_for_flag_and_clear(void *param_1,int param_2)

{
  bool bVar1;
  int iVar2;
  
  if (param_2 == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = 1000;
  }
  bVar1 = rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x7c)), 0x80, (uint32_t *)(void *)((void *)0x0), iVar2);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x7c)), 0x80);
  return bVar1;
}
