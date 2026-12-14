/* @k10d FUN_000dab84 @ 0x000dab84
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000dab84(void)

{
  undefined4 uStack_10;
  uStack_10 = companion_read_ps();
  __DI();
  initialize_system_state_000daca2();
  IO8(0x3c216) = IO8(0x3c185);
  write_two_nibble_values();
  if (((IO8(0x3c492) == '\x06') || (IO8(0x3c492) == '\r')) || (IO8(0x3c492) == '\x16')) {
    IO8(0x3c216) = IO8(0x3c187);
    write_two_nibble_values();
  }
  set_flag_bits_and_clear_counters();
  companion_write_ps(uStack_10);
  return;
}
