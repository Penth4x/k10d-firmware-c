/* @k10d write_field_at_offset_four_1045bd50 @ 0x1045bd50
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void write_field_at_offset_four_1045bd50(uint32_t *obj,uint32_t value)

{
  obj[1] = value;  // second 32-bit word (byte offset 4)
}
