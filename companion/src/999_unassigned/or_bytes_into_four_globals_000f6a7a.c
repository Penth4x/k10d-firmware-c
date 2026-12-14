/* @k10d or_bytes_into_four_globals_000f6a7a @ 0x000f6a7a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   ORs four byte parameters into four separate global byte variables.
 * summary:
 *   The function takes four byte arguments and performs a bitwise OR assignment on each
 *   with a distinct global variable (DAT_0003c4b2, DAT_0003c4b6, DAT_0003c4ba,
 *   DAT_0003c4be). It has no callees and no other side effects. The role of these globals
 *   is not determinable from the provided pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void or_bytes_into_four_globals_000f6a7a(byte param_1,byte param_2,byte param_3,byte param_4)

{
  IO8(0x3c4b2) = IO8(0x3c4b2) | param_1;
  IO8(0x3c4b6) = IO8(0x3c4b6) | param_2;
  IO8(0x3c4ba) = IO8(0x3c4ba) | param_3;
  IO8(0x3c4be) = IO8(0x3c4be) | param_4;
  return;
}
