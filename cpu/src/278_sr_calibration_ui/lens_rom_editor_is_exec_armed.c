/* @k10d lens_rom_editor_is_exec_armed @ 0x1051ff76
 * LENS ROM READ/WRITE Hex Editor: read exec_armed flag at +0x58.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

uint8_t lens_rom_editor_is_exec_armed(int raw_self)

{
  LensRomEditor *self = (LensRomEditor *)(void *)raw_self;
  return self->exec_armed;
}
