/* @k10d cls_105f9250_new @ 0x10527b78
 * name: verified (structural evidence: heap_alloc(0x254) when NULL; stores vtable 0x105f9250; returns param_1)
 * unit: 283_display_state_alloc (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105f9250 (vtable 0x105f9250, 0x254 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x254) when NULL; stores vtable 0x105f9250; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105f9250 * cls_105f9250_new(cls_105f9250 *obj)

{
  int byte_offset;
  int remaining_iters;
  cls_105f9250 *sub_obj_ptr;

  if ((obj != (cls_105f9250 *)0x0) ||
     (obj = (cls_105f9250 *)heap_alloc((void *)0x254), obj != (cls_105f9250 *)0x0)) {
    sub_obj_ptr = obj;
    if ((obj != (cls_105f9250 *)0x0) ||
       (sub_obj_ptr = (cls_105f9250 *)heap_alloc((void *)0x20c), sub_obj_ptr != (cls_105f9250 *)0x0)) {
      sub_obj_ptr->field_0x208 = (uintptr_t)(&DAT_105f91c0/*ROM*/);
      sub_obj_ptr->field_0x0 = 0;
      sub_obj_ptr->field_0x4 = 0;
      get_lens_fw_update_status((char *)sub_obj_ptr + 8, 0x10, 0x10,
                                (vec_ctor_fn)alloc_and_zero_16_bytes_10527af6);
      get_lens_fw_update_status((char *)sub_obj_ptr + 0x108, 0x10, 0x10,
                                (vec_ctor_fn)alloc_zeroed_16_byte_block);
    }
    obj->field_0x208 = (uintptr_t)(&DAT_105f9250/*ROM*/);
    obj->field_0x20c = 0;
    obj->field_0x210 = 0x100;
    remaining_iters = 3;
    byte_offset = 0;
    do {
      *(uint32_t *)((int)obj + 0x214 + byte_offset) = 0;
      *(uint32_t *)((int)obj + 0x218 + byte_offset) = 0;
      *(uint32_t *)((int)obj + 0x21c + byte_offset) = 0;
      *(uint32_t *)((int)obj + 0x220 + byte_offset) = 0;
      remaining_iters = remaining_iters + -1;
      byte_offset = byte_offset + 0x10;
    } while (-1 < remaining_iters);
  }
  return obj;
}
