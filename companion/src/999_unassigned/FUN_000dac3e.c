/* @k10d FUN_000dac3e @ 0x000dac3e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000dac3e(void)

{
  undefined4 uStack_c;
  uStack_c = companion_read_ps();
  __DI();
  initialize_system_state_000daca2();
  IO8(0x3c216) = IO8(0x3c185);
  write_two_nibble_values();
  IO8(0x3c216) = IO8(0x3c186);
  write_two_nibble_values();
  set_flag_bits_and_clear_counters();
  companion_write_ps(uStack_c);
  return;
}
