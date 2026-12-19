/* @k10d lens_rom_editor_clear_exec_armed @ 0x1051ff7c
 * LENS ROM READ/WRITE Hex Editor: clear exec_armed flag at +0x58 to 0.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

void lens_rom_editor_clear_exec_armed(void *param_1)

{
  *(uint8_t *)((int)param_1 + 0x58) = 0;
}
