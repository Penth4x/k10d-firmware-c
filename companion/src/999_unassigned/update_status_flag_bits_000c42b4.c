/* @k10d update_status_flag_bits_000c42b4 @ 0x000c42b4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Modifies specific bit fields in several global status variables based on a condition
 *   bit.
 * summary:
 *   Checks bit 3 of DAT_0003c18f to determine which branch to execute. In both branches, it
 *   sets bit 3 of DAT_0003c4de and clears bit 0 of DAT_0003c493. The branches differ in how
 *   they modify DAT_0003c588 and DAT_0003c492, with the else branch also conditionally
 *   setting bit 5 of DAT_0003c589 based on the value of DAT_0003c46d.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_status_flag_bits_000c42b4(void)

{
  if ((IO8(0x3c18f) & 8) == 0) {
    IO8(0x3c588) = IO8(0x3c588) & 0xdf;
    IO8(0x3c492) = 0x16;
    IO8(0x3c4de) = IO8(0x3c4de) & 0xef | 8;
  }
  else {
    IO8(0x3c492) = 0xf;
    IO8(0x3c4de) = IO8(0x3c4de) & 0xef | 8;
    IO8(0x3c588) = IO8(0x3c588) & 0x9f;
    if (IO8(0x3c46d) == '\b') {
      IO8(0x3c589) = IO8(0x3c589) | 0x20;
    }
    else if (IO8(0x3c46d) == '\t') {
      IO8(0x3c589) = IO8(0x3c589) | 0x20;
    }
    else if (IO8(0x3c46d) == '\n') {
      IO8(0x3c589) = IO8(0x3c589) | 0x20;
    }
    else {
      IO8(0x3c589) = IO8(0x3c589) & 0xdf;
    }
  }
  IO8(0x3c493) = 0xff;
  return;
}
