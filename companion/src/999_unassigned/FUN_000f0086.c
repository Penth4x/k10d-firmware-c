/* @k10d FUN_000f0086 @ 0x000f0086
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f0086(uint param_1)

{
  if ((((IO8(0x3c3a9) == '\0') && ((BITS8(0x3c396).b0 == 0))) && (IO8(0x3c447) != '\x05')) ||
     (((IO8(0x3c3aa) == '\0' && ((BITS8(0x3c396).b0 == 0))) &&
      ((IO8(0x3c447) == '\x05' && ((BITS8(0x3c022).b6 != 0))))))) {
    if ((IO8(0x3c447) != '\x02') || (param_1 < 0x10)) {
      param_1 = param_1 << 1;
    }
    write_two_bit_field_to_dat_0003c008(param_1 & 2);
  }
  return;
}
