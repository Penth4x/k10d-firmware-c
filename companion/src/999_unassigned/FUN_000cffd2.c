/* @k10d FUN_000cffd2 @ 0x000cffd2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000cffd2(int param_1, uint16_t param_2)

{
  byte bVar1;
  
  compute_indexed_status_word(param_1);
  if (param_1 < 4) {
    IO16(0x7a) = 0x8223;
    IO16(0x78) = 0x1004;
    bVar1 = IO8(0x79);
    IO8(0x79) = bVar1 & 0x7f;
    clear_bit3_and_halt(*(undefined2 *)(param_1 * 2 + 0x3cfb0));
    IO16(0x48) = param_2 + -1;
    IO16(0x4e) = 0xd03;
    bVar1 = IO8(0x79);
    IO8(0x79) = bVar1 & 0x7f;
    bVar1 = IO8(0x79);
    IO8(0x79) = bVar1 & 0xbf;
  }
  else {
    clear_bit3_and_halt(*(undefined2 *)(param_1 * 2 + 0x3cfb0));
  }
  return;
}
