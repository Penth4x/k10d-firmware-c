/* @k10d allocate_kernel_memory_block @ 0x1000dbd0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t allocate_kernel_memory_block(uint requested_bytes, uint32_t *out_block_ptr)

{
  bool found;
  int class_idx;
  int class_shift;
  uint32_t ret;
  int *node;
  uint *size_word;
  uint node_bytes;
  uint rem_bytes;
  uint want_bytes;
  uint *grant_ptr;

  /* Align the requested size up to a 4-byte boundary (minimum 12). */
  if (requested_bytes < 0xd) {
    want_bytes = 0xc;
  }
  else {
    want_bytes = requested_bytes + 3 & 0xfffffffc;
  }

  found = false;
  class_idx = 0;
  class_shift = 0;

  /* Find the smallest size class (32 << shift) that fits the request. */
  do {
    if (want_bytes < (uint)(0x20 << ((byte)class_shift & 0xf))) break;
    class_shift = class_shift + 3;
    class_idx = class_idx + 1;
  } while (class_shift < 0xf);

  /* Search free lists for size classes 0..5 for a block large enough. */
  if (class_idx < 6) {
    class_shift = class_idx << 3;
    do {
      node = *(int **)(class_shift + 0x6a000000);
      if (node != (int *)(class_shift + 0x6a000000)) {
        do {
          size_word = (uint *)(node + -1);
          node_bytes = *size_word * 4;
          if (want_bytes <= node_bytes) {
            found = true;
            break;
          }
          node = (int *)*node;
        } while (node != (int *)(class_shift + 0x6a000000));
      }
      if (found) break;
      class_idx = class_idx + 1;
      class_shift = class_shift + 8;
    } while (class_idx < 6);
  }

  if (found) {
    if (node_bytes < want_bytes + 0x10) {
      /* Block too small to split: use the entire block. */
      link_node_into_list(node);
      *size_word = *size_word | 0x80000000/*SDRAM*/;
      want_bytes = node_bytes;
      grant_ptr = size_word;
    }
    else {
      /* Split: carve off the requested portion, keep the remainder free. */
      rem_bytes = node_bytes - (want_bytes + 4);
      grant_ptr = (uint *)((int)node + rem_bytes);
      *grant_ptr = want_bytes >> 2 | 0x80000000/*SDRAM*/;
      *size_word = rem_bytes >> 2 | 0x40000000;
      grant_ptr[-1] = (uint)node;
      if ((0 < class_idx) && (rem_bytes < (uint)(0x20 << (((char)class_idx + -1) * '\x03' & 0xfU)))) {
        link_node_into_list(node);
        insert_into_timeout_queue_1000fc34(node, rem_bytes);
      }
    }
    /* Mark the block header as in-use (OR in 0x40000000). */
    grant_ptr = grant_ptr + 1;
    *(uint *)(want_bytes + (int)grant_ptr) = *(uint *)(want_bytes + (int)grant_ptr) | 0x40000000;
    ret = 1;
    *out_block_ptr = (uintptr_t)(grant_ptr);
  }
  else {
    ret = 0;
  }
  return ret;
}
