/* @k10d lens_rom_editor_set_exec_armed @ 0x1051ff6e
 * LENS ROM READ/WRITE Hex Editor: set exec_armed flag at +0x58 to 1.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

void lens_rom_editor_set_exec_armed(int raw_self)

{
  LensRomEditor *self = (LensRomEditor *)(void *)raw_self;
  self->exec_armed = 1;
}
