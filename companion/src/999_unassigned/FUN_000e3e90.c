/* @k10d FUN_000e3e90 @ 0x000e3e90
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000e3e90(void)

{
  byte bVar1;
  
  BITS8(0x3c020).b2 = 1;
  BITS8(0xf6).b7 = 1;
  check_state_and_dispatch();
  check_and_set_flag_if_idle();
  lens_read_bytes_if_enabled(0x61,(volatile void *)&DAT_0003c12c,1);
  dispatch_key_event(0x71,(uint32_t)&DAT_0003c12d);
  BITS8(0x3c804).b3 = 0;
  BITS8(0x3c07e).b6 = 0;
  BITS8(0x3f55e).b3 = 0;
  BITS8(0x3c022).b6 = 0;
  if ((IO8(0x3c021) & 0x10) == 0) {
    BITS8(0x2).b3 = 0;
    IO8(0x422) = 0;
    IO16(0x72) = 0x90b2;
    infinite_loop_000e7a46();
    write_masked_field_and_call_two_routines(0x1d,0x280);
    write_masked_field_and_call_two_routines(0x1d,0);
    write_masked_field_and_call_two_routines(0xd,0);
    BITS8(0xb).b3 = 0;
    handle_flag_0x40_event();
    BITS8(0x4).b7 = 0;
    IO8(0xac) = 0;
    BITS8(0x2).b5 = 0;
    BITS8(0x2).b6 = 0;
    BITS8(0x2).b4 = 0;
    BITS8(0x402).b4 = 1;
    BITS8(0x5).b7 = 0;
    bVar1 = IO8(0x405);
    IO8(0x405) = bVar1 | 0x80;
    IO8(0x42c) = 0xe1;
    if ((BITS8(0x3c00f).b6 == 0)) {
      IO8(0xd) = 0;
    }
    if ((IO8(0x3c021) & 0x80) == 0) {
      IO8(0x40d) = 2;
    }
    else {
      IO8(0x40d) = 3;
    }
  }
  configure_gpio_port_bits();
  BITS8(0x79).b7 = 1;
  BITS8(0x79).b1 = 1;
  IO16(0x78) = 0;
  BITS8(0x85).b7 = 1;
  bVar1 = IO8(0x85);
  IO8(0x85) = bVar1 | 2;
  IO16(0x84) = 0;
  if (((BITS8(0x3c003).b4 == 0)) && ((BITS8(0x3c030).b2 == 0))) {
    BITS8(0x3c00b).b3 = 1;
    write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
  }
  IO8(0x3c020) = IO8(0x3c020) & 0xfb;
  return;
}
