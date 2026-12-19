/* @k10d ura4_menu_is_exec_armed @ 0x1051f5fc
 * Read exec_armed flag at +0x50.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint8_t ura4_menu_is_exec_armed(void *param_1)

{
  return *(uint8_t *)((int)param_1 + 0x50);
}
