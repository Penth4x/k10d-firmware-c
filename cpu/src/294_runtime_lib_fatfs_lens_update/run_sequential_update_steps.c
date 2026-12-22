/* @k10d run_sequential_update_steps @ 0x10537c70
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Executes a chain of update steps in order, aborting on the first failure and calling
 *   matching cleanup functions.
 * summary:
 *   The function calls allocate_lens_update_buffer_1053dc86,
 *   validate_update_parameter_block, allocate_lens_update_context,
 *   allocate_lens_update_buffer_1053d014, and alloc_lens_fw_update_ctx sequentially,
 *   returning the error code from the first step that fails. On success, it writes an
 *   8-byte pattern to offsets 0x78-0x7f of the context and sets the first byte to 0x01 if
 *   it was not already 0x11. On failure, it invokes corresponding cleanup functions
 *   (release_lens_update_context_1053d0ac, free_lens_fw_update_buffers,
 *   release_lens_update_resource) and sets the first byte of the context to 0x00.
 * @end */
#include "frv_intrinsics.h"
#include "fatfs_transfer_ops.h"
#include "globals.h"
#include "funcs.h"
#include "fatfs_sector_ops.h"
#include "fatfs_node_ops.h"
#include "fatfs_ctx_ops.h"

int run_sequential_update_steps(char *ctx)

{
  int status;

  status = allocate_lens_update_buffer_1053dc86(ctx);
  if (status == 0) {
    status = validate_update_parameter_block(ctx);
    if ((status == 0) && (status = allocate_lens_update_context(ctx), status == 0)) {
      status = allocate_lens_update_buffer_1053d014(ctx);
      if (status == 0) {
        status = alloc_lens_fw_update_ctx(ctx);
        if (status == 0) {
          /* Two 32-bit word stores (big-endian):
             *(uint32_t*)(ctx+0x78) = 1  -> bytes 0x78..0x7b = {0,0,0,1}
             *(uint32_t*)(ctx+0x7c) = 0  -> bytes 0x7c..0x7f = {0,0,0,0}
          */
          ctx[0x78] = '\0';
          ctx[0x79] = '\0';
          ctx[0x7a] = '\0';
          ctx[0x7b] = '\x01';
          ctx[0x7c] = '\0';
          ctx[0x7d] = '\0';
          ctx[0x7e] = '\0';
          ctx[0x7f] = '\0';
          if (*ctx != '\x11') {
            *ctx = '\x01';
          }
          return 0;
        }
        release_lens_update_context_1053d0ac((int)ctx);
      }
      free_lens_fw_update_buffers(ctx);
    }
    release_lens_update_resource(ctx);
  }
  *ctx = '\0';
  return status;
}
