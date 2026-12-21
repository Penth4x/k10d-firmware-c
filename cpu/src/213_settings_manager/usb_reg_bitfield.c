#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_reg_bitfield.h"

/* @k10d merge_masked_word_fields @ 0x104acf56
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes a new value into a 32-bit word by clearing bits selected by a mask and ORing in
 *   new bits.
 * summary:
 *   The function reads the 32-bit value pointed to by *param_1, clears the bits where
 *   param_3 is set, and sets the bits where both param_2 and param_3 are set. It then
 *   writes the result back to the same location. The expression also ORs in param_1[2] and
 *   ANDs with param_1[3], which appear to be adjacent fields in the same structure, though
 *   their specific roles are not clear from this snippet alone. No callees are invoked.
 * @end */
void usb_reg_bitfield_write_masked(UsbRegBitfield *self,uint param_2,uint param_3)

{
  *(uint *)self->reg_addr =
       (*(uint *)self->reg_addr & self->keep_mask | self->set_mask) & (param_3 ^ 0xffffffff) | param_2 & param_3;
  return;
}

/* @k10d cls_105b7448_new @ 0x104acf86
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105b7448; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7448 (vtable 0x105b7448, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105b7448; returns param_1
 * @end */
void usb_reg_bitfield_new(UsbRegBitfield *self,void *param_2,uint32_t param_3,uint32_t param_4,
                     uint32_t param_5)

{
  if ((self != (UsbRegBitfield *)0x0) ||
     (self = (UsbRegBitfield *)heap_alloc((void *)0x14), self != (UsbRegBitfield *)0x0)) {
    self->vtable = 0x105b7448/*ROM*/;
    self->reg_addr = (uint32_t)(uintptr_t)param_2;
    self->reset_val = param_3;
    self->set_mask = param_4;
    self->keep_mask = param_5;
    *(uint32_t *)self->reg_addr = self->reset_val;
  }
  return;
}

/* @k10d cls_105b7448_delete @ 0x104acfce
 * name: verified (structural evidence: stores vtable 0x105b7448 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7448 (vtable 0x105b7448): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7448 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_reg_bitfield_delete(UsbRegBitfield *self,uint param_2)

{
  if (self != (UsbRegBitfield *)0x0) {
    self->vtable = 0x105b7448/*ROM*/;
    *(uint32_t *)self->reg_addr = self->reset_val;
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
