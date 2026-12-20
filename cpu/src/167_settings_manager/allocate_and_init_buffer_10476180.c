/* @k10d allocate_and_init_buffer_10476180 @ 0x10476180
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a buffer via helper, writes a 0x2e marker at offset 8, and copies data to
 *   offset 9.
 * summary:
 *   Normalizes param_3 to 0 if it is 1. Calls dcf_ext_registry_get_instance to get a
 *   context, then dcf_ext_registry_find_by_type to allocate a pointer. If successful, writes
 *   0x2e to *(param_2 + 8) and calls copy_null_terminated_string to copy data from the
 *   allocated pointer to param_2 + 9. Returns true if allocation succeeded.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "dcf_ext_registry.h"

bool allocate_and_init_buffer_10476180(uint32_t param_1,int param_2,int param_3)

{
  uint32_t uVar1;
  void *pvVar2;
  
  if (param_3 == 1) {
    param_3 = 0;
  }
  uVar1 = dcf_ext_registry_get_instance();
  pvVar2 = (void *)dcf_ext_registry_find_by_type((DcfExtRegistry *)(uintptr_t)uVar1,param_3);
  if (pvVar2 != 0) {
    *(uint8_t *)(param_2 + 8) = 0x2e;
    copy_null_terminated_string((char *)(param_2 + 9),pvVar2);
  }
  return pvVar2 != 0;
}
