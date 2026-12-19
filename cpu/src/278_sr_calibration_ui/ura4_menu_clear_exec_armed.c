/* @k10d ura4_menu_clear_exec_armed @ 0x1051f602
 * Clear exec_armed flag at +0x50.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void ura4_menu_clear_exec_armed(void *param_1)

{
  *(uint8_t *)((int)param_1 + 0x50) = 0;
}
