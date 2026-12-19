/* @k10d ptr_vec_insert @ 0x1045cb38
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Expands a dynamic buffer by allocating new memory and copying data when capacity is
 *   exceeded.
 * summary:
 *   The function checks if the current size (param_1[2] - param_1[1]) is less than 1. If
 *   so, it calculates a new size, calls a virtual method (slot 2) on the object at
 *   param_1[3] to allocate memory, and then uses helper functions to copy data and update
 *   pointers. If the buffer is not empty, it calls ptr_vec_copy_backward to handle the existing
 *   data. The logic is consistent with a dynamic array or buffer growth routine.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t ptr_vec_insert(int *buf, uint32_t *end_ptr, uint32_t *aux)
{
  uint32_t *new_base;
  int grow_words;
  int vtbl;

  new_base = (uint32_t *)buf[1];

  /* (buf[2] - buf[1]) / 4 with truncation toward zero; branch if >= 1 word */
  if ((int)(((uint)((buf[2] - (int)new_base) >> 1) >> 0x1e) + (buf[2] - (int)new_base)) >> 2 < 1)
  {
    /* grow_words = ((buf[1] - *buf) / 4) * 2, minimum 1 */
    grow_words = ((int)(((uint)((int)new_base - *buf >> 1) >> 0x1e) + ((int)new_base - *buf)) >> 2)
                 << 1;
    if (grow_words == 0) {
      grow_words = 1;
    }

    /* virtual call: allocator->alloc(grow_words) via vtable entry[2] */
    vtbl = *(int *)buf[3];
    new_base = (uint32_t *)
               (((vtbl_entry *)vtbl)[2].fn)(buf[3] + (int)((vtbl_entry *)vtbl)[2].adj, grow_words);
    if (new_base == (uint32_t *)0x0) {
      return 0;
    }

    /* copy old data: [old_base, end_ptr) -> new_base */
    ptr_vec_copy_forward(buf, (uint32_t *)*buf, end_ptr, new_base);

    /* copy aux word to new_base + aligned(end_ptr - old_base) */
    ptr_vec_fill_n(buf, (uint32_t *)
                         ((((uint)((int)end_ptr - *buf >> 1) >> 0x1e) +
                           ((int)end_ptr - *buf) & 0xfffffffc) + (int)new_base), 1, aux);

    /* copy old end_ptr word to new_base + aligned(end_ptr - old_base) + 4 */
    ptr_vec_copy_forward(buf, end_ptr, (uint32_t *)buf[1],
                 (uint32_t *)((int)new_base +
                 (((uint)((int)end_ptr - *buf >> 1) >> 0x1e) + ((int)end_ptr - *buf) &
                 0xfffffffc) + 4));

    /* zero the old buffer region */
    ptr_vec_zero_range(buf, (uint32_t *)*buf, (uint32_t *)buf[1]);

    /* virtual call: allocator->free(old_base) via vtable entry[3] */
    vtbl = *(int *)buf[3];
    (((vtbl_entry *)vtbl)[3].fn)(buf[3] + (int)((vtbl_entry *)vtbl)[3].adj, *buf);

    /* update descriptor: end = new_base + grow_words, base = new_base + old_size/4 + 1 */
    buf[2] = (int)(new_base + grow_words);
    buf[1] = (int)(new_base + ((int)(((uint)(buf[1] - *buf >> 1) >> 0x1e) +
                                      (buf[1] - *buf)) >> 2) + 1);
    *buf = (int)new_base;
  }
  else {
    /* compact: shift data down, advance end_ptr by one word */
    ptr_vec_copy_backward(buf, (int)end_ptr, new_base, (int)(end_ptr + 1));
    ptr_vec_fill_n(buf, end_ptr, 1, aux);
    buf[1] = buf[1] + 4;
  }
  return 1;
}
