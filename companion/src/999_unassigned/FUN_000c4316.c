/* @k10d FUN_000c4316 @ 0x000c4316
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c4316(void)

{
  if ((((BITS8(0x3c18e).b5 == 0)) || ((BITS8(0x3c18e).b3 != 0))) || ((BITS8(0x3c18f).b0 != 0))) {
    if ((((IO8(0x3c18e) & 0x10) == 0) || ((IO8(0x3c18e) & 4) != 0)) || ((IO8(0x3c18f) & 2) != 0)) {
      IO8(0x3c492) = 4;
      if (IO8(0x3c493) == '\n') {
        IO8(0x3c493) = '\b';
        BITS8(0x3c4de).b4 = 1;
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
    }
    else if ((BITS8(0x3c18f).b3 == 0)) {
      set_three_byte_flags_000c43a4();
    }
    else {
      set_control_bits_and_flag();
    }
  }
  else if ((BITS8(0x3c18f).b3 == 0)) {
    set_three_byte_flags_000c43a4();
  }
  else {
    set_control_bits_and_flag();
  }
  IO8(0x3c181) = IO8(0x3c181) & 0x3f;
  return;
}
