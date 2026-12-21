/* @k10d aligned_pool_buf_release @ 0x104bcd58
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void aligned_pool_buf_release(cls_105b934c *param_1)

{
  void *pvVar1;
  
  if (param_1->field_0x4 != 0) {
    pvVar1 = (void *)get_system_heap();
    mempool_release_block(pvVar1,(char*)(param_1) ->field_0x4);
  }
  param_1->field_0x0 = 0;
  param_1->field_0x4 = 0;
  return;
}
