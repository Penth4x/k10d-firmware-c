/* @k10d lens_rom_editor_new @ 0x1051f60a
 * name: verified (ROM-verified: Lens ROM Editor constructor, vtable 0x105d6fa0, 0x88 bytes)
 * unit: 278_sr_calibration_ui
 * purpose:
 *   Constructor of class cls_105d6fa0 (Lens ROM Editor).
 *   Heap-allocates the object when this is NULL, initializes it, returns it.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

int lens_rom_editor_new(cls_105d6fa0 *raw_self)

{
  if ((raw_self != (cls_105d6fa0 *)0x0) ||
     (raw_self = (cls_105d6fa0 *)heap_alloc((void *)0x88), raw_self != (cls_105d6fa0 *)0x0)) {
    LensRomEditor *self = (LensRomEditor *)(void *)raw_self;

    cls_105b2e98_new((cls_105b2e98 *)raw_self);
    self->vtable = 0x105d6fa0u;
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
    self->field_7c = 0;
    self->field_7d = 0;
    self->field_7e = 0;
    self->field_80 = 0;
    self->xfer_byte = 0;
  }
  return (int)raw_self;
}
