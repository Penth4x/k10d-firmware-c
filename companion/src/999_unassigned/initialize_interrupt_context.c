/* @k10d initialize_interrupt_context @ 0x000daa9a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets up interrupt flags and status registers by clearing a global, calling an init
 *   routine, and manipulating bitmasks in memory.
 * summary:
 *   The function calls set_low_seven_bits_of_0x400 and update_ram_byte_bits(0xb), then
 *   clears DAT_00000062. It checks bit 6 of DAT_0003c181 to determine whether to set or
 *   clear bits 0-2 in bRam00000000 and DAT_0003c00c. It constructs a 32-bit value from
 *   processor status flags (PS, VF, CF) and local variables, stores it on the stack, clears
 *   bit 6 of bRam00000000, calls toggle_ram0_bit1_with_calls three times, and finally sets
 *   bit 6 of bRam00000000.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void initialize_interrupt_context(void)

{
  uint32_t frm_fffc[16];   /* stock frame slot (Ghidra: stack0xfffffffc), reached only through the pointer below */
  byte bVar1;
  undefined1 *puVar2;
  uint in_ps;
  byte in_CF;
  byte in_VF;
  bool bVar3;
  byte bVar4;
  byte bVar5;
  
  bVar5 = 0;
  bVar4 = 0;
  puVar2 = ((uint8_t *)frm_fffc + 32);
  set_low_seven_bits_of_0x400();
  IO8(0x62) = 0;
  update_ram_byte_bits(0xb);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 1;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 2;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 4;
  bVar3 = (IO8(0x3c181) & 0x40) == 0;
  if (bVar3) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0xf7;
    IO8(0x3c00c) = IO8(0x3c00c) & 0xf7 | 7;
  }
  else {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 8;
    IO8(0x3c00c) = IO8(0x3c00c) | 0xf;
  }
  *(uint *)(puVar2 + -4) =
       in_ps & 0xffffffc0 | (uint)(bVar5 & 1) * 0x20 | (uint)(bVar4 & 1) * 0x10 | (uint)bVar3 * 4 |
       (uint)(in_VF & 1) * 2 | (uint)(in_CF & 1);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xbf;
  toggle_ram0_bit1_with_calls();
  toggle_ram0_bit1_with_calls();
  toggle_ram0_bit1_with_calls();
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x40;
  return;
}
