/* @k10d update_char_flag_bytes @ 0x000c4510
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Sets or clears bit 5 of two flag bytes based on character codes and a status register.
 * summary:
 *   Checks DAT_0003c493 for specific ASCII values (tab, backspace, newline) and calls
 *   set_state_and_flag_bit to clear bit 5 of DAT_0003c588. Sets DAT_0003c492 to 0 or 4
 *   based on bits 5-6 of DAT_0003c191. Sets or clears bit 5 of DAT_0003c589 based on
 *   DAT_0003c46d matching the same character codes.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_char_flag_bytes(void)

{
  if (IO8(0x3c493) == '\t') {
    set_state_and_flag_bit();
    IO8(0x3c588) = IO8(0x3c588) & 0xdf;
  }
  else if (IO8(0x3c493) == '\b') {
    set_state_and_flag_bit();
    IO8(0x3c588) = IO8(0x3c588) & 0xdf;
  }
  else if (IO8(0x3c493) == '\n') {
    set_state_and_flag_bit();
    IO8(0x3c588) = IO8(0x3c588) & 0xdf;
  }
  else if ((IO8(0x3c191) & 0x60) == 0) {
    IO8(0x3c492) = 0;
  }
  else {
    IO8(0x3c492) = 4;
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
