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

int body_eeprom_editor_on_enter(cls_105b3998 *param_1)

{
  set_two_fields_to_four((int)param_1);
  enable_display_output(param_1);
  body_eeprom_editor_clear_exec_armed(param_1);
  param_1->field_0x44 = 0;
  body_eeprom_editor_render_and_exec((void *)param_1);
  return (int)param_1;
}
