/* @k10d count_active_entries_in_seven_slots_10513924 @ 0x10513924
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_mutex.h"

int count_active_entries_in_seven_slots_10513924(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 0;
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  iVar3 = 7;
  iVar1 = 0;
  do {
    iVar2 = *(int *)(param_1 + iVar1 + 0x1c);
    if (((iVar2 == 4) || (iVar2 == 2)) || (iVar2 == 3)) {
      iVar4 = iVar4 + 1;
    }
    iVar2 = *(int *)(param_1 + iVar1 + 0x8f4);
    if (((iVar2 == 4) || (iVar2 == 2)) || (iVar2 == 3)) {
      iVar4 = iVar4 + 1;
    }
    iVar2 = *(int *)(param_1 + iVar1 + 0x11cc);
    if (((iVar2 == 4) || (iVar2 == 2)) || (iVar2 == 3)) {
      iVar4 = iVar4 + 1;
    }
    iVar2 = *(int *)(param_1 + iVar1 + 0x1aa4);
    if (((iVar2 == 4) || (iVar2 == 2)) || (iVar2 == 3)) {
      iVar4 = iVar4 + 1;
    }
    iVar2 = *(int *)(param_1 + iVar1 + 0x237c);
    if (((iVar2 == 4) || (iVar2 == 2)) || (iVar2 == 3)) {
      iVar4 = iVar4 + 1;
    }
    iVar3 = iVar3 + -1;
    iVar1 = iVar1 + 0x2c38;
  } while (-1 < iVar3);
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  return iVar4;
}
