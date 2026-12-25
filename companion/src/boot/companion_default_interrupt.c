/* @k10d companion_default_interrupt @ 0x000d589e
 * Default interrupt handler (68 of the 79 used vectors).
 * Recovered from stock: Ghidra folded this entry into the preceding function and emitted no C.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

__interrupt void companion_default_interrupt(void)
{
  IO8(0x481) = 5;
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
}
