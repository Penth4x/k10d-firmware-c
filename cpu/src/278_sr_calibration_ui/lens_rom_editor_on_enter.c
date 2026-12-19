/* @k10d lens_rom_editor_on_enter @ 0x1051f9d2
 * Initialize LENS ROM READ/WRITE Hex Editor on enter: set fields, enable display,
 * clear exec_armed, zero cursor_row, render.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

int lens_rom_editor_on_enter(cls_105d6fa0 *raw_self)

{
  LensRomEditor *self = (LensRomEditor *)(void *)raw_self;

  set_two_fields_to_four((int)raw_self);
  enable_display_output(raw_self);
  lens_rom_editor_clear_exec_armed(raw_self);
  self->cursor_row = 0;
  lens_rom_editor_render_and_exec((void *)raw_self);
  return (int)raw_self;
}
