/* @k10d FUN_000dabe6 @ 0x000dabe6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000dabe6(void)

{
  undefined4 uStack_10;
  uStack_10 = companion_read_ps();
  __DI();
  initialize_system_state_000daca2();
  IO8(0x3c216) = IO8(0x3c185);
  write_two_nibble_values();
  switch(IO8(0x3c492)) {
  case 4:
  case 6:
  case 0x10:
    IO8(0x3c216) = IO8(0x3c189);
    write_two_nibble_values();
    break;
  case 5:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xf:
  case 0x16:
    IO8(0x3c216) = IO8(0x3c189);
    write_two_nibble_values();
    IO8(0x3c216) = IO8(0x3c18a);
    write_two_nibble_values();
  }
  set_flag_bits_and_clear_counters();
  companion_write_ps(uStack_10);
  return;
}
