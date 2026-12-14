/* @k10d FUN_000dab66 @ 0x000dab66
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000dab66(void)

{
  undefined4 uStack_8;
  uStack_8 = companion_read_ps();
  __DI();
  initialize_system_state_000daca2();
  IO8(0x3c216) = IO8(0x3c185);
  write_two_nibble_values();
  set_flag_bits_and_clear_counters();
  companion_write_ps(uStack_8);
  return;
}
