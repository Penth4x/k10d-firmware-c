/* @k10d cls_105a705c_new @ 0x10460c2a
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105a705c; returns param_1)
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a705c (vtable 0x105a705c, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105a705c; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105b5264 * cls_105a705c_new(cls_105a705c *this_ptr)

{
  int byte_off;
  int iter;

  if ((this_ptr != (cls_105a705c *)0x0) ||
     (this_ptr = (cls_105a705c *)heap_alloc((void *)0x10), this_ptr != (cls_105a705c *)0x0)) {
    cls_105b5264_new((cls_105b5264 *)this_ptr);
    ((cls_105b5264 *)this_ptr)->field_0x0 = (uint32_t)(&DAT_105a705c/*ROM*/);
    byte_off = 0;
    iter = 2;
    do {
      *(uint8_t *)((int)this_ptr + 4 + byte_off)     = 0;
      *(uint8_t *)((int)this_ptr + 4 + byte_off + 1) = 0;
      *(uint8_t *)((int)this_ptr + 4 + byte_off + 2) = 0;
      iter = iter + -1;
      byte_off = byte_off + 3;
    } while (-1 < iter);
  }
  return (cls_105b5264 *)this_ptr;
}
