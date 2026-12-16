/* @k10d write_high_bits_to_40040004 @ 0x10446208
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_high_bits_to_40040004(uint32_t param_1,ushort value)

{
  // mask out bits 14-15 (0xc000) of value and write them to HW reg 0x40040004
  *(volatile uint16_t *)&_DAT_40040004 = value & 0xc000; /* B-12s: sth store, not st */
  return;
}
