/* @k10d poll_and_average_status_bytes @ 0x000d7f5c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Polls status registers 32 times, stores byte pairs, and writes 16 averaged values to
 *   memory.
 * summary:
 *   The function iterates 4 times, reading 8 samples per iteration by polling bit 6 of
 *   DAT_00000079 and _DAT_00000082. It stores the low and high bytes of these registers
 *   into a local buffer indexed by a lookup table. After collecting all samples, it sums
 *   the values for each of 16 columns and stores the averaged results ((sum + 4) >> 3) to
 *   memory at 0x3c500. The function calls busy_wait_on_mode_flag with arguments 2 and 7,
 *   likely to configure the hardware for reading.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void poll_and_average_status_bytes(void)

{
  byte bVar1;
  ushort uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  ushort local_118 [128];
  
  iVar5 = 0;
  do {
    iVar4 = 0;
    do {
      cc_busy_wait_on_mode_flag(2);
      IO16(0x78) = 0x3000;
      IO16(0x7a) = 0xd88c;
      bVar1 = IO8(0x79);
      IO8(0x79) = bVar1 | 2;
      IO16(0x84) = 0;
      IO16(0x86) = 0xd88c;
      bVar1 = IO8(0x85);
      IO8(0x85) = bVar1 | 2;
      uVar3 = (uint)(byte)(&DAT_000fbf60)[iVar4];
      bVar1 = IO8(0x79);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0x79);
      }
      uVar2 = IO16(0x82);
      local_118[iVar5 * 0x20 + uVar3 * 2] = uVar2;
      bVar1 = IO8(0x85);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0x85);
      }
      uVar2 = IO16(0x88);
      local_118[iVar5 * 0x20 + uVar3 * 2 + 1] = uVar2;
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
      uVar2 = IO16(0x82);
      local_118[iVar5 * 0x20 + uVar3 * 2 + 0x10] = uVar2;
      bVar1 = IO8(0x85);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0x85);
      }
      uVar2 = IO16(0x88);
      local_118[iVar5 * 0x20 + uVar3 * 2 + 0x11] = uVar2;
      bVar1 = IO8(0x4);
      IO8(0x4) = bVar1 & 0x8f | (&DAT_000fbf68)[iVar4] << 4;
      cc_busy_wait_on_mode_flag(7);
      iVar4 = (int)(short)((short)iVar4 + 1);
    } while (iVar4 < 8);
    iVar5 = (int)(short)((short)iVar5 + 1);
  } while (iVar5 < 4);
  iVar5 = 0;
  do {
    uVar3 = 0;
    iVar4 = 0;
    do {
      uVar3 = uVar3 + local_118[iVar4 * 0x10 + iVar5] & 0xffff;
      iVar4 = (int)(short)((short)iVar4 + 1);
    } while (iVar4 < 8);
    *(short *)(iVar5 * 2 + 0x3c500) = (short)(uVar3 + 4 >> 3);
    iVar5 = (int)(short)((short)iVar5 + 1);
  } while (iVar5 < 0x10);
  return;
}
