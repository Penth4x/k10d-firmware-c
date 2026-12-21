/* @k10d query_object_state_and_set_flag @ 0x1043529a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 124_ui_state_router (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_mutex.h"

uint32_t query_object_state_and_set_flag(int param_1,int *param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  if (param_2 != (int *)0x0) {
    rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x48)));
    iVar1 = (((vtbl_entry*)(*param_2))[4].fn)((int)((vtbl_entry*)(*param_2))[4].adj + (int)param_2,5);
    if (iVar1 == 0) {
      iVar1 = (((vtbl_entry*)(*param_2))[5].fn)((int)((vtbl_entry*)(*param_2))[5].adj + (int)param_2,5);
      if (iVar1 != 0) {
        *(uint32_t *)(param_1 + 0x44) = 1;
        uVar2 = 1;
      }
    }
    else {
      *(uint32_t *)(param_1 + 0x44) = 2;
      uVar2 = 1;
    }
    rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x48)));
  }
  return uVar2;
}
