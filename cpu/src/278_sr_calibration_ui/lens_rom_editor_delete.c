/* @k10d lens_rom_editor_delete @ 0x1051f682
 * name: verified (ROM-verified: Lens ROM Editor destructor, vtable 0x105d6fa0)
 * unit: 278_sr_calibration_ui
 * purpose:
 *   Deleting destructor of class cls_105d6fa0 (Lens ROM Editor).
 *   Resets the vtable, destroys members/base, frees the object when flags&1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

void lens_rom_editor_delete(cls_105d6fa0 *raw_self, uint flags)

{
  LensRomEditor *self = (LensRomEditor *)(void *)raw_self;

  if (raw_self != (cls_105d6fa0 *)0x0) {
    self->vtable = 0x105d6fa0u;
    classic_menu_reg((int)raw_self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)raw_self);
    }
  }
}
