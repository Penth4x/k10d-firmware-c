/* @k10d call_two_initializers_and_return_one @ 0x104d87ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 246_debug_menu_settings (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t call_two_initializers_and_return_one(uint32_t param_1)

{
  return_r4_passthrough_104d800e(param_1);
  ((uint32_t (*)())FUN_104d6dbc)();
  return 1;
}
