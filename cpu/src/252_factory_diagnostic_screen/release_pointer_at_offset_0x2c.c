/* @k10d release_pointer_at_offset_0x2c @ 0x104e4722
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void release_pointer_at_offset_0x2c(int param_1)

{
  if (*(int *)(param_1 + 0x2c) != 0) {
    call_lens_update_helper_1054705e((int)(*(int *)(param_1 + 0x2c)), (int)(0xffffffff), (int)(0x20), (void *)(init_object_with_vtable_and_flag), (uint32_t)(free_heap_block_if_valid), (uint32_t)(0));
    *(uint32_t *)(param_1 + 0x2c) = 0;
  }
  return;
}
