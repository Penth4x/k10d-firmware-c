/* @k10d update_status_flag_bits_000c737c @ 0x000c737c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Updates bits 1 and 2 of a status byte based on multiple input flag conditions.
 * summary:
 *   The function modifies the byte at DAT_0003c07e by setting or clearing bits 1 (value 2)
 *   and 2 (value 4) based on the state of several other global variables (DAT_0003c037,
 *   DAT_0003c4de, DAT_0003c396, DAT_0003c804, etc.). It also clears bit 3 (value 8) under
 *   specific conditions involving DAT_0003c447, DAT_0003c589, and DAT_0003c492. No external
 *   functions are called.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_status_flag_bits_000c737c(void)

{
  if ((BITS8(0x3c037).b2 == 0)) {
    if ((BITS8(0x3c4de).b0 == 0)) {
      BITS8(0x3c07e).b2 = 1;
    }
    else if ((BITS8(0x3c396).b7 == 0)) {
      BITS8(0x3c07e).b2 = 0;
    }
    else {
      BITS8(0x3c07e).b2 = 1;
    }
    if ((BITS8(0x3c804).b7 == 0)) {
      if (((BITS8(0x3c4de).b0 == 0)) || ((BITS8(0x3c396).b7 == 0))) {
        BITS8(0x3c07e).b1 = 0;
      }
      else {
        BITS8(0x3c07e).b1 = 1;
      }
    }
    else if ((BITS8(0x3c4de).b0 == 0)) {
      BITS8(0x3c07e).b1 = 1;
    }
    else if ((BITS8(0x3c396).b7 == 0)) {
      BITS8(0x3c07e).b1 = 0;
    }
    else {
      BITS8(0x3c07e).b1 = 1;
    }
    if ((((IO8(0x3c447) == '\x02') ||
         (((IO8(0x3c447) == '\x03' && ((BITS8(0x3f362).b7 == 0))) || (IO8(0x3c447) == '\x04'))))
        || (IO8(0x3c447) == '\x05')) ||
       (((BITS8(0x3f362).b6 != 0) && ((BITS8(0x3c805).b6 != 0))))) {
      IO8(0x3c07e) = IO8(0x3c07e) & 0xf9;
    }
    if (((BITS8(0x3c589).b0 != 0)) &&
       (((IO8(0x3c492) == '\v' || (IO8(0x3c492) == '\f')) ||
        ((IO8(0x3c492) == '\r' || ((IO8(0x3c492) == '\x0f' || (IO8(0x3c492) == '\x16')))))))) {
      IO8(0x3c07e) = IO8(0x3c07e) & 0xf9;
    }
    if (((IO8(0x3c493) == '\b') || (IO8(0x3c493) == '\t')) || (IO8(0x3c493) == '\n')) {
      IO8(0x3c07e) = IO8(0x3c07e) & 0xf9;
    }
    if ((((BITS8(0x3c396).b7 == 0)) && ((BITS8(0x3c127).b0 != 0))) && (IO8(0x3c3b5) == '\0')) {
      IO8(0x3c07e) = IO8(0x3c07e) & 0xf9;
    }
  }
  else {
    IO8(0x3c07e) = IO8(0x3c07e) & 0xf9;
  }
  return;
}
