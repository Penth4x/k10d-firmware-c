/* @k10d ura4_menu_set_exec_armed @ 0x1051f5f4
 * URA4 menu: set exec_armed flag at +0x50 to 1.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

void ura4_menu_set_exec_armed(int param_1)

{
  *(uint8_t *)(param_1 + 0x50) = 1;
}
