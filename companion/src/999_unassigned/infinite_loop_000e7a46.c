/* @k10d infinite_loop_000e7a46 @ 0x000e7a46
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Executes an infinite loop that never returns.
 * summary:
 *   The function consists solely of a do-while(true) loop with no body operations. It has
 *   no callees and performs no memory or MMIO accesses. It is called from three other
 *   functions, likely serving as a terminal halt or wait state.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* stock 0xe7a46: clock switch, then wait for the clock-ready bit (Ghidra took the wait for a halt) */
void infinite_loop_000e7a46(void)
{
  IO8(0x484) = 0x78;
  IO8(0x482) = 3;
  IO8(0x483) = 0xa5;
  IO8(0x483) = 0x5a;
  while (!(IO8(0x482) & 0x80)) {
  }
}
