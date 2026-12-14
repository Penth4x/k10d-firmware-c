/* @k10d set_low_seven_bits_of_0x400 @ 0x000dad08
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets the lower seven bits of the global variable at 0x400.
 * summary:
 *   The function performs a bitwise OR operation on the global variable DAT_00000400 with
 *   the constant 0x7f. This action sets bits 0 through 6 of the variable while leaving
 *   higher bits unchanged. No other memory locations are accessed and no functions are
 *   called.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void set_low_seven_bits_of_0x400(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 | 0x7f;
  return;
}
