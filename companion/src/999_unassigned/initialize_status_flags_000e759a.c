/* @k10d initialize_status_flags_000e759a @ 0x000e759a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Resets a block of global status variables and sets specific bits based on conditions in
 *   other globals.
 * summary:
 *   The function writes fixed values to a series of global variables (DAT_000000f5 through
 *   DAT_000000fe and DAT_0003c048-4a). It then conditionally modifies DAT_000000f6 by
 *   setting bits 3 and 5 if corresponding globals (DAT_0003c072-74) are non-zero. Finally,
 *   it sets bit 5 of DAT_0003c066, bit 0 of DAT_000000f7, and sets DAT_000000f5 to 1. No
 *   external functions are called.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void initialize_status_flags_000e759a(void)

{
  byte bVar1;
  
  bVar1 = IO8(0xf5);
  IO8(0xf5) = bVar1 & 0xfe;
  IO16(0xf6) = 1;
  bVar1 = IO8(0xf7);
  IO8(0xf7) = bVar1 & 0xfe;
  IO8(0xf9) = 0;
  IO8(0xfa) = 0x40;
  IO8(0xfb) = 0;
  IO8(0xfc) = 0;
  IO8(0xfd) = 0;
  IO8(0xfe) = 0;
  IO8(0x3c04a) = 0;
  IO8(0x3c049) = 0;
  IO8(0x3c048) = 0;
  if (IO8(0x3c074) != '\0') {
    bVar1 = IO16(0xf6);
    IO16(0xf6) = bVar1 | 2;
  }
  if (IO8(0x3c073) != '\0') {
    bVar1 = IO16(0xf6);
    IO16(0xf6) = bVar1 | 8;
  }
  if (IO8(0x3c072) != '\0') {
    bVar1 = IO16(0xf6);
    IO16(0xf6) = bVar1 | 0x20;
  }
  IO8(0x3c066) = IO8(0x3c066) | 0x20;
  bVar1 = IO8(0xf7);
  IO8(0xf7) = bVar1 | 1;
  IO8(0xf5) = 1;
  return;
}
