/* @k10d load_and_copy_16_word_table @ 0x000d857c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Loads 8 entries from a table into a 16-word buffer at 0x3c5e0, then copies them to
 *   0x3c500.
 * summary:
 *   Iterates 8 times, reading a byte from DAT_000fbf60 and a nibble from DAT_000fbf68. It
 *   waits on bits in DAT_00000079 and _DAT_00000082, updates _DAT_00000004, and writes two
 *   shorts to 0x3c5e0 using the table byte as an index. It calls busy_wait_on_mode_flag(10)
 *   each iteration. Finally, it copies the 16 words from 0x3c5e0 to 0x3c500.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void load_and_copy_16_word_table(void)

{
  byte bVar1;
  undefined2 uVar2;
  uint uVar3;
  
  uVar3 = 0;
  do {
    IO16(0x78) = 0x3000;
    IO16(0x7a) = 0xd88c;
    bVar1 = IO8(0x79);
    IO8(0x79) = bVar1 | 2;
    IO16(0x84) = 0;
    IO16(0x86) = 0xd88c;
    bVar1 = IO8(0x85);
    IO8(0x85) = bVar1 | 2;
    bVar1 = IO8(0x79);
    while ((bVar1 & 0x40) == 0) {
      bVar1 = IO8(0x79);
    }
    bVar1 = IO8(0x85);
    while ((bVar1 & 0x40) == 0) {
      bVar1 = IO8(0x85);
    }
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0x8f | (&DAT_000fbf68)[uVar3] << 4;
    bVar1 = (&DAT_000fbf60)[uVar3];
    uVar2 = IO16(0x82);
    *(undefined2 *)((uint)bVar1 * 4 + 0x3c5e0) = uVar2;
    uVar2 = IO16(0x88);
    *(undefined2 *)(((uint)bVar1 * 2 + 1) * 2 + 0x3c5e0) = uVar2;
    busy_wait_on_mode_flag(10);
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 8);
  uVar3 = 0;
  do {
    *(undefined2 *)(uVar3 * 2 + 0x3c500) = *(undefined2 *)(uVar3 * 2 + 0x3c5e0);
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 0x10);
  return;
}
