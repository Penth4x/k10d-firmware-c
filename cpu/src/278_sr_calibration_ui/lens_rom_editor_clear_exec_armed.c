/* @k10d lens_rom_editor_clear_exec_armed @ 0x1051ff7c
 * Clear exec_armed flag at +0x58.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void lens_rom_editor_clear_exec_armed(void *param_1)

{
  *(uint8_t *)((int)param_1 + 0x58) = 0;
}
