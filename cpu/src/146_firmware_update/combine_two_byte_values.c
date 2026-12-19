/* @k10d combine_two_byte_values @ 0x10467756
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 146_firmware_update (unit names are model-proposed)
 * purpose:
 *   Extracts two bytes from raw_self via fwver_read_masked_byte and combines them using
 *   fwver_pack_u16_be.
 * summary:
 *   Calls fwver_read_masked_byte twice with raw_self, using indices 1 and 0 and a
 *   default of 0xff. Passes the two results to fwver_pack_u16_be and returns the
 *   result. The specific behavior of the callees is unknown, but the pattern suggests
 *   extracting and combining two fields from a structure or value.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t combine_two_byte_values(uint32_t raw_self)

{
  uint32_t uval1;
  uint32_t uval2;
  
  uval1 = fwver_read_masked_byte(raw_self,1,0xff);
  uval2 = fwver_read_masked_byte(raw_self,0,0xff);
  uval1 = fwver_pack_u16_be(raw_self,uval1,uval2);
  return uval1;
}
