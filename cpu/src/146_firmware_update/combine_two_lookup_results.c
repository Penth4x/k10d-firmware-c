/* @k10d combine_two_lookup_results @ 0x10467792
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 146_firmware_update (unit names are model-proposed)
 * purpose:
 *   Calls a lookup helper twice with indices 3 and 2, then combines the two results via a
 *   second helper.
 * summary:
 *   The function takes raw_self and calls fwver_read_masked_byte twice with constants 3
 *   and 2 (and 0xff) to obtain two values. It then passes raw_self and those two values to
 *   fwver_pack_u16_be, returning the result. The module context is
 *   firmware_update, but the specific camera subsystem role is not determinable from the
 *   pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t combine_two_lookup_results(uint32_t raw_self)

{
  uint32_t uval1;
  uint32_t uval2;
  
  uval1 = fwver_read_masked_byte(raw_self,3,0xff);
  uval2 = fwver_read_masked_byte(raw_self,2,0xff);
  uval1 = fwver_pack_u16_be(raw_self,uval1,uval2);
  return uval1;
}
