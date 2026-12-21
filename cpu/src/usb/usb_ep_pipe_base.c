#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_ep_pipe_base.h"

/* @k10d cls_105b7f08_new @ 0x104b2872
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b7f08; returns param_1)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7f08 (vtable 0x105b7f08, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b7f08; returns param_1
 * @end */
void usb_ep_pipe_base_new(UsbEpPipeBase *self)
{
  if ((self != (UsbEpPipeBase *)0x0) ||
     (self = (UsbEpPipeBase *)heap_alloc((void *)sizeof(UsbEpPipeBase)), self != (UsbEpPipeBase *)0x0)) {
    self->vtable = 0x105b7f08/*ROM*/;
  }
  return;
}

/* @k10d cls_105b7f08_delete @ 0x104b2892
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105b7f08: resets the vtable pointer and frees the
 *   object when the heap flag bit 0 is set.
 * summary:
 *   Sets the first word of the object to the vtable address 0x105b7f08 (marking it
 *   deleted). If param_2 bit 0 is set, calls heap_free on the object. Called by the
 *   deleting destructors of cls_105b7f20, cls_105b7f38, and cls_105b7f50, indicating
 *   cls_105b7f08 is a base class. The object is 4 bytes (just the vtable pointer).
 * @end */
void usb_ep_pipe_base_delete(UsbEpPipeBase *self, uint param_2)
{
  if ((self != (UsbEpPipeBase *)0x0) && (self->vtable = 0x105b7f08/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}
