/* @k10d set_low_nibble_of_byte @ 0x100f1dea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void set_low_nibble_of_byte(byte low_nibble)
{
  /* _DAT_800482d4 holds a base pointer; the target byte is at offset 0x2e.
   * Preserve the high nibble, replace the low nibble with (low_nibble & 0xf). */
  *(byte *)(_DAT_800482d4 + 0x2e) =
      (*(byte *)(_DAT_800482d4 + 0x2e) & 0xf0) | (low_nibble & 0xf);
}
