/* @k10d lens_rom_editor_on_enter @ 0x1051f9d2
 * Initialize LENS ROM READ/WRITE Hex Editor on enter: set fields, enable display,
 * clear exec_armed, zero cursor_row, render.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int lens_rom_editor_on_enter(cls_105d6fa0 *param_1)

{
  set_two_fields_to_four((int)param_1);
  enable_display_output(param_1);
  lens_rom_editor_clear_exec_armed(param_1);
  param_1->field_0x44 = 0;
  lens_rom_editor_render_and_exec((void *)param_1);
  return (int)param_1;
}
