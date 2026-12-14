/* @k10d update_status_byte_bits @ 0x000c48c2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Updates specific bits of DAT_0003c184 and sets bits in DAT_0003c185/186 based on
 *   various flag conditions.
 * summary:
 *   The function conditionally sets or clears bits 0-7 of the 16-bit value at DAT_0003c184
 *   based on the state of several other global variables (DAT_0003c588, DAT_0003c18f,
 *   DAT_0003c127, DAT_0003c492, DAT_0003c191, DAT_0003c440, DAT_0003c190, DAT_0003c4d2). It
 *   calls compute_signed_fixed_point_value to obtain a value used to set bits 1 and 2 of
 *   DAT_0003c184. Finally, it sets bits 0 and 1 of DAT_0003c185 and bits 0, 1, and 3 of
 *   DAT_0003c186 unconditionally.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_status_byte_bits(void)

{
  ushort uVar1;
  
  if ((IO8(0x3c588) & 1) != 0) {
    if ((IO8(0x3c18f) & 0x10) == 0) {
      IO8(0x3c184) = IO8(0x3c184) & 0x7f;
    }
    else {
      IO8(0x3c184) = IO8(0x3c184) | 0x80;
    }
  }
  if ((IO8(0x3c127) & 8) == 0) {
    IO8(0x3c184) = IO8(0x3c184) & 0xf9;
  }
  else {
    uVar1 = compute_signed_fixed_point_value();
    if (uVar1 < 0x51) {
      IO8(0x3c184) = IO8(0x3c184) | 6;
    }
    else if (uVar1 < 0x60) {
      IO8(0x3c184) = IO8(0x3c184) & 0xfd | 4;
    }
    else if (uVar1 < 0x7e) {
      IO8(0x3c184) = IO8(0x3c184) & 0xfb | 2;
    }
    else {
      IO8(0x3c184) = IO8(0x3c184) & 0xf9;
    }
  }
  if (((((IO8(0x3c492) != 0) && (IO8(0x3c492) < 7)) || ((10 < IO8(0x3c492) && (IO8(0x3c492) < 0xf)))
       ) || (IO8(0x3c492) == 0x10)) && ((IO8(0x3c191) & 0x60) == 0x20)) {
    if ((IO8(0x3c440) == '\b') || (IO8(0x3c440) == '\x11')) {
      if (IO8(0x3c492) == 1) {
        IO8(0x3c184) = IO8(0x3c184) & 0xf7;
      }
      else if (((IO8(0x3c492) == 4) && ((IO8(0x3c181) & 0x40) == 0)) && ((IO8(0x3c181) & 0x80) == 0)
              ) {
        IO8(0x3c184) = IO8(0x3c184) & 0xf7;
      }
      else if ((IO8(0x3c191) & 0x20) == 0) {
        IO8(0x3c184) = IO8(0x3c184) & 0xf7;
      }
      else {
        IO8(0x3c184) = IO8(0x3c184) | 8;
      }
    }
    else if ((IO8(0x3c191) & 0x20) == 0) {
      IO8(0x3c184) = IO8(0x3c184) & 0xf7;
    }
    else {
      IO8(0x3c184) = IO8(0x3c184) | 8;
    }
  }
  if (((IO8(0x3c190) & 0x20) != 0) || ((IO8(0x3c4d2) & 0x80) != 0)) {
    IO8(0x3c184) = IO8(0x3c184) | 1;
  }
  IO8(0x3c185) = IO8(0x3c185) | 3;
  IO8(0x3c186) = IO8(0x3c186) | 0xb;
  return;
}
