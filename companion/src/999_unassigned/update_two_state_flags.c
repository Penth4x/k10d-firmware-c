/* @k10d update_two_state_flags @ 0x000c44d0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets two byte flags based on bit 7 of DAT_0003c181 and the value of DAT_0003c46d.
 * summary:
 *   Writes 4 or 5 to DAT_0003c492 depending on whether bit 7 of DAT_0003c181 is clear or
 *   set. Then sets or clears bit 5 (0x20) of DAT_0003c589 based on whether DAT_0003c46d
 *   equals 8, 9, or 10. No callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_two_state_flags(void)

{
  if ((IO8(0x3c181) & 0x80) == 0) {
    IO8(0x3c492) = 4;
  }
  else {
    IO8(0x3c492) = 5;
  }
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
  return;
}
