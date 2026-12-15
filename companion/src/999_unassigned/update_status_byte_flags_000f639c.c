/* @k10d update_status_byte_flags_000f639c @ 0x000f639c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Updates a status byte by setting specific bits based on the state of three global flag
 *   variables.
 * summary:
 *   The function reads DAT_0003c46b, DAT_0003c4d3, and DAT_0003f327 to determine which bits
 *   to set in DAT_0003c4bb. It conditionally sets bit 1 (value 0x02) in DAT_0003c4b8 and
 *   sets bit 4 (0x10) or bit 5 (0x11) in the target byte. The final value is written back
 *   to DAT_0003c4bb. No external calls are made.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_status_byte_flags_000f639c(void)

{
  byte bVar1;
  
  if (IO8(0x3c46b) == '\0') {
    bVar1 = IO8(0x3c4bb);
    if ((BITS8(0x3c4d3).b7 != 0)) {
      if ((BITS8(0x3f327).b0 == 0)) {
        BITS8(0x3c4b8).b1 = 1;
        bVar1 = IO8(0x3c4bb) | 0x10;
      }
      else {
        bVar1 = IO8(0x3c4bb) | 0x11;
      }
    }
  }
  else {
    bVar1 = IO8(0x3c4bb) | 0x10;
    if ((BITS8(0x3c4d3).b7 != 0)) {
      if ((BITS8(0x3f327).b0 == 0)) {
        BITS8(0x3c4b8).b1 = 1;
      }
      else {
        bVar1 = IO8(0x3c4bb) | 0x11;
      }
    }
  }
  IO8(0x3c4bb) = bVar1;
  return;
}
