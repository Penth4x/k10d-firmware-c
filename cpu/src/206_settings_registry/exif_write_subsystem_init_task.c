/* @k10d exif_write_subsystem_init_task @ 0x104a3652
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Creates a new object, stores it in param_1, and populates it with five values if
 *   initialization succeeds.
 * summary:
 *   Allocates a new instance of cls_105b63b0 and stores the pointer at param_1+4. Calls
 *   virtual slot 2 of the new object with argument 0. If the call returns non-zero, invokes
 *   the function at 0x104a2dd6 five times to set values at indices 0-4 (and 5) using data
 *   from param_1. Returns the success status of the virtual call.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool exif_write_subsystem_init_task(int param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)exif_write_task_new(0);
  *(int **)(param_1 + 4) = piVar1;
  iVar2 = (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0);
  if (iVar2 != 0) {
    exif_write_task_register_packer((int)(*(uint32_t *)(param_1 + 4)), (int)(0), (uint32_t)(*(uint32_t *)(param_1 + 8)));
    exif_write_task_register_packer((int)(*(uint32_t *)(param_1 + 4)), (int)(1), (uint32_t)(*(uint32_t *)(param_1 + 0xc)));
    exif_write_task_register_packer((int)(*(uint32_t *)(param_1 + 4)), (int)(2), (uint32_t)(*(uint32_t *)(param_1 + 0x10)));
    exif_write_task_register_packer((int)(*(uint32_t *)(param_1 + 4)), (int)(3), (uint32_t)(*(uint32_t *)(param_1 + 0x14)));
    exif_write_task_register_packer((int)(*(uint32_t *)(param_1 + 4)), (int)(4), (uint32_t)(*(uint32_t *)(param_1 + 0x18)));
    exif_write_task_register_packer((int)(*(uint32_t *)(param_1 + 4)), (int)(5), (uint32_t)(*(uint32_t *)(param_1 + 0x18)));
  }
  return iVar2 != 0;
}
