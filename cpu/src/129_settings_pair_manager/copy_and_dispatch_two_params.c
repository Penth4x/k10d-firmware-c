/* @k10d copy_and_dispatch_two_params @ 0x1045bf82
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Copies 8 bytes from a stack buffer to a local array and passes it to a handler
 *   function.
 * summary:
 *   The function initializes a local structure via alloc_two_word_pair_1045c3dc, processes
 *   param_2 into another local buffer via clamp_difference_to_two_words, and then copies 8
 *   bytes from the first buffer to a second local array. It calls copy_four_words with
 *   param_1 and the copied data, followed by cleanup calls to free_heap_if_flagged_1045c402
 *   on both local buffers. The specific subsystem is not identifiable from the provided
 *   callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"

void copy_and_dispatch_two_params(void *dest_buf, void *src_ptr)

{
  int off;
  uint8_t dst_buf[8];
  uint32_t pair[2];               /* 8-byte pair filled by alloc_two_word_pair */
  uint8_t clamp_dest[8];
  int idx;

  gui_size_new((GuiSize *)(void *)pair, 1, 1);
  gui_size_sub_clamped((GuiSize *)(void *)clamp_dest, (const GuiSize *)(const void *)src_ptr, (const GuiSize *)(const void *)pair);
  /* copy the clamped pair into dst_buf (stock: the pair and clamp_dest are adjacent frame slots, and the
   * decompile read clamp_dest as &pair_lo + 4 / + 8) */
  idx = 8;
  do {
    off = idx - 4;
    *(uint32_t *)(dst_buf + off) = *(uint32_t *)(clamp_dest + off);
    idx = off;
  } while (off != 0);
  copy_four_words(dest_buf, (uint32_t *)dst_buf);
  gui_size_delete((GuiSize *)(void *)dst_buf, 2);
  gui_size_delete((GuiSize *)(void *)pair, 2);
  return;
}
