/* @k10d update_status_flag_bits_000cb4c6 @ 0x000cb4c6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Updates specific bits in DAT_0003c4d0 and DAT_0003c4db based on conditions from
 *   DAT_0003c393 and other globals.
 * summary:
 *   The function clears the lower two bits of DAT_0003c4d0. It then conditionally sets bit
 *   1 (value 2) of DAT_0003c4d0 based on combinations of DAT_0003c39b, DAT_0003c393, and
 *   _DAT_0003c398. It also conditionally sets bit 0 (value 1) of DAT_0003c4d0 and modifies
 *   bit 0 of DAT_0003c4db based on bits in DAT_0003c393, DAT_0003c395, DAT_0003c036, and
 *   DAT_0003c4d3. No external functions are called.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_status_flag_bits_000cb4c6(void)

{
  IO8(0x3c4d0) = IO8(0x3c4d0) & 0xfc;
  if (((IO8(0x3c39b) == '\0') && ((BITS8(0x3c393).b5 != 0))) && (IO16(0x3c398) != 0)) {
    BITS8(0x3c4d0).b1 = 1;
  }
  else if ((BITS8(0x3c393).b3 != 0)) {
    BITS8(0x3c4d0).b1 = 1;
  }
  if (((BITS8(0x3c393).b1 == 0)) || ((BITS8(0x3c395).b2 == 0))) {
    if (((BITS8(0x3c393).b3 != 0)) && ((BITS8(0x3c036).b7 == 0))) {
      BITS8(0x3c4d0).b0 = 1;
      BITS8(0x3c4db).b0 = 0;
    }
  }
  else if (((BITS8(0x3c393).b2 != 0)) && ((BITS8(0x3c4d3).b3 == 0))) {
    BITS8(0x3c4d0).b0 = 1;
    BITS8(0x3c4db).b0 = 1;
  }
  return;
}
