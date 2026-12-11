/* @k10d call_two_helpers_with_fixed_args @ 0x10520af4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void call_two_helpers_with_fixed_args(void)

{
  uint32_t uVar1;
  
  uVar1 = FUN_1052098e((int)(0x1000c310/*ROM*/));
  FUN_105208fa((int)(0x8005a2bc/*SDRAM*/), (int)(uVar1), (int)(0x100));
  return;
}
