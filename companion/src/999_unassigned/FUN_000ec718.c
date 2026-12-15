/* @k10d FUN_000ec718 @ 0x000ec718
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000ec718(void)

{
  byte bVar1;
  
  if (((IO8(0x3c493) != 0xff) && ((BITS8(0x3c036).b0 == 0))) && (IO16(0x3c6ee) != 0)) {
    IO16(0x56) = 0;
    IO16(0x50) = IO16(0x3c6ee) << 1;
    IO16(0x56) = 0x412;
    if (IO16(0x3c6ee) < 0x5dc) {
      BITS8(0x3c00c).b6 = 1;
      write_masked_field_and_call_two_routines(0x1b,IO8(0x3c00c));
      BITS8(0x57).b0 = 1;
      bVar1 = IO8(0x57);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0xcf);
        if (((bVar1 & 4) != 0) && (bVar1 = IO8(0x2), (bVar1 & 2) != 0)) {
          BITS8(0xcf).b2 = 0;
          if (IO16(0x3c1e0) == 0) {
            bVar1 = IO8(0x2);
            IO8(0x2) = bVar1 & 0xfd;
          }
          else {
            IO16(0x3c1e0) = IO16(0x3c1e0) + -1;
          }
        }
        bVar1 = IO8(0x57);
      }
    }
    else {
      if ((BITS8(0x3c589).b6 != 0)) {
        IO16(0xce) = 0;
        IO16(0xc8) = 2000;
        IO16(0xce) = 0x412;
        bVar1 = IO8(0xcf);
        IO8(0xcf) = bVar1 | 1;
      }
      BITS8(0x3c00c).b6 = 1;
      write_masked_field_and_call_two_routines(0x1b,IO8(0x3c00c));
      BITS8(0x57).b0 = 1;
      bVar1 = IO8(0x57);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0xcf);
        if (((bVar1 & 4) != 0) && (bVar1 = IO8(0x2), (bVar1 & 2) != 0)) {
          BITS8(0xcf).b2 = 0;
          if (IO16(0x3c1e0) == 0) {
            bVar1 = IO8(0x2);
            IO8(0x2) = bVar1 & 0xfd;
          }
          else {
            IO16(0x3c1e0) = IO16(0x3c1e0) + -1;
          }
        }
        bVar1 = IO8(0x4f);
        if ((bVar1 & 4) != 0) {
          bVar1 = IO8(0x4f);
          IO8(0x4f) = bVar1 & 0xfb;
          update_status_flags_and_counters_000de274(1000);
        }
        bVar1 = IO8(0x57);
      }
    }
    BITS8(0x3c00c).b6 = 0;
    write_masked_field_and_call_two_routines(0x1b,IO8(0x3c00c));
    bVar1 = IO8(0x57);
    IO8(0x57) = bVar1 & 0xfe;
  }
  IO16(0x12a) = 0x3c0;
  IO16(0x12c) = 0x2f;
  return;
}
