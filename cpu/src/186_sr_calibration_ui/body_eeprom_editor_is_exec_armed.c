/* @k10d body_eeprom_editor_is_exec_armed @ 0x1048a714
 * name: verified (ROM-verified: URA3 Body EEPROM Hex Editor, reads exec_armed flag at +0x58)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Reads the exec_armed flag at offset +0x58 for the URA3 Body EEPROM Hex Editor.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

uint8_t body_eeprom_editor_is_exec_armed(void *param_1)

{
  return body_eeprom_editor_read_exec_flag(param_1);
}
