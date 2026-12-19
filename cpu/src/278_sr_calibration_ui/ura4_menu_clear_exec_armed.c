/* @k10d ura4_menu_clear_exec_armed @ 0x1051f602
 * URA4 menu: clear exec_armed flag at +0x50 to 0.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

void ura4_menu_clear_exec_armed(void *raw_self)

{
  Ura4MenuScreen *self = (Ura4MenuScreen *)(void *)raw_self;
  self->exec_armed = 0;
}
