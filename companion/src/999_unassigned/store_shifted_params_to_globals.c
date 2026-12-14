/* @k10d store_shifted_params_to_globals @ 0x000dca78
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Stores three parameters left-shifted by 8 bits into three global variables.
 * summary:
 *   The function takes three integer parameters and writes each, shifted left by 8 bits, to
 *   distinct global variables at 0x0003c830, 0x0003c834, and 0x0003c880. It performs no
 *   other operations and has no callees. The role of these globals is not determinable from
 *   the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void store_shifted_params_to_globals(int param_1,int param_2,int param_3)

{
  IO32(0x3c830) = param_1 << 8;
  IO32(0x3c834) = param_2 << 8;
  IO32(0x3c880) = param_3 << 8;
  return;
}
