/* @k10d cpucom_ring_check_up_pressed @ 0x10467508
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 144_table_bitmask_check (unit names are model-proposed)
 * purpose:
 *   Calls a helper passing param_1, a masked byte from DAT_105a7f88, and DAT_105a7f8c.
 * summary:
 *   The function forwards its single argument to cpucom_ring_is_key_pressed along with the
 *   low byte of DAT_105a7f88 and the value at DAT_105a7f8c. It performs no other operations
 *   and returns void. The roles of the globals and the callee are not determinable from
 *   this snippet alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void cpucom_ring_check_up_pressed(uint32_t param_1)

{
  cpucom_ring_is_key_pressed(param_1,_DAT_105a7f88/*ROM*/ & 0xff,DAT_105a7f8c/*ROM*/);
  return;
}
