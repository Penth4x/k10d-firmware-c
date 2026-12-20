/* @k10d fwupdater_draw_erase_program @ 0x1046995a
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with specific arguments only when the second parameter equals
 *   1.
 * summary:
 *   The function checks if param_2 is 1. If true, it calls
 *   fwupdater_draw_text_default with param_1, the constant 4, a value derived from
 *   DAT_800042d0, the address of DAT_105a82a0, and the constant 2. If param_2 is not 1, the
 *   function returns without performing any action. The role of the helper function and the
 *   data structures involved is not clear from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void fwupdater_draw_erase_program(void *param_1,int param_2)

{
  if (param_2 == 1) {
    fwupdater_draw_text_default(param_1,4,(uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1),(void *)&DAT_105a82a0/*ROM*/,2);
  }
  return;
}
