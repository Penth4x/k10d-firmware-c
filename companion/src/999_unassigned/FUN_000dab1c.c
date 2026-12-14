/* @k10d FUN_000dab1c @ 0x000dab1c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000dab1c(void)

{
  byte bVar1;
  
  if ((IO8(0x3c492) == '\x04') && ((IO8(0x3c181) & 0x40) != 0)) {
    update_ram_byte_bits(0xb);
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 8;
    IO8(0x3c00c) = IO8(0x3c00c) | 8;
  }
  IO8(0x420) = 0;
  call_e31d6_with_masked_dat();
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xbf;
  toggle_ram0_bit1_with_calls();
  toggle_ram0_bit1_with_calls();
  toggle_ram0_bit1_with_calls();
  toggle_ram0_bit1_with_calls();
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x40;
  return;
}
