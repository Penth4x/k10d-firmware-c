/* @k10d osd_display_driver_get_layer_a_rect @ 0x1048f9f2
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 193_sr_state_machine (unit names are model-proposed)
 * purpose:
 *   Initializes a 16-byte context structure on the stack using helper functions and a mode-
 *   dependent size pair, then copies it to the destination pointer.
 * summary:
 *   The function sets up a local 16-byte structure (apppuStack_40) by calling a series of
 *   initialization helpers (allocate_and_init_widget, alloc_and_zero_two_words_1045bc0e,
 *   alloc_and_zero_two_words_1045c3bc, store_two_words_to_memory,
 *   copy_eight_bytes_1045bf68). It reads a mode byte from param_2+0x34 to select a pair of
 *   size values (0x280/0x1e0, 0x500/0x2f8, or 0/0) and passes them to
 *   write_two_words_to_memory. After calling copy_and_dispatch_two_params and several
 *   finalization helpers (free_heap_if_flagged_1045c402,
 *   free_heap_block_if_flagged_1045bc54, destroy_text_widget), it copies the resulting
 *   16-byte structure from the stack to the memory location pointed to by param_1. The
 *   specific subsystem is not identifiable from the provided callees or code.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void osd_display_driver_get_layer_a_rect(void *dest_base, void *mode_desc)

{
  char mode_sel;
  uint32_t out_width;
  uint32_t out_height;
  int off;
  int idx;
  uint32_t ***ctx_arr[9];
  uint32_t heap_pair_a[2];
  uint32_t heap_pair_b[2];

  /* param_1 - 0x20: base of the 16-word context record (decompiler maps to stack) */
  ctx_arr[0] = (uint32_t ***)(ctx_arr + 5);
  allocate_and_init_widget((uint32_t *)ctx_arr[0]);
  alloc_and_zero_two_words_1045bc0e(heap_pair_a);
  alloc_and_zero_two_words_1045c3bc(heap_pair_b);
  store_two_words_to_memory(heap_pair_a, 0, 0);
  copy_eight_bytes_1045bf68((uint32_t *)ctx_arr[0], heap_pair_a);

  mode_sel = *(char *)((int)mode_desc + 0x34);
  if ((mode_sel == '\0') || (mode_sel == '\x01')) {
    out_width  = 0x280;
    out_height = 0x1e0;
  }
  else if (mode_sel == '\x02') {
    out_width  = 0x500;
    out_height = 0x2f8;
  }
  else {
    out_width  = 0;
    out_height = 0;
  }

  write_two_words_to_memory(heap_pair_b, out_width, out_height);
  copy_and_dispatch_two_params(ctx_arr[0], heap_pair_b);

  /* copy 4 words: ctx[0..3] = ctx[4..7] (shift context record left by 16 bytes) */
  off = 0x10;
  do {
    idx = off - 4;
    *(uint32_t *)((int)ctx_arr + off) = *(uint32_t *)((int)ctx_arr + off + 0x10);
    off = idx;
  } while (idx != 0);

  free_heap_if_flagged_1045c402(heap_pair_b, 2);
  free_heap_block_if_flagged_1045bc54(heap_pair_a, 2);
  destroy_text_widget(ctx_arr[0], 2);

  /* copy 4 words: dest_base[0..3] = ctx_arr[0..3] */
  off = 0x10;
  do {
    idx = off - 4;
    *(uint32_t *)(idx + (int)dest_base) = *(uint32_t *)((int)ctx_arr + off);
    off = idx;
  } while (idx != 0);
}
