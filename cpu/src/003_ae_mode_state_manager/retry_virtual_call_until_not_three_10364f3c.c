/* @k10d retry_virtual_call_until_not_three_10364f3c @ 0x10364f3c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 003_ae_mode_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int retry_virtual_call_until_not_three_10364f3c(cls_10559218 *obj, int arg2, int arg3,
                                                int vtbl_base, uint32_t mode_id)
{
  int handler_result;
  int retry_count;
  uintptr_t sp;
  int *mode_id_slot;
  uint8_t local_24 [4];
  
  mode_id_slot = (int *)local_24;
  retry_count = 0;
  do {
    (((vtbl_entry*)(*(int *)(vtbl_base + 0x14)))[2].fn)
              (((vtbl_entry*)(*(int *)(vtbl_base + 0x14)))[2].adj + vtbl_base,arg2,arg3,vtbl_base);
    *mode_id_slot = mode_id;
    handler_result = call_handler_with_two_args(obj,arg2,arg3,vtbl_base,*mode_id_slot);
    if (handler_result != 3) break;
    retry_count++;
  } while (retry_count < 5);
  if (handler_result == 3) {
    handler_result = 0;
  }
  return handler_result;
}
