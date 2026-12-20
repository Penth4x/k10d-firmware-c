/* @k10d svc_screen_reset_repeat @ 0x10486a20
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 180_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void svc_screen_reset_repeat(int param_1)

{
  *(uint32_t *)(param_1 + 0x34) = 4;
  *(uint32_t *)(param_1 + 0x38) = 4;
  return;
}
