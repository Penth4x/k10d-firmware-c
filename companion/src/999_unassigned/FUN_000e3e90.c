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
  
  IO8(0x3c020) = IO8(0x3c020) | 4;
  bVar1 = IO8(0xf6);
  IO8(0xf6) = bVar1 | 0x80;
  check_state_and_dispatch();
  check_and_set_flag_if_idle();
  read_bytes_if_enabled(0x61,(void *)&DAT_0003c12c,1);
  dispatch_key_event(0x71,(uint32_t)&DAT_0003c12d);
  IO8(0x3c804) = IO8(0x3c804) & 0xf7;
  IO8(0x3c07e) = IO8(0x3c07e) & 0xbf;
  IO8(0x3f55e) = IO8(0x3f55e) & 0xf7;
  IO8(0x3c022) = IO8(0x3c022) & 0xbf;
  if ((IO8(0x3c021) & 0x10) == 0) {
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 & 0xf7;
    IO8(0x422) = 0;
    IO16(0x72) = 0x90b2;
    infinite_loop_000e7a46();
    write_masked_field_and_call_two_routines(0x1d,0x280);
    write_masked_field_and_call_two_routines(0x1d,0);
    write_masked_field_and_call_two_routines(0xd,0);
    bVar1 = IO8(0xb);
    IO8(0xb) = bVar1 & 0xf7;
    handle_flag_0x40_event();
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0x7f;
    IO8(0xac) = 0;
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 & 0xdf;
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 & 0xbf;
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 & 0xef;
    bVar1 = IO8(0x402);
    IO8(0x402) = bVar1 | 0x10;
    bVar1 = IO8(0x5);
    IO8(0x5) = bVar1 & 0x7f;
    bVar1 = IO8(0x405);
    IO8(0x405) = bVar1 | 0x80;
    IO8(0x42c) = 0xe1;
    if ((IO8(0x3c00f) & 0x40) == 0) {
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
  bVar1 = IO8(0x79);
  IO8(0x79) = bVar1 | 0x80;
  bVar1 = IO8(0x79);
  IO8(0x79) = bVar1 | 2;
  IO16(0x78) = 0;
  bVar1 = IO8(0x85);
  IO8(0x85) = bVar1 | 0x80;
  bVar1 = IO8(0x85);
  IO8(0x85) = bVar1 | 2;
  IO16(0x84) = 0;
  if (((IO8(0x3c003) & 0x10) == 0) && ((IO8(0x3c030) & 4) == 0)) {
    IO8(0x3c00b) = IO8(0x3c00b) | 8;
    write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
  }
  IO8(0x3c020) = IO8(0x3c020) & 0xfb;
  return;
}
