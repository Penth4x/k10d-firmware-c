/* @k10d body_eeprom_editor_delete @ 0x10489d50
 * name: verified (ROM-verified: URA3 Body EEPROM Hex Editor controller destructor, vtable 0x105b3998)
 * unit: 185_sr_dust_removal (URA3 Body EEPROM Hex Editor controller + ReleaseAgingScreen)
 * purpose:
 *   Deleting destructor of class cls_105b3998 (URA3 Body EEPROM Hex Editor controller).
 *   Resets the vtable, destroys members/base, frees the object when flags&1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

void body_eeprom_editor_delete(cls_105b3998 *raw_self, uint flags)

{
  BodyEepromEditor *self = (BodyEepromEditor *)(void *)raw_self;

  if (raw_self != (cls_105b3998 *)0x0) {
    self->vtable = 0x105b3998u;
    classic_menu_reg((int)raw_self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)raw_self);
    }
  }
}
