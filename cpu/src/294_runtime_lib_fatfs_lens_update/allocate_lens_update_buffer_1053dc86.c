/* @k10d allocate_lens_update_buffer_1053dc86 @ 0x1053dc86
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x204-byte buffer for lens firmware update and stores the pointer in the
 *   context structure.
 * summary:
 *   Calls fatfs_pool_alloc to allocate 0x204 bytes. On success, initializes the first word
 *   of the buffer to 0x100 and stores the pointer at offset 0x70 of the context object
 *   passed in param_1. Returns 0 on success or -12 (0xfffffff4) on allocation failure. The
 *   module context indicates this is part of the lens firmware update process.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_driver.h"

uint32_t allocate_lens_update_buffer_1053dc86(void *ctx)

{
  uint32_t *lens_buf;
  uint32_t status;

  lens_buf = (uint32_t *)fatfs_pool_alloc((void *)0x204);
  if (lens_buf == (uint32_t *)0x0) {
    status = 0xfffffff4;
  }
  else {
    *lens_buf = 0x100;
    *(uint32_t **)((int)ctx + 0x70) = lens_buf;
    status = 0;
  }
  return status;
}
