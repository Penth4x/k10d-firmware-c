/* @k10d build_status_byte_from_flags @ 0x000c9426
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Computes a status byte in DAT_0003c388 by mapping bits from several flag words into
 *   specific bit positions.
 * summary:
 *   The function reads multiple flag bytes (DAT_0003c126, DAT_0003c127, DAT_0003c128,
 *   DAT_0003c101, DAT_0003c12d) and uses a nested if-else chain to set the lower 4 bits of
 *   DAT_0003c388 to values 0-8. It also sets bits 4, 5, and 6 of DAT_0003c388 based on bits
 *   4, 6, and 7 of DAT_0003c128, and conditionally sets bit 7. Finally, it stores a 3-bit
 *   value derived from DAT_0003c126 into DAT_0003c389. No external functions are called.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void build_status_byte_from_flags(void)

{
  if ((IO8(0x3c127) & 1) == 0) {
    if ((IO8(0x3c127) & 2) == 0) {
      if ((IO8(0x3c127) & 4) == 0) {
        if ((IO8(0x3c126) & 0x20) == 0) {
          if (((IO8(0x3c127) & 0x40) == 0) &&
             (((IO8(0x3c127) & 0x20) == 0 || (IO8(0x3c12a) == '\0')))) {
            if ((IO8(0x3c127) & 0x20) == 0) {
              if ((IO8(0x3c126) & 0x10) == 0) {
                if ((IO8(0x3c127) & 0x10) == 0) {
                  if ((IO8(0x3c127) & 8) != 0) {
                    IO8(0x3c388) = IO8(0x3c388) & 0xf0 | 3;
                    IO8(0x3c38b) = IO8(0x3c12b);
                    IO8(0x3c38a) = 0;
                  }
                }
                else {
                  IO8(0x3c388) = IO8(0x3c388) & 0xf0 | 4;
                  IO8(0x3c38b) = IO8(0x3c113);
                  IO8(0x3c38a) = 0;
                }
              }
              else {
                IO8(0x3c388) = IO8(0x3c388) & 0xf0 | 7;
                IO8(0x3c38b) = IO8(0x3c142);
                IO8(0x3c38a) = IO8(0x3c143) & 3;
              }
            }
            else {
              IO8(0x3c388) = IO8(0x3c388) & 0xf0 | 5;
              IO8(0x3c38b) = IO8(0x3c12b);
              IO8(0x3c38a) = 0;
            }
          }
          else {
            IO8(0x3c388) = IO8(0x3c388) & 0xf0 | 6;
            IO8(0x3c38b) = IO8(0x3c12a);
            IO8(0x3c38a) = 0;
          }
        }
        else {
          IO8(0x3c388) = IO8(0x3c388) & 0xf0 | 8;
          IO8(0x3c38b) = IO8(0x3c142);
          IO8(0x3c38a) = IO8(0x3c143) & 3;
        }
      }
      else {
        IO8(0x3c388) = IO8(0x3c388) & 0xf0 | 2;
      }
    }
    else {
      IO8(0x3c388) = IO8(0x3c388) & 0xf0 | 1;
    }
  }
  else {
    IO8(0x3c388) = IO8(0x3c388) & 0xf0;
  }
  if ((IO8(0x3c128) & 0x10) != 0) {
    IO8(0x3c388) = IO8(0x3c388) | 0x40;
  }
  if ((IO8(0x3c128) & 0x40) != 0) {
    IO8(0x3c388) = IO8(0x3c388) | 0x20;
  }
  if ((IO8(0x3c128) & 0x80) != 0) {
    IO8(0x3c388) = IO8(0x3c388) | 0x10;
  }
  if ((((IO8(0x3c126) & 0x20) == 0) || ((IO8(0x3c143) & 0x40) == 0)) || ((IO8(0x3c143) & 0x20) == 0)
     ) {
    if ((IO8(0x3c101) & 0x80) != 0) {
      IO8(0x3c388) = IO8(0x3c388) | 0x80;
    }
  }
  else if ((IO8(0x3c12d) & 1) != 0) {
    IO8(0x3c388) = IO8(0x3c388) | 0x80;
  }
  IO8(0x3c389) = IO8(0x3c126) >> 1 & 7;
  return;
}
