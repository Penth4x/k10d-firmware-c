#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_ep_base.h"

/* @k10d cls_105b74d8_new @ 0x104ad6f8
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b74d8; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b74d8 (vtable 0x105b74d8, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b74d8; returns param_1
 * @end */
void usb_ep_base_new(cls_105b74d8 *param_1)

{
  if ((param_1 != (cls_105b74d8 *)0x0) ||
     (param_1 = (cls_105b74d8 *)heap_alloc((void *)4), param_1 != (cls_105b74d8 *)0x0)) {
    param_1->field_0x0 = 0x105b74d8/*ROM*/;
  }
  return;
}

/* @k10d cls_105b74d8_delete @ 0x104ad718
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105b74d8: resets the vtable pointer and frees the
 *   object when the flag bit is set.
 * summary:
 *   Sets the object's first word (vtable pointer) to 0x105b74d8, then calls heap_free on
 *   the object if param_2 has bit 0 set. This matches the standard Cfront deleting-
 *   destructor idiom: store the vtable, then free if the heap-allocated flag is set. It is
 *   virtual slot 1 of cls_105b74d8 and is called by the deleting destructors of
 *   cls_105b7458 and cls_105b7498, indicating cls_105b74d8 is a base class.
 * @end */
void usb_ep_base_delete(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105b74d8/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}
