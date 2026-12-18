/* @k10d set_three_word_state_from_index @ 0x000df2b6
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Writes a value derived from a table entry into three global 32-bit words based on a
 *   selector index.
 * summary:
 *   Reads a 16-bit value from a table at offset param_1*2+0x3d000, sign-extends it, and
 *   writes it (or its negation, or zero) into globals _DAT_0003c830, _DAT_0003c834, and
 *   _DAT_0003c880 according to param_2 (0-7). The pattern suggests setting a state or
 *   configuration triplet where the sign and which slots are active depend on the case. No
 *   callees are invoked; all effects are direct global writes.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void set_three_word_state_from_index(int param_1,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = (int)*(short *)(param_1 * 2 + 0x3d000);
  switch(param_2) {
  case 0:
    IO32(0x3c830) = 0;
    IO32(0x3c834) = iVar1 << 8;
    IO32(0x3c880) = IO32(0x3c834);
    break;
  case 1:
    IO32(0x3c830) = iVar1 << 8;
    IO32(0x3c834) = IO32(0x3c830);
    IO32(0x3c880) = IO32(0x3c830);
    break;
  case 2:
    IO32(0x3c830) = iVar1 << 8;
    IO32(0x3c834) = 0;
    IO32(0x3c880) = 0;
    break;
  case 3:
    IO32(0x3c830) = iVar1 << 8;
    IO32(0x3c834) = iVar1 * -0x100;
    IO32(0x3c880) = IO32(0x3c834);
    break;
  case 4:
    IO32(0x3c830) = 0;
    IO32(0x3c834) = iVar1 * -0x100;
    IO32(0x3c880) = IO32(0x3c834);
    break;
  case 5:
    IO32(0x3c830) = iVar1 * -0x100;
    IO32(0x3c834) = IO32(0x3c830);
    IO32(0x3c880) = IO32(0x3c830);
    break;
  case 6:
    IO32(0x3c830) = iVar1 * -0x100;
    IO32(0x3c834) = 0;
    IO32(0x3c880) = 0;
    break;
  case 7:
    IO32(0x3c830) = iVar1 * -0x100;
    IO32(0x3c834) = iVar1 << 8;
    IO32(0x3c880) = IO32(0x3c834);
    break;
  default:
    break;
  }
  return;
}
