/* @k10d initialize_state_variables_000e0f4a @ 0x000e0f4a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes a set of small integer constants to global variables and calls several
 *   initialization routines.
 * summary:
 *   The function checks the lower two bits of DAT_00000484 to conditionally call
 *   busy_wait_on_mode_flag and set _DAT_00000064 to either 0x7f or 7. It unconditionally
 *   calls set_two_byte_state_pair_000d5828, wait_for_flag_and_store_byte, and
 *   poll_status_flag_and_set_ready, and writes specific values to globals like
 *   DAT_00000063, DAT_00000062, DAT_00000060, DAT_00000420, and DAT_00000067. It also
 *   clears bit 3 of bRam00000000 and conditionally increments DAT_0003c122 before calling
 *   reset_state_block_by_mode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

signed char initialize_state_variables_000e0f4a(void)

{
  byte bVar1;
  undefined4 uVar2;
  
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) == 2) {
    busy_wait_on_mode_flag(0x9e);
  }
  set_two_byte_state_pair_000d5828();
  IO8(0x67) = 0;
  IO8(0x63) = 0xb2;
  IO8(0x62) = 0x13;
  IO8(0x60) = 4;
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) == 2) {
    IO16(0x64) = 0x7f;
  }
  else {
    IO16(0x64) = 7;
  }
  IO8(0x420) = 6;
  IO8(0x67) = 2;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xf7;
  if (((BITS8(0x3f505).b2 == 0)) && ((BITS8(0x3f505).b3 == 0))) {
    uVar2 = 0xc9;
  }
  else {
    uVar2 = 200;
  }
  wait_for_flag_and_store_byte(uVar2);
  poll_status_flag_and_set_ready();
  if (IO8(0x3c122) != '\0') {
    IO8(0x3c122) = IO8(0x3c122) + ' ';
    reset_state_block_by_mode(4);
  }
  return IO8(0x3c122);
}
