/* @k10d FUN_000dac6a @ 0x000dac6a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000dac6a(void)

{
  undefined4 uStack_10;
  uStack_10 = companion_read_ps();
  __DI();
  initialize_system_state_000daca2();
  IO8(0x3c185) = IO8(0x3c185) & 0xf | 0x10;
  IO8(0x3c216) = IO8(0x3c185);
  write_two_nibble_values();
  IO8(0x3c216) = IO8(0x3c186);
  write_two_nibble_values();
  set_flag_bits_and_clear_counters();
  companion_write_ps(uStack_10);
  return;
}
