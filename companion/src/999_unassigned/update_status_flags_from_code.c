/* @k10d update_status_flags_from_code @ 0x000e8290
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets bits in a status word based on the value of a code byte, with special handling for
 *   code 4.
 * summary:
 *   The function checks a flag at DAT_0003f3f2; if set, it initializes DAT_0003c06b and
 *   related bytes to 4. It then branches on the value of DAT_0003c06b (1-4) to set
 *   corresponding bits (1, 2, 4, 8) in DAT_0003c02f. For code 1, it also clears three
 *   adjacent bytes. For other values, it clears bit 1 of DAT_0003c066. No callees are
 *   invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_status_flags_from_code(void)

{
  if ((BITS8(0x3f3f2).b0 != 0)) {
    IO8(0x3c06b) = '\x04';
    IO8(0x3c064) = 4;
    IO8(0x3c065) = 4;
  }
  if (IO8(0x3c06b) == '\x01') {
    BITS8(0x3c02f).b0 = 1;
    BITS8(0x3c067).b1 = 1;
    IO8(0x3c072) = 0;
    IO8(0x3c073) = 0;
    IO8(0x3c074) = 0;
  }
  else if (IO8(0x3c06b) == '\x02') {
    BITS8(0x3c02f).b1 = 1;
  }
  else if (IO8(0x3c06b) == '\x03') {
    BITS8(0x3c02f).b2 = 1;
  }
  else if (IO8(0x3c06b) == '\x04') {
    BITS8(0x3c02f).b3 = 1;
  }
  else {
    BITS8(0x3c066).b4 = 0;
  }
  return;
}
