#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_fsm_base.h"

/* @k10d cls_105b7da4_new @ 0x104b0542
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105b7da4; returns param_1)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7da4 (vtable 0x105b7da4, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105b7da4; returns param_1
 * @end */
void usb_fsm_base_new(UsbFsmBase *self)
{
  if ((self != (UsbFsmBase *)0x0) ||
     (self = (UsbFsmBase *)heap_alloc((void *)sizeof(UsbFsmBase)), self != (UsbFsmBase *)0x0)) {
    self->vtable = 0x105b7da4/*ROM*/;
    self->active = 0;
    self->state = 0;
  }
  return;
}

/* @k10d cls_105b7da4_delete @ 0x104b056c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105b7da4: resets the vtable and frees the object when
 *   the flag bit is set.
 * summary:
 *   Takes a this pointer (param_1) and a flags word (param_2). If the object is non-NULL,
 *   it overwrites the vtable pointer at offset 8 with 0x105b7da4 (the class's own vtable)
 *   to mark the object as destroyed. If bit 0 of param_2 is set, it calls heap_free to
 *   release the object. This is virtual slot 1 of cls_105b7da4 and follows the standard
 *   Cfront deleting-destructor idiom.
 * @end */
void usb_fsm_base_delete(UsbFsmBase *self, uint param_2)
{
  if ((self != (UsbFsmBase *)0x0) && (self->vtable = 0x105b7da4/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d initialize_object_and_call_virtual_slot_2 @ 0x104b058e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_fsm_base_reset_and_start(UsbFsmBase *self)
{
  self->active = 0;
  self->state = 0;
  (((vtbl_entry *)(uintptr_t)self->vtable)[2].fn)((int)((vtbl_entry *)(uintptr_t)self->vtable)[2].adj + (int)(uintptr_t)self);
  return;
}

/* @k10d set_flag_and_return_bool @ 0x104b05b2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
bool usb_fsm_base_set_state(UsbFsmBase *self, int state)
{
  self->state = state;
  return state != 0;
}
