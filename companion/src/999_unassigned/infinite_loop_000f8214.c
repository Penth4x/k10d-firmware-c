/* @k10d infinite_loop_000f8214 @ 0x000f8214
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Executes an infinite loop with no operations.
 * summary:
 *   The function consists solely of a do-while loop that never terminates. It performs no
 *   memory accesses, calls no other functions, and has no observable side effects. It is
 *   called by two other functions at 0x000f81d2 and 0x000f80d6.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* stock 0xf8214: start the timer at 0xc8 with the given reload, wait for its flag, stop it */
void infinite_loop_000f8214(uint32_t param_x0)
{
  IO16(0xce) = 0;
  IO16(0xc8) = (unsigned short)param_x0;
  IO16(0xce) = 0x1803;
  while (!BITS8(0xcf).b2) {
  }
  IO16(0xce) = 0;
}
