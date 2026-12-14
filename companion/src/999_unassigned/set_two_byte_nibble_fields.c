/* @k10d set_two_byte_nibble_fields @ 0x000e2d28
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Writes a 4-bit value derived from param_1 into one of two byte pairs and clears the
 *   high byte.
 * summary:
 *   If param_1 is less than 4, it stores (param_1 & 3) << 4 into DAT_00000078 and zeros
 *   DAT_00000079. Otherwise it stores (param_1 - 4 & 3) << 4 into DAT_00000084 and zeros
 *   DAT_00000085. It then calls sum_eight_values_shift_right. The role of the DAT globals
 *   and the callee is unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* stock 0xe2d28: select the channel, then tail-call 0xe2d9c with param_1 still in r4 and return its result */
uint set_two_byte_nibble_fields(uint param_1)
{
  if ((int)param_1 < 4) {
    IO8(0x79) = 0;
    IO8(0x78) = (unsigned char)((param_1 & 3) << 4);
  }
  else {
    IO8(0x85) = 0;
    IO8(0x84) = (unsigned char)((param_1 - 4 & 3) << 4);
  }
  return sum_eight_values_shift_right(param_1);
}
