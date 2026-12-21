/* @k10d allocate_pool_block_for_object_1041812a @ 0x1041812a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_mutex.h"
#include "rtos_heap_pool.h"

uint32_t allocate_pool_block_for_object_1041812a(int param_1,int param_2)

{
  void *pvVar1;
  int iVar2;
  uint32_t uVar3;
  
  uVar3 = 1;
  if (*(int *)(param_2 + 0x38) == 0) {
    rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
    pvVar1 = (void *)get_system_heap();
    iVar2 = mempool_get_block(pvVar1,*(void **)(param_2 + 0x60),0);
    rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
    if (iVar2 == 0) {
      uVar3 = 0;
    }
    else {
      (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[3].fn)
                (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[3].adj + param_2,iVar2);
      *(int *)(*(int *)(param_2 + 0x7e4) + 4) = iVar2;
    }
  }
  return uVar3;
}
