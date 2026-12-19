/* @k10d read_two_bytes_and_combine @ 0x104677d2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 146_firmware_update (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void read_two_bytes_and_combine(uint32_t raw_self)

{
  uint32_t uval1;
  uint32_t uval2;
  
  uval1 = fwver_read_masked_byte(raw_self,5,0xff);
  uval2 = fwver_read_masked_byte(raw_self,4,0xff);
  fwver_pack_u16_be(raw_self,uval1,uval2);
  return;
}
