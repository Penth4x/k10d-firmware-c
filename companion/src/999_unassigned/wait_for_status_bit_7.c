/* @k10d wait_for_status_bit_7 @ 0x000e4cb0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls DAT_0000048c for bit 7 to be set, repeating up to 4 times with a write to
 *   DAT_00000481.
 * summary:
 *   The function initializes a counter to 4 and calls dispatch_on_flag_bits_000e7846. It
 *   conditionally toggles bit 0 of DAT_0000000d based on bits in DAT_0003c021 and
 *   DAT_0003f50e. It then enters a loop that calls dispatch_on_flag_bits_000e7846, writes
 *   0x91 to DAT_00000481, and waits for bit 7 of DAT_0000048c to be set before clearing it.
 *   Finally, it resets several global variables (DAT_00000041, DAT_00000001, DAT_00000501)
 *   and sets DAT_00000401 to 0x8f.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t wait_for_status_bit_7(void)

{
  volatile uint8_t standby_rd;   /* fcc drops a discarded volatile read */
  byte bVar1;
  undefined1 uVar2;
  short sVar3;
  
  sVar3 = 4;
  dispatch_on_flag_bits_000e7846();
  if ((IO8(0x3c021) & 0x80) != 0) {
    if ((IO8(0x3f50e) & 2) == 0) {
      bVar1 = IO8(0xd);
      IO8(0xd) = bVar1 | 1;
    }
    else {
      bVar1 = IO8(0xd);
      IO8(0xd) = bVar1 & 0xfe;
    }
  }
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xfe;
  bVar1 = IO8(0x48c);
  IO8(0x48c) = bVar1 | 0x40;
  do {
    dispatch_on_flag_bits_000e7846();
    sVar3 = sVar3 + -1;
    bVar1 = IO8(0x48c);
    IO8(0x48c) = bVar1 | 0x40;
    IO8(0x481) = 0x91;
    standby_rd = IO8(0x481);   /* stock: STBC written, read back twice, 5 NOPs */
    standby_rd = IO8(0x481);
    __asm("\tNOP");
    __asm("\tNOP");
    __asm("\tNOP");
    __asm("\tNOP");
    __asm("\tNOP");
    bVar1 = IO8(0x48c);
    IO8(0x48c) = bVar1 & 0xbf;
    bVar1 = IO8(0x48c);
    while ((bVar1 & 0x80) == 0) {
      bVar1 = IO8(0x48c);
    }
    bVar1 = IO8(0x48c);
    IO8(0x48c) = bVar1 & 0x7f;
  } while (sVar3 != 0);
  IO8(0x41) = 0;
  __EI();
  IO8(0x1) = 0;
  IO8(0x401) = 0x8f;
  IO8(0x501) = 0;
  return 0;
}
