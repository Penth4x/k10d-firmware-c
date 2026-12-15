/* @k10d update_state_flags_000f37ec @ 0x000f37ec
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Updates a set of global state variables and flag bits based on the value of a mode
 *   selector.
 * summary:
 *   The function branches on the value of DAT_0003c455. If it is 5 or 3, it sets
 *   DAT_0003c44a to 2 or 1 respectively, and conditionally sets bit 5 of DAT_0003c4d0 while
 *   clearing several adjacent variables and bit 2 of DAT_0003c4d3. If the value is neither,
 *   it clears bit 5 of DAT_0003c4d0 and sets DAT_0003c44a to 0. No external functions are
 *   called.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_state_flags_000f37ec(void)

{
  if (IO8(0x3c455) == '\x05') {
    IO8(0x3c44a) = 2;
    if (((BITS8(0x3c4de).b0 == 0)) && ((BITS8(0x3c4df).b3 == 0))) {
      BITS8(0x3c4d0).b5 = 1;
      IO8(0x3c45c) = 0;
      IO8(0x3c459) = 0;
      IO8(0x3c460) = 0;
      IO8(0x3c45d) = 0;
      BITS8(0x3c4d3).b3 = 0;
    }
    else {
      BITS8(0x3c4d0).b5 = 0;
    }
  }
  else if (IO8(0x3c455) == '\x03') {
    IO8(0x3c44a) = 1;
    if (((BITS8(0x3c4de).b0 == 0)) && ((BITS8(0x3c4df).b3 == 0))) {
      BITS8(0x3c4d0).b5 = 1;
      IO8(0x3c45c) = 0;
      IO8(0x3c459) = 0;
      IO8(0x3c460) = 0;
      IO8(0x3c45d) = 0;
      BITS8(0x3c4d3).b3 = 0;
    }
    else {
      BITS8(0x3c4d0).b5 = 0;
    }
  }
  else {
    BITS8(0x3c4d0).b5 = 0;
    IO8(0x3c44a) = 0;
  }
  return;
}
