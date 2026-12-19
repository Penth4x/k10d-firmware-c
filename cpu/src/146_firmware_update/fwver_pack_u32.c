/* @k10d call_two_helpers_then_third @ 0x104677b6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 146_firmware_update (unit names are model-proposed)
 * purpose:
 *   Calls two helper functions with raw_self, then passes their return values to a third
 *   function.
 * summary:
 *   The function takes a single argument, calls combine_two_lookup_results and
 *   combine_two_byte_values with that argument, and passes the two return values along with
 *   the original argument to fwver_pack_u32_halves. All three callees are unnamed,
 *   so the specific subsystem or behavior cannot be determined from the pseudocode alone.
 *   The module context suggests firmware update, but the code does not reveal specific
 *   update operations.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void call_two_helpers_then_third(uint32_t raw_self)
{
  uint32_t uval1;
  uint32_t uval2;

  uval1 = combine_two_lookup_results(raw_self);
  uval2 = combine_two_byte_values(raw_self);
   fwver_pack_u32_halves(raw_self, uval1, uval2);
}
