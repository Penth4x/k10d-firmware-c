/* @k10d body_eeprom_editor_new @ 0x10489cd4
 * name: verified (ROM-verified: URA3 Body EEPROM Hex Editor controller constructor, vtable 0x105b3998, 0x88 bytes)
 * unit: 185_sr_dust_removal (URA3 Body EEPROM Hex Editor controller + ReleaseAgingScreen)
 * purpose:
 *   Constructor of class cls_105b3998 (URA3 Body EEPROM Hex Editor controller).
 *   Heap-allocates the object when this is NULL, initializes all fields to 0, returns it.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

int body_eeprom_editor_new(cls_105b3998 *raw_self)

{
  if ((raw_self != (cls_105b3998 *)0x0) ||
     (raw_self = (cls_105b3998 *)heap_alloc((void *)0x88), raw_self != (cls_105b3998 *)0x0)) {
    BodyEepromEditor *self = (BodyEepromEditor *)(void *)raw_self;

    cls_105b2e98_new((cls_105b2e98 *)raw_self);
    self->vtable = 0x105b3998u;
    self->xfer_offset = 0;
    self->xfer_size = 0;
    self->xfer_buf_ptr = 0;
    self->exec_armed = 0;
    self->cursor_row = 0;
    self->addr_col = 0;
    self->data_col = 0;
    self->addr_nibbles[0] = 0;
    self->addr_nibbles[1] = 0;
    self->addr_nibbles[2] = 0;
    self->addr_nibbles[3] = 0;
    self->data_nibbles[0] = 0;
    self->data_nibbles[1] = 0;
    self->data_nibbles[2] = 0;
    self->data_nibbles[3] = 0;
    self->xfer_buf[0] = 0;
    self->xfer_buf[1] = 0;
  }
  return (int)raw_self;
}
