/* @k10d select_status_code_by_flags @ 0x000f4aa0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Returns a status code (0x1c, 0x29, or 0x33) based on specific bit patterns in global
 *   flag bytes.
 * summary:
 *   The function checks a complex combination of bits in DAT_0003c58b, DAT_0003c580,
 *   DAT_0003c581, and DAT_0003c4d4. If these conditions are met and bit 1 of DAT_0003c028
 *   is clear, it clears bit 4 of DAT_0003c4b6 and returns one of three hardcoded values
 *   depending on bits in DAT_0003c4d4 and DAT_0003c3ac. Otherwise, it returns the input
 *   parameter unchanged.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t select_status_code_by_flags(uint32_t param_1)

{
  if (((((((BITS8(0x3c58b).b5 != 0)) || ((BITS8(0x3c580).b2 != 0))) || ((BITS8(0x3c581).b2 != 0)))
       || (((BITS8(0x3c581).b3 != 0) || ((BITS8(0x3c581).b1 != 0))))) ||
      (((BITS8(0x3c581).b0 != 0) || ((BITS8(0x3c4d4).b7 != 0))))) && ((BITS8(0x3c028).b1 == 0))) {
    if ((BITS8(0x3c4d4).b4 == 0)) {
      if ((IO8(0x3c3ac) == '\0') || ((BITS8(0x3c4d0).b2 != 0))) {
        param_1 = 0x1c;
        BITS8(0x3c4b6).b4 = 0;
      }
      else {
        param_1 = 0x29;
        BITS8(0x3c4b6).b4 = 0;
      }
    }
    else {
      param_1 = 0x33;
      BITS8(0x3c4b6).b4 = 0;
    }
  }
  return param_1;
}
