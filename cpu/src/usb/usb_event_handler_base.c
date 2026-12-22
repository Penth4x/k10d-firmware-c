#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_event_handler_base.h"
#include "sys_buf_state_ops_a.h"

/* @k10d cls_105b7d6c_new @ 0x104b04fe
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b7d6c; returns param_1)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7d6c (vtable 0x105b7d6c, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b7d6c; returns param_1
 * @end */
void usb_event_handler_base_new(UsbEventHandlerBase *self)
{
  if ((self != (UsbEventHandlerBase *)0x0) ||
     (self = (UsbEventHandlerBase *)heap_alloc((void *)sizeof(UsbEventHandlerBase)), self != (UsbEventHandlerBase *)0x0)) {
    self->vtable = 0x105b7d6c/*ROM*/;
  }
  return;
}

/* @k10d cls_105b7d6c_delete @ 0x104b051e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105b7d6c: resets the vtable and frees the object when
 *   the flag bit is set.
 * summary:
 *   Sets the first word of the object to its own vtable address 0x105b7d6c, then calls
 *   heap_free on the object pointer if param_2 has bit 0 set. This matches the standard
 *   Cfront deleting-destructor idiom (store vtable, free if heap-allocated). It is virtual
 *   slot 1 of cls_105b7d6c and is invoked by cls_105bca70_delete, indicating it is a base-
 *   class or member destructor.
 * @end */
void usb_event_handler_base_delete(UsbEventHandlerBase *self, uint param_2)
{
  if ((self != (UsbEventHandlerBase *)0x0) && (self->vtable = 0x105b7d6c/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d return_1_stub_104b053e @ 0x104b053e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 214_settings_manager (address-natural: after cls_105b7d6c_delete 0x104b051e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t usb_event_handler_base_default_ok(void)
{
  return 1;
}
