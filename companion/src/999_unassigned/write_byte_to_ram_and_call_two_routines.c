/* @k10d write_byte_to_ram_and_call_two_routines @ 0x000e30ec
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Stores param_2 into a RAM location selected by param_1, then invokes two helper
 *   routines with modified low bits of a RAM byte.
 * summary:
 *   The function saves and clears DAT_00000420, writes param_2 into either a byte array at
 *   0x3c001, a short array at 0x3bff4, or a specific word at 0x3c012 depending on param_1.
 *   It then modifies the low 5 bits of bRam00000000 and calls toggle_ram_flag_bit5 and
 *   FUN_000e33b0, with additional calls for certain param_1 values. The original value of
 *   DAT_00000420 is restored before returning.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_byte_to_ram_and_call_two_routines(int param_1,uint param_2)

{
  byte bVar1;
  uint unaff_r11 = 0;
  undefined4 uStack_20;
  byte bStack_1c;
  undefined1 uStack_1b;
  byte bStack_1a;
  byte bStack_19 = 0;
  uStack_20 = companion_read_ps();
  __DI();
  uStack_1b = IO8(0x420);
  IO8(0x420) = 0;
  if (param_1 < 0xd) {
    if (param_1 != 5) {
      (&DAT_0003c001)[param_1] = (signed char)param_2;
      unaff_r11 = param_2 & 0xf;
      bStack_19 = (byte)((int)(param_2 & 0xf0) >> 4);
    }
  }
  else if (param_1 == 0xf) {
    unaff_r11 = param_2 & 0x1f;
    IO16(0x3c012) = IO16(0x3c012) & 0x3e0 | (ushort)unaff_r11;
  }
  else {
    *(short *)(param_1 * 2 + 0x3bff4) = (short)param_2;
    unaff_r11 = param_2 & 0x1f;
    bStack_19 = (byte)((int)(param_2 & 0x3e0) >> 5);
  }
  bVar1 = IO8(0x0);
  bStack_1c = (byte)param_1;
  IO8(0x0) = bVar1 & 0xe0 | bStack_1c;
  toggle_ram_flag_bit5();
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xe0 | (byte)unaff_r11;
  bStack_1a = 0x10;
  FUN_000e33b0();
  if (param_1 != 0xf) {
    if (0xc < param_1) {
      bVar1 = IO8(0x0);
      IO8(0x0) = bVar1 & 0xe0 | 0x10 | bStack_1c;
      toggle_ram_flag_bit5();
      bStack_1a = 0;
    }
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0xe0 | bStack_1a | bStack_19;
    FUN_000e33b0();
  }
  IO8(0x420) = uStack_1b;
  companion_write_ps(uStack_20);
  return;
}
