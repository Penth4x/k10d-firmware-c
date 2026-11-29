/* @k10d check_magic_at_offset_0xc @ 0x104358dc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool check_magic_at_offset_0xc(uint32_t *obj)
{
  // 0x5aa5a55a is the object's magic word, stored at offset 0xc
  return obj[3] == 0x5aa5a55a;
}
