/* @k10d clear_flag_and_reset_state @ 0x000db6cc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Checks bit 7 of a global flag, clears it, resets several adjacent state bytes, and
 *   conditionally calls a handler.
 * summary:
 *   The function reads DAT_0003c193 and returns 1 if bit 7 is set, otherwise 0. It clears
 *   bit 7 of DAT_0003c193 and resets DAT_0000013a, DAT_0000013c, and DAT_0000013e to fixed
 *   values. It masks DAT_0000000b with 0xfc and calls
 *   check_flag_and_call_subroutine_000f05d4 if the remaining value is negative. Finally, it
 *   clears DAT_0003c199 and calls check_flag_and_call_helper_000e7944.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t clear_flag_and_reset_state(void)

{
  byte bVar1;
  byte bVar2;
  undefined4 uVar3;
  bool bVar4;
  
  uVar3 = 1;
  if ((IO8(0x3c193) & 0x80) == 0) {
    uVar3 = 0;
  }
  else {
    bVar1 = IO8(0x3c193) & 0x7f;
    bVar2 = IO8(0xb);
    IO8(0xb) = bVar2 & 0xfe;
    bVar2 = IO8(0xb);
    IO8(0xb) = bVar2 & 0xfd;
    IO16(0x13e) = 0x200;
    bVar2 = IO8(0x13e);
    IO8(0x13e) = bVar2 & 0x7f;
    IO16(0x13a) = 0x3c0;
    IO16(0x13c) = 0x2f;
    bVar4 = (signed char)IO8(0x3c193) < '\0';
    IO8(0x3c193) = bVar1;
    if (bVar4) {
      check_flag_and_call_subroutine_000f05d4();
    }
  }
  bVar1 = IO8(0x3c193) & 0x7f;
  bVar2 = IO8(0xb);
  IO8(0xb) = bVar2 & 0xfe;
  bVar2 = IO8(0xb);
  IO8(0xb) = bVar2 & 0xfd;
  IO16(0x13e) = 0x200;
  bVar2 = IO8(0x13e);
  IO8(0x13e) = bVar2 & 0x7f;
  IO16(0x13a) = 0x3c0;
  IO16(0x13c) = 0x2f;
  bVar4 = (signed char)IO8(0x3c193) < '\0';
  IO8(0x3c193) = bVar1;
  if (bVar4) {
    check_flag_and_call_subroutine_000f05d4();
  }
  IO8(0x3c199) = 0;
  check_flag_and_call_helper_000e7944();
  return uVar3;
}
