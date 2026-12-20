/* @k10d osd_display_driver_get_layer_b_rect @ 0x1048fad4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 193_sr_state_machine (unit names are model-proposed)
 * purpose:
 *   Constructs a 16-byte configuration structure on the stack based on a mode byte and
 *   copies it to the destination pointer.
 * summary:
 *   The function initializes a local 16-byte structure using several helper routines
 *   (allocate_and_init_widget, alloc_and_zero_two_words_1045bc0e,
 *   alloc_and_zero_two_words_1045c3bc). It reads a byte from param_2+0x34 to select
 *   specific parameters (0x280/0x1e0 or 0x500/0x2f8) which are passed to
 *   write_two_words_to_memory. Finally, it copies the resulting 16-byte block from the
 *   stack to the memory location pointed to by param_1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void osd_display_driver_get_layer_b_rect(void *dest_cfg_ptr, void *mode_desc_ptr)

{
  char mode_sel;
  uint32_t out_width;
  uint32_t out_height;
  int loop_next;
  int loop_idx;
  uint32_t ***cfg_local [9];
  uint32_t buf_a[2];
  uint32_t buf_b[2];

  /* cfg_local[0] = &cfg_local[5] encodes the dest_cfg_ptr - 32 offset
     in the original's frame layout; allocate_and_init_widget writes
     the 16-byte config block at that address. */
  cfg_local[0] = (uint32_t ***)&cfg_local[5];
  allocate_and_init_widget((uint32_t *)cfg_local[0]);
  alloc_and_zero_two_words_1045bc0e(buf_a);
  alloc_and_zero_two_words_1045c3bc(buf_b);
  store_two_words_to_memory(buf_a, 0, 0);
  copy_eight_bytes_1045bf68((uint32_t *)cfg_local[0], buf_a);

  /* mode selector byte at offset 0x34 in the mode descriptor */
  mode_sel = *(char *)((int)mode_desc_ptr + 0x34);
  if ((mode_sel == '\0') || (mode_sel == '\x01')) {
    out_width = 0x280;
    out_height = 0x1e0;
  }
  else if (mode_sel == '\x02') {
    out_width = 0x500;
    out_height = 0x2f8;
  }
  else {
    out_width = 0;
    out_height = 0;
  }

  write_two_words_to_memory(buf_b, out_width, out_height);
  copy_and_dispatch_two_params(cfg_local[0], buf_b);

  /* Copy 16 bytes from cfg_local+16 into cfg_local+0 (shift config block down) */
  loop_idx = 0x10;
  do {
    loop_next = loop_idx + -4;
    *(uint32_t *)((int)cfg_local + loop_idx) = *(uint32_t *)((int)cfg_local + loop_idx + 0x10);
    loop_idx = loop_next;
  } while (loop_next != 0);

  free_heap_if_flagged_1045c402(buf_b, 2);
  free_heap_block_if_flagged_1045bc54(buf_a, 2);
  destroy_text_widget(cfg_local[0], 2);

  /* Copy the 16-byte config block from cfg_local to dest_cfg_ptr */
  loop_idx = 0x10;
  do {
    loop_next = loop_idx + -4;
    *(uint32_t *)(loop_next + (int)dest_cfg_ptr) = *(uint32_t *)((int)cfg_local + loop_idx);
    loop_idx = loop_next;
  } while (loop_next != 0);
  return;
}
