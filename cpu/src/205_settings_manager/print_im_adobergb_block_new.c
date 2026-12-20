/* @k10d print_im_adobergb_block_new @ 0x104a175c
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b5f18; returns param_1)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b5f18 (vtable 0x105b5f18, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b5f18; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105b5d94 * print_im_adobergb_block_new(cls_105b5f18 *param_1)

{
  if ((param_1 != (cls_105b5f18 *)0x0) ||
     (param_1 = (cls_105b5f18 *)heap_alloc((void *)4), param_1 != (cls_105b5f18 *)0x0)) {
    print_im_block_base_new((cls_105b5d94 *)param_1);
    ((cls_105b5d94 *)param_1)->field_0x0 = 0x105b5f18/*ROM*/;
  }
  return (cls_105b5d94 *)param_1;
}
