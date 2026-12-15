/* @k10d update_mode_dependent_flags @ 0x000f5dca
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Conditionally sets or clears bits in two byte variables based on a mode selector, then
 *   calls a series of update routines.
 * summary:
 *   The function reads a mode value from DAT_0003c440 and conditionally modifies bits 5 and
 *   6 of DAT_0003c4b3 and DAT_0003c4b7 based on various other state flags. It writes these
 *   modified values back to the globals and then calls ten subsequent functions
 *   (set_status_flags_by_mode through update_flag_byte_from_state). The specific meaning of
 *   the mode values and flags is not determinable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_mode_dependent_flags(void)

{
  byte bVar1;
  byte bVar2;
  
  if ((IO8(0x3c440) == 8) && ((BITS8(0x3c4de).b0 == 0))) {
    compute_clamped_index_and_dispatch();
  }
  else if (((IO8(0x3c440) == 0x11) &&
           ((((BITS8(0x3c4d4).b6 == 0) && ((BITS8(0x3c4de).b0 == 0))) && ((BITS8(0x3c4df).b3 == 0)))
           )) && (((BITS8(0x3c1eb).b5 != 0) && ((BITS8(0x3c038).b1 == 0))))) {
    compute_clamped_index_and_dispatch();
  }
  bVar1 = IO8(0x3c4b3);
  bVar2 = IO8(0x3c4b7);
  if ((IO8(0x3c440) != 0) && (IO8(0x3c440) != 1)) {
    if (IO8(0x3c440) == 4) {
      bVar1 = IO8(0x3c4b3) | 0x20;
      if (((IO8(0x3c3c1) == '\0') && (((BITS8(0x3c58a).b6 != 0) || ((BITS8(0x3c58a).b7 != 0)))))
         && (((BITS8(0x3c022).b0 != 0) && ((IO8(0x3c028) & 2) == 0)))) {
        bVar1 = IO8(0x3c4b3) & 0xdf;
      }
    }
    else if (IO8(0x3c440) == 5) {
      bVar2 = IO8(0x3c4b7) | 0x40;
      if (((IO8(0x3c3c1) == '\0') &&
          ((((BITS8(0x3c58a).b2 != 0) || ((BITS8(0x3c58a).b3 != 0))) && ((BITS8(0x3c022).b0 != 0)))))
         && ((IO8(0x3c028) & 2) == 0)) {
        bVar2 = IO8(0x3c4b7) & 0xbf;
      }
    }
    else if (IO8(0x3c440) == 2) {
      bVar1 = IO8(0x3c4b3) | 0x20;
      if (((IO8(0x3c3c1) == '\x01') && ((BITS8(0x3c580).b7 != 0))) &&
         (((BITS8(0x3c580).b3 != 0) && (((BITS8(0x3c022).b0 != 0) && ((IO8(0x3c028) & 2) == 0)))))) {
        bVar2 = IO8(0x3c4b7) & 0xbf;
      }
    }
    else if (IO8(0x3c440) == 3) {
      bVar2 = IO8(0x3c4b7) | 0x40;
      if ((((IO8(0x3c3c1) == '\x01') && ((BITS8(0x3c580).b6 != 0))) && ((BITS8(0x3c580).b2 != 0)))
         && (((BITS8(0x3c022).b0 != 0) && ((IO8(0x3c028) & 2) == 0)))) {
        bVar2 = IO8(0x3c4b7) & 0xbf;
      }
    }
    else if (IO8(0x3c440) == 8) {
      if (((BITS8(0x3c4de).b0 == 0)) && ((BITS8(0x3c4df).b3 == 0))) {
        bVar1 = IO8(0x3c4b3) | 0x20;
        bVar2 = IO8(0x3c4b7) | 0x40;
      }
      else {
        bVar1 = IO8(0x3c4b3) | 0x20;
      }
    }
    else if (IO8(0x3c440) == 0x11) {
      if ((((BITS8(0x3c4de).b0 == 0)) && ((BITS8(0x3c4df).b3 == 0))) && ((BITS8(0x3c4d4).b6 == 0)))
      {
        bVar2 = IO8(0x3c4b7) | 0x40;
      }
    }
    else if (((IO8(0x3c440) < 9) || (0x10 < IO8(0x3c440))) && (IO8(0x3c440) == 7)) {
      bVar1 = IO8(0x3c4b3) | 0x20;
      bVar2 = IO8(0x3c4b7) | 0x40;
      if ((((BITS8(0x3c581).b2 != 0)) || ((BITS8(0x3c581).b3 != 0))) && ((IO8(0x3c028) & 2) == 0)) {
        bVar1 = IO8(0x3c4b3) & 0xdf;
        bVar2 = IO8(0x3c4b7) & 0xbf;
      }
    }
  }
  IO8(0x3c4b7) = bVar2;
  IO8(0x3c4b3) = bVar1;
  set_status_flags_by_mode();
  set_flag_by_mode_index();
  update_flag_bit_6();
  adjust_flag_bit_6();
  update_status_byte_flags_000f639c();
  update_status_flag_bits_000f618a();
  update_status_flag_bit3();
  set_flag_if_bit1_set();
  update_flag_byte_from_state();
  return;
}
