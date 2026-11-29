/* @k10d clear_low_bit_at_offset_0x20 @ 0x104405ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void clear_low_bit_at_offset_0x20(void *dev)

{
  ushort *reg_ptr = *(ushort **)((int)dev + 0x20);
  *reg_ptr &= 0xfffe;
}
