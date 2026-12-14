/* @k10d iterate_byte_sequence @ 0x000e194a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Processes a sequence of bytes from param_1 by calling update_state_and_wait_flag in a
 *   loop until a termination condition is met.
 * summary:
 *   The function first checks global state flags (DAT_0003c121, DAT_00000484) and
 *   conditionally calls busy_wait_on_mode_flag or sets a bit in DAT_00000060. It then
 *   clears bit 1 of bRam00000000. It determines a loop count based on DAT_0003c128 and a
 *   lookup table, then iterates, passing each byte of param_1 to
 *   update_state_and_wait_flag. The loop continues while DAT_0003c122 is zero. Finally, it
 *   increments DAT_0003c122 by 0x50 ('P') if non-zero and returns it.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

signed char iterate_byte_sequence(uint param_1)

{
  byte bVar1;
  ushort uVar2;
  
  if (IO8(0x3c121) == 0x6e) {
    bVar1 = IO8(0x484);
    if ((bVar1 & 3) == 2) {
      busy_wait_on_mode_flag(0x24);
    }
  }
  else {
    bVar1 = IO8(0x60);
    IO8(0x60) = bVar1 | 4;
  }
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xf7;
  if ((IO8(0x3c128) & 0x80) == 0) {
    uVar2 = 1;
  }
  else {
    uVar2 = (ushort)(byte)((uint8_t *)&DAT_000fc570)[IO8(0x3c121) & 0xf];
  }
  do {
    update_state_and_wait_flag(param_1 & 0xff);
    param_1 = param_1 >> 8 & 0xffff;
    uVar2 = uVar2 - 1;
    if (uVar2 == 0) break;
  } while (IO8(0x3c122) == '\0');
  if (IO8(0x3c122) != '\0') {
    IO8(0x3c122) = IO8(0x3c122) + 'P';
  }
  return IO8(0x3c122);
}
