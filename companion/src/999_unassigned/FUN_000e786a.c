/* @k10d FUN_000e786a @ 0x000e786a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t FUN_000e786a(void)

{
  byte bVar1;
  
  handle_flag_0x40_event();
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 & 0xf7;
  IO8(0x422) = 0;
  IO16(0x72) = 0x90b2;
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f;
  write_byte_to_ram_and_call_two_routines(0xc,0);
  infinite_loop_000e7a46();
  write_masked_field_and_call_two_routines(0x1d,0x280);
  write_masked_field_and_call_two_routines(0x1d,0);
  write_masked_field_and_call_two_routines(0xd,0);
  bVar1 = IO8(0xb);
  IO8(0xb) = bVar1 & 0xf7;
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x7f;
  IO8(0xac) = 0;
  call_subroutine_with_ten();
  call_subroutine_with_ten();
  call_subroutine_with_ten();
  call_subroutine_with_ten();
  call_subroutine_with_ten();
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
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 & 0x7f;
  IO8(0x42c) = 0;
  bVar1 = IO8(0x40c);
  IO8(0x40c) = bVar1 & 0xe1;
  write_byte_to_ram_and_call_two_routines(9,0x7f);
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 & 0x7f;
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 & 0xbf;
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 & 0xcf;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xfe;
  return 3;
}
