/* @k10d release_three_heap_blocks @ 0x1050740a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_heap_pool.h"

void release_three_heap_blocks(cls_105d51fc *param_1)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,(char*)(param_1) ->field_0x310);
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,(char*)(param_1) ->field_0x314);
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,(char*)(param_1) ->field_0x318);
  return;
}
