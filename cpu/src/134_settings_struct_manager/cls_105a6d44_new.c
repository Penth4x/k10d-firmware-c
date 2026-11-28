/* @k10d cls_105a6d44_new @ 0x1045fd8c
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105a6d44; returns param_1)
 * unit: 134_settings_struct_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a6d44 (vtable 0x105a6d44, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105a6d44; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105b5264 * cls_105a6d44_new(cls_105a6d44 *obj)

{
  uint8_t *data_ptr;
  int words_left;

  if ((obj != (cls_105a6d44 *)0x0) ||
     (obj = (cls_105a6d44 *)heap_alloc((void *)0x14), obj != (cls_105a6d44 *)0x0)) {
    cls_105b5264_new((cls_105b5264 *)obj);
    ((cls_105b5264 *)obj)->field_0x0 = (uintptr_t)(&DAT_105a6d44/*ROM*/);
    data_ptr = (uint8_t *)obj + 4;
    words_left = 3;
    do {
      data_ptr[0] = 0;
      data_ptr[1] = 0;
      data_ptr[2] = 0;
      data_ptr[3] = 0;
      words_left = words_left + -1;
      data_ptr = data_ptr + 4;
    } while (-1 < words_left);
  }
  return (cls_105b5264 *)obj;
}
