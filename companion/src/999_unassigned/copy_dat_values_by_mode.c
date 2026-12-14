/* @k10d copy_dat_values_by_mode @ 0x000f3c3c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Copies values from DAT_0003c48b/e and conditionally sets DAT_0003c483 based on
 *   DAT_0003c440.
 * summary:
 *   The function unconditionally copies DAT_0003c48b to DAT_0003c48a and DAT_0003c48e to
 *   DAT_0003c48d. It then branches on the value of DAT_0003c440: if 6, it sets DAT_0003c487
 *   and DAT_0003c483 to DAT_0003c488; if 7, it sets DAT_0003c483 to DAT_0003c3ad;
 *   otherwise, it sets DAT_0003c483 to DAT_0003c485. No callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void copy_dat_values_by_mode(void)

{
  IO8(0x3c48a) = IO8(0x3c48b);
  IO8(0x3c48d) = IO8(0x3c48e);
  if (IO8(0x3c440) == '\x06') {
    IO8(0x3c487) = IO8(0x3c488);
    IO8(0x3c483) = IO8(0x3c488);
  }
  else if (IO8(0x3c440) == '\a') {
    IO8(0x3c483) = IO8(0x3c3ad);
  }
  else {
    IO8(0x3c483) = IO8(0x3c485);
  }
  return;
}
