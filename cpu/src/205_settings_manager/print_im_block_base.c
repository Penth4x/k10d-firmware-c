/* ---------------------------------------------------------------------------
 * print_im_block_base.c — PrintImBlockBase (cls_105b5d94, 0x04 bytes: abstract PrintIM 0300 ROM block interface), 2 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "print_im_block_base.h"

/* @k10d print_im_block_base_new @ 0x104a171c
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b5d94; returns param_1)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b5d94 (vtable 0x105b5d94, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b5d94; returns param_1
 * @end */
void print_im_block_base_new(cls_105b5d94 *param_1)

{
  if ((param_1 != (cls_105b5d94 *)0x0) ||
     (param_1 = (cls_105b5d94 *)heap_alloc((void *)4), param_1 != (cls_105b5d94 *)0x0)) {
    param_1->field_0x0 = 0x105b5d94/*ROM*/;
  }
  return;
}

/* @k10d print_im_block_base_delete @ 0x104a173c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105b5d94: resets the vtable pointer and frees the
 *   object when the heap flag is set.
 * summary:
 *   Sets the object's first word to vtable 0x105b5d94, then calls heap_free on the object
 *   if param_2 bit 0 is set. Matches the standard Cfront deleting-destructor idiom (store
 *   vtable, free if flags&1). Called by the deleting destructors of cls_105b5f18 and
 *   cls_105b609c, consistent with cls_105b5d94 being a base class.
 * @end */
void print_im_block_base_delete(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105b5d94/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}
