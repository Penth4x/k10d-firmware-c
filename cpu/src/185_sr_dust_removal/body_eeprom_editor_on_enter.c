/* @k10d body_eeprom_editor_on_enter @ 0x1048a0a0
 * name: verified (ROM-verified: cls_105b3998 URA3 Body EEPROM Hex Editor controller, on_enter — clears exec_armed + renders screen)
 * unit: 185_sr_dust_removal (URA3 Body EEPROM Hex Editor controller + ReleaseAgingScreen)
 * purpose:
 *   On-enter handler for cls_105b3998 (URA3 Body EEPROM Hex Editor controller).
 *   Clears exec_armed flag, enables display output, renders the screen.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

int body_eeprom_editor_on_enter(cls_105b3998 *raw_self)

{
  BodyEepromEditor *self = (BodyEepromEditor *)(void *)raw_self;

  set_two_fields_to_four((int)raw_self);
  enable_display_output(raw_self);
  body_eeprom_editor_clear_exec_armed(raw_self);
  self->cursor_row = 0;
  body_eeprom_editor_render_and_exec((void *)raw_self);
  return (int)raw_self;
}
