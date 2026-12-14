/* @k10d FUN_000ec14a @ 0x000ec14a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000ec14a(void)

{
  byte bVar1;
  byte bVar2;
  
  bVar1 = IO8(0x0);
  bVar2 = IO8(0x400);
  IO8(0x400) = bVar2 | 0xf;
  update_ram_byte_bits(0xb);
  IO8(0x0) = bVar1 & 0xf0;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x10;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xbf;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 4;
  busy_wait_on_mode_flag(IO8(0x3f3ea));
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xfb;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x40;
  IO8(0x3c1eb) = IO8(0x3c1eb) | 8;
  if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
    write_three_bytes_to_low_memory();
    IO8(0xdb) = 0x13;
    IO16(0x3c1e8) = 0;
    do {
      bVar1 = IO8(0x57);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x57);
      }
      bVar1 = IO8(0x57);
      IO8(0x57) = bVar1 & 0xfb;
      initialize_state_block(1000);
      IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
    } while (IO16(0x3c1e8) < 10);
    if ((IO8(0x3c1ed) & 0x10) != 0) {
      IO16(0x3c1e8) = 0;
      do {
        bVar1 = IO8(0x57);
        while ((bVar1 & 4) == 0) {
          bVar1 = IO8(0x57);
        }
        bVar1 = IO8(0x57);
        IO8(0x57) = bVar1 & 0xfb;
        initialize_state_block(1000);
        IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
      } while (IO16(0x3c1e8) < 0x82);
    }
    IO8(0xdb) = 3;
  }
  else {
    FUN_000d5642(10);
    if ((IO8(0x3c1ed) & 0x10) != 0) {
      FUN_000d5642(0x82);
    }
  }
  wait_for_exit_condition();
  return;
}
