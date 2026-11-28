/* @k10d cls_105a6e1c_new @ 0x104600de
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105a6e1c; returns param_1)
 * unit: 135_menu_context_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a6e1c (vtable 0x105a6e1c, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105a6e1c; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105b5264 * cls_105a6e1c_new(cls_105a6e1c *this_ptr)

{
  uint8_t *data_base;
  int remaining_words;

  if ((this_ptr != (cls_105a6e1c *)0x0) ||
     (this_ptr = (cls_105a6e1c *)heap_alloc((void *)0x14), this_ptr != (cls_105a6e1c *)0x0)) {
    cls_105b5264_new((cls_105b5264 *)this_ptr);
    ((cls_105b5264 *)this_ptr)->field_0x0 = (uintptr_t)(&DAT_105a6e1c/*ROM*/);
    /* zero the 16 data bytes at offsets 4..19 (4 words after the vtable pointer) */
    data_base = (uint8_t *)((int)this_ptr + 4);
    remaining_words = 3;
    do {
      data_base[0] = 0;
      data_base[1] = 0;
      data_base[2] = 0;
      data_base[3] = 0;
      remaining_words = remaining_words + -1;
      data_base = data_base + 4;
    } while (-1 < remaining_words);
  }
  return (cls_105b5264 *)this_ptr;
}
