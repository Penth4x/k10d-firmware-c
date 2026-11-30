/* @k10d set_bit_in_dat_800482d4_100f1d5e @ 0x100f1d5e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void set_bit_in_dat_800482d4_100f1d5e(byte bit_value)

{
  /* _DAT_800482d4 holds a base pointer; the flag byte is at base+0x29.
     Both the read and the write must re-dereference the pointer (2 word loads). */
  *(byte *)(_DAT_800482d4 + 0x29) = *(byte *)(_DAT_800482d4 + 0x29) & 0xfe | (bit_value & 1);
}
