/* @k10d infinite_loop_000e79ec @ 0x000e79ec
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Executes an infinite loop with no operations.
 * summary:
 *   The function consists solely of a do-while loop that never terminates. It performs no
 *   memory accesses, calls no other functions, and has no observable side effects. It is
 *   called from five different locations, likely serving as a halt or idle state.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* stock 0xe79ec: clock setup, then three switch rounds, each waiting for the clock-ready bit */
void infinite_loop_000e79ec(void)
{
  IO8(0x484) = 0x78;
  IO8(0x484) = 0x7c;
  IO8(0x484) = 0x7e;
  IO8(0x482) = 0x13;
  IO8(0x483) = 0xa5;
  IO8(0x483) = 0x5a;
  while (!(IO8(0x482) & 0x80)) {
  }
  IO8(0x482) = 0x13;
  IO8(0x483) = 0xa5;
  IO8(0x483) = 0x5a;
  while (!(IO8(0x482) & 0x80)) {
  }
  IO8(0x482) = 0x13;
  IO8(0x483) = 0xa5;
  IO8(0x483) = 0x5a;
  while (!(IO8(0x482) & 0x80)) {
  }
}
