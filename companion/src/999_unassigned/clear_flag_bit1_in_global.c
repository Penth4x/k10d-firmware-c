/* @k10d clear_flag_bit1_in_global @ 0x000e236a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clears bit 1 of the global variable at DAT_00000008 if it is set.
 * summary:
 *   The function checks if bit 1 (value 2) is set in the global variable DAT_00000008. If
 *   the bit is set, it clears it by ANDing the variable with 0xfd. It returns 0. No other
 *   side effects or callees are present.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t clear_flag_bit1_in_global(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x8);
  if ((bVar1 & 2) != 0) {
    bVar1 = IO8(0x8);
    IO8(0x8) = bVar1 & 0xfd;
  }
  return 0;
}
