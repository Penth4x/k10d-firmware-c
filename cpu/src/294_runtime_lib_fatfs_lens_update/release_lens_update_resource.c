/* @k10d release_lens_update_resource @ 0x1053dcb8
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Frees the object stored at offset 0x70 of the lens firmware update context if it is
 *   non-null.
 * summary:
 *   Checks the pointer at param_1+0x70; if non-zero, calls fatfs_pool_free on
 *   it and then nulls the field. This is a standard cleanup/teardown step for a resource
 *   held by the lens firmware update module. The specific nature of the resource at 0x70 is
 *   not revealed by the callee name.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_driver.h"

uint32_t release_lens_update_resource(void *ctx)

{
  void *sub_obj = *(void **)((int)ctx + 0x70);
  if (sub_obj != 0) {
    fatfs_pool_free(sub_obj);
    *(uint32_t *)((int)ctx + 0x70) = 0;
  }
  return 0;
}
