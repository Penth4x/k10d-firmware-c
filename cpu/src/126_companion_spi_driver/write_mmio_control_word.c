/* @k10d write_mmio_control_word @ 0x1044edca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_mmio_control_word(uint32_t unused_reg, short shifted_field, ushort low_field)
{
  /* Read-modify-write on a 16-bit MMIO register:
   *   preserve bit 15 (0x8000), OR in (shifted_field << 4) and low_field.
   *   unused_reg is passed by callers but never read in the body. */
  _DAT_40100d00 = _DAT_40100d00 & 0x8000 | shifted_field << 4 | low_field;
  return;
}
