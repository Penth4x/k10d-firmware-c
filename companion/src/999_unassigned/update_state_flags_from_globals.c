/* @k10d update_state_flags_from_globals @ 0x000c411a
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Conditionally updates several global state bytes and calls a helper based on their
 *   current values.
 * summary:
 *   The function checks if bit 1 of DAT_0003c58b is set. If so, it clears DAT_0003c492 and
 *   then sets DAT_0003c493 to a specific value (0, -1, or a character) based on the current
 *   values of DAT_0003c493 and DAT_0003c46e. It calls set_bit5_and_clear_high_bits in some
 *   branches. Finally, it sets or clears bit 5 of DAT_0003c589 based on the value of
 *   DAT_0003c46d.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_state_flags_from_globals(void)

{
  if ((BITS8(0x3c58b).b1 != 0)) {
    IO8(0x3c492) = 0;
    if (IO8(0x3c493) == '\t') {
      set_bit5_and_clear_high_bits();
    }
    else if (IO8(0x3c493) == '\b') {
      set_bit5_and_clear_high_bits();
    }
    else if (IO8(0x3c493) == '\n') {
      IO8(0x3c493) = '\b';
      set_bit5_and_clear_high_bits();
    }
    else if (((IO8(0x3c46e) == '\x05') || (IO8(0x3c46e) == '\x06')) || (IO8(0x3c46e) == '\a')) {
      IO8(0x3c493) = '\0';
    }
    else {
      IO8(0x3c493) = -1;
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
  return;
}
