/* @k10d FUN_000cffd2 @ 0x000cffd2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000cffd2(int param_1,char param_2)

{
  compute_indexed_status_word(param_1);
  if (param_1 < 4) {
    IO16(0x7a) = 0x8223;
    DAT_00000078 = 4;
    DAT_00000079 = DAT_00000079 & 0x7f;
    clear_bit3_and_halt(*(uint16_t *)(param_1 * 2 + 0x3cfb0));
    DAT_00000048 = param_2 + -1;
    IO16(0x4e) = 0xd03;
    DAT_00000079 = DAT_00000079 & 0x3f;
  }
  else {
    clear_bit3_and_halt(*(uint16_t *)(param_1 * 2 + 0x3cfb0));
  }
  return;
}
