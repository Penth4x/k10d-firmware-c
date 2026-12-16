/* @k10d allocate_and_link_buffer_chain @ 0x104e5752
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Allocates a chain of 800-byte buffers and stores their pointers in a struct at
 *   param_1+0x54.
 * summary:
 *   Calls get_lens_fw_update_status to obtain a base address. If non-zero, it iterates
 *   three times, allocating 800-byte blocks via copy_string_to_struct_offset and storing
 *   the resulting pointers at offsets 4, 8, and 12 from param_1+0x54. The function also
 *   contains switch statements that appear to be decompilation artifacts or early-exit
 *   paths, but the primary logic is the sequential buffer allocation and pointer storage.
 *   Returns 1 on success or 0 if the initial allocation check fails.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t allocate_and_link_buffer_chain(int param_1)

{
  int buf;
  uint i;

  buf = get_lens_fw_update_status(0, 7, 0x320, (vec_ctor_fn)cls_105c1150_new);
  if (buf == 0) {
    return 0;
  }
  /* six 800-byte records after the first, each linked at param_1 + 0x58 + 4*i and named from
     factory_diag_strings[i] (stock: an unrolled-by-3 loop that picks the name through a jump table) */
  for (i = 0; i < 6; i++) {
    *(int *)(param_1 + 0x58 + i * 4) = buf + 800 * (i + 1);
    copy_string_to_struct_offset(buf + 800 * (i + 1), factory_diag_strings[i]);
  }
  return 1;
}
