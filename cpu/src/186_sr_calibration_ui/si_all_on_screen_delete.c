/* @k10d si_all_on_screen_delete @ 0x1048a7a2
 * name: verified (ROM-verified: SI_ALL_ON Superimpose Screen destructor, vtable 0x105b3a84)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Deleting destructor of class cls_105b3a84 (SI_ALL_ON Superimpose Screen).
 *   Resets the vtable, destroys members/base, frees the object when flags&1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

void si_all_on_screen_delete(cls_105b3a84 *raw_self, uint flags)

{
  SvcTaskScreen *self = (SvcTaskScreen *)(void *)raw_self;

  if (raw_self != (cls_105b3a84 *)0x0) {
    self->vtable = ((uintptr_t)&DAT_105b3a84/*ROM*/);
    self->task_vtable = ((uintptr_t)&DAT_105b3ab4/*ROM*/);
    cls_105a2af8_delete((cls_105a2af8 *)self->wake_flg, 2);
    cls_105a2c1c_delete((cls_105a2c1c *)self->task_base, 0);
    classic_menu_reg((int)raw_self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)raw_self);
    }
  }
}
