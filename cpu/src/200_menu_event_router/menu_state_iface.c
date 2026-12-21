#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "menu_state_iface.h"

/* @k10d menu_state_iface_new @ 0x104968d2
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b5224; returns param_1)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b5224 (vtable 0x105b5224, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b5224; returns param_1
 * @end */

void menu_state_iface_new(MenuStateInterface *self)

{
  if (self != NULL || (self = (MenuStateInterface *)heap_alloc((void *)4), self != NULL)) {
    self->vtable = (uint32_t)&DAT_105b5224; /* vtable pointer */
  }
}

/* @k10d menu_state_iface_delete @ 0x104968f2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Writes a vtable pointer into the object and frees it when the low bit of the flag
 *   parameter is set.
 * summary:
 *   Takes an object pointer and a flag word. If the pointer is non-NULL, it overwrites the
 *   first word with the address 0x105b5224 (the vtable of cls_105b5224). If bit 0 of the
 *   flag parameter is set, it calls heap_free on the object. This is the standard Cfront
 *   deleting-destructor pattern: reset the vtable to prevent double-delete, then release
 *   the heap block if the object was heap-allocated.
 * @end */

void menu_state_iface_delete(MenuStateInterface *self, uint param_2)

{
  if ((self != (MenuStateInterface *)0x0) && (self->vtable = (uint32_t)&DAT_105b5224/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}
