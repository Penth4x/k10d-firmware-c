/* @k10d body_eeprom_editor_clear_exec_armed @ 0x1048a71a
 * name: verified (ROM-verified: URA3 Body EEPROM Hex Editor, clears exec_armed flag at +0x58 = 0)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Clears the exec_armed flag at offset +0x58 to 0 for the URA3 Body EEPROM Hex Editor.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

void body_eeprom_editor_clear_exec_armed(void *raw_self)

{
  BodyEepromEditor *self = (BodyEepromEditor *)(void *)raw_self;
  self->exec_armed = 0;
}
