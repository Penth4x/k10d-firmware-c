/* @k10d ura4_menu_set_exec_armed @ 0x1051f5f4
 * Set exec_armed flag at +0x50.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void ura4_menu_set_exec_armed(int param_1)

{
  *(uint8_t *)(param_1 + 0x50) = 1;
}
