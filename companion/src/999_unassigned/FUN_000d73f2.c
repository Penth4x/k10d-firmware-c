/* @k10d FUN_000d73f2 @ 0x000d73f2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000d73f2(void)

{
  byte bVar1;
  
  IO8(0x3c48a) = 0x40;
  IO8(0x3c483) = 0x18;
  IO8(0x3f324) = 3;
  process_camera_state_flags_000c4a56();
  call_e31d6_with_0x1b_and_low_nibble();
  IO16(0x3c010) = IO16(0x3c56c) & 0x3ff;
  call_e30ec_with_e_and_dat_3c010();
  FUN_000d5642(10);
  if (IO8(0x3c40e) == '\x01') {
    IO8(0x3c00d) = 0x23;
  }
  else {
    IO8(0x3c00d) = 3;
  }
  write_byte_to_ram_and_call_two_routines(0xc,IO8(0x3c00d));
  if ((IO8(0x3f3e1) & 0x10) != 0) {
    write_masked_field_and_call_two_routines(0xf,4);
    FUN_000ed8b8();
  }
  IO8(0xd7) = 0x19;
  IO16(0xd4) = 0;
  IO16(0xee) = 1;
  IO16(0xe6) = 0xffff;
  IO8(0xd7) = 9;
  write_byte_to_ram_and_call_two_routines(0xb,0xa7);
  bVar1 = IO8(0x57);
  IO8(0x57) = bVar1 | 1;
  do {
    bVar1 = IO8(0x5);
    if ((bVar1 & 0x40) != 0) {
      IO8(0xd7) = 0x19;
      IO16(0x3c2ca) = IO16(0xd4);
      goto LAB_000d74de;
    }
    bVar1 = IO8(0xef);
  } while ((bVar1 & 0x40) == 0);
  IO8(0xd7) = 0x19;
  IO16(0x3c2ca) = 0xffff;
LAB_000d74de:
  if ((IO8(0x3f3e1) & 0x10) != 0) {
    clear_bit_in_dat_0003c00b();
  }
  call_e31d6_with_0x1b_and_low_nibble();
  return;
}
