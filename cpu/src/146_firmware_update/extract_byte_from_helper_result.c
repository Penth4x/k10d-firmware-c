/* @k10d extract_byte_from_helper_result @ 0x104677f6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 146_firmware_update (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint extract_byte_from_helper_result(uint32_t raw_self)

{
  int val1;
  
   val1 = fwver_read_masked_byte(raw_self,6,0xe0);
  return val1 >> 5 & 0xff;
}
