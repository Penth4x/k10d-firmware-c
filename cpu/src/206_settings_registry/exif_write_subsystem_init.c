/* @k10d exif_write_subsystem_init @ 0x104a3010
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x30000-byte block from heap pool 2 and stores it at offset 0x38, then
 *   calls five initializers.
 * summary:
 *   Retrieves the system heap descriptor and requests a 0x30000-byte block from pool index
 *   2 via mempool_get_block. The returned pointer is stored at param_1 + 0x38. The function
 *   then sequentially calls five unnamed helper functions (exif_write_subsystem_init_jpegs
 *   through exif_write_subsystem_init_task) passing param_1 as the sole argument. As
 *   virtual slot 2 of cls_105b6424, this likely serves as a post-construction
 *   initialization routine that sets up a large memory buffer and configures associated
 *   state.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void exif_write_subsystem_init(cls_105b6424 *param_1)

{
  void *pvVar1;
  void *puVar2;
  
  pvVar1 = (void *)get_system_heap();
  puVar2 = (void *)mempool_get_block(pvVar1,(void *)0x30000,2);
  param_1->field_0x38 = (uintptr_t)(puVar2);
  exif_write_subsystem_init_jpegs((int)(param_1));
  exif_write_subsystem_init_pef((int)(param_1));
  exif_write_subsystem_init_dng((int)(param_1));
  exif_write_subsystem_init_raw_packer((int)(param_1));
  exif_write_subsystem_init_task((int)(param_1));
  return;
}
