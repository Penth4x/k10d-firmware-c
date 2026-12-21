#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_pipe_pair_base.h"

/* @k10d cls_105b81b0_new @ 0x104b431c
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b81b0; returns param_1)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b81b0 (vtable 0x105b81b0, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b81b0; returns param_1
 * @end */
void usb_pipe_pair_base_new(UsbPipePairBase *self)
{
  if ((self != (UsbPipePairBase *)0x0) ||
     (self = (UsbPipePairBase *)heap_alloc((void *)4), self != (UsbPipePairBase *)0x0)) {
    self->vtable = 0x105b81b0/*ROM*/;
  }
  return;
}

/* @k10d cls_105b81b0_delete @ 0x104b433c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for cls_105b81b0: resets vtable and frees the object when the heap
 *   flag is set.
 * summary:
 *   Sets the object's vtable pointer to 0x105b81b0 (its own class vtable) to mark it as
 *   being destroyed. If param_2 bit 0 is set, calls heap_free to release the object. Called
 *   by deleting destructors of several other classes, consistent with a base-class cleanup
 *   pattern.
 * @end */
void usb_pipe_pair_base_delete(UsbPipePairBase *self, uint param_2)
{
  if ((self != (UsbPipePairBase *)0x0) && (self->vtable = 0x105b81b0/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}
