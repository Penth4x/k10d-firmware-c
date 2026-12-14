/* @k10d sample_eight_channel_min_max_000e267a @ 0x000e267a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Reads eight channels repeatedly to compute per-channel min/max and average values.
 * summary:
 *   The function initializes state flags and then performs a loop of 0x30 or 0x60
 *   iterations, each reading 8 channels via wait_for_bit6_and_return_word. It tracks the
 *   minimum and maximum values for each of the 8 channels in arrays at 0x3c700-0x3c730.
 *   After sampling, it calculates the average of min/max for each channel and stores them
 *   at 0x3c500. It also performs a secondary pass to find the global minimum across a
 *   subset of channels if a specific flag is set.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sample_eight_channel_min_max_000e267a(void)

{
  ushort uVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  ushort uVar6;
  uint uVar7;
  uint uVar8;
  undefined2 uVar9;
  short sVar10;
  
  bVar2 = IO8(0x4);
  IO8(0x4) = bVar2 & 0x8f;
  IO16(0x7a) = 0x8223;
  IO16(0x86) = 0x8223;
  IO8(0x79) = 0;
  IO8(0x78) = 0x30;
  IO8(0x85) = 0;
  IO8(0x84) = 0;
  if (((IO8(0x3c022) & 2) == 0) && ((IO8(0x3c02b) & 8) == 0)) {
    IO8(0x3c5a3) = 0;
    IO8(0x3c5a4) = 0;
  }
  else {
    IO8(0x3c5a3) = 0;
    IO8(0x3c5a4) = 0;
    sVar10 = 0x14;
    do {
      sVar10 = sVar10 + -1;
      uVar7 = 8;
      do {
        uVar7 = uVar7 - 1 & 0xffff;
        wait_if_flag_is_two();
        wait_if_flag_is_two();
        uVar4 = wait_for_bit6_and_return_word();
        bVar2 = IO8(0x4);
        IO8(0x4) = bVar2 & 0x8f | (*(byte *)(uVar7 + 0xfc5c0) & 7) << 4;
        if ((uint)IO8(0x3f500) < (uVar4 & 0xffff) >> 2) {
          IO8(0x3c5a3) = (byte)(1 << (*(byte *)(uVar7 + 0xfc5c8) & 0xf)) | IO8(0x3c5a3);
        }
        if (IO8(0x3c5a3) == 0xff) {
          sVar10 = 0;
          break;
        }
      } while (uVar7 != 0);
    } while (sVar10 != 0);
    bVar2 = IO8(0x4);
    IO8(0x4) = bVar2 & 0x8f;
    IO8(0x3c5a3) = IO8(0x3c5a3) ^ 0xff;
    IO8(0x3c5a4) = IO8(0x3c5a4) ^ 0xff;
    if ((IO8(0x3c5a3) & 1) == 0) {
      busy_wait_on_mode_flag(0x19);
    }
    else if (IO8(0x3f501) != '\0') {
      bVar2 = IO8(0x6);
      IO8(0x6) = bVar2 & 0xbf;
      FUN_000d5642(1);
      FUN_000cdeb8();
      busy_wait_on_mode_flag(500);
      bVar2 = IO8(0x6);
      IO8(0x6) = bVar2 | 0x40;
      uVar6 = 0;
      do {
        FUN_000cdeb8();
        FUN_000d5642(1);
        uVar6 = uVar6 + 1;
      } while (uVar6 < 0x5d);
      FUN_000cdeb8();
    }
  }
  uVar7 = 8;
  do {
    uVar7 = uVar7 - 1 & 0xffff;
    iVar3 = uVar7 * 2;
    *(undefined2 *)(iVar3 + 0x3c700) = 0x3ff;
    *(undefined2 *)(iVar3 + 0x3c720) = 0;
    *(undefined2 *)(iVar3 + 0x3c710) = 0x3ff;
    *(undefined2 *)(iVar3 + 0x3c730) = 0;
  } while (uVar7 != 0);
  if ((IO8(0x3c022) & 2) == 0) {
    uVar7 = 0x30;
  }
  else {
    uVar7 = 0x60;
  }
  uVar4 = uVar7;
  do {
    uVar8 = 8;
    do {
      uVar8 = uVar8 - 1 & 0xffff;
      wait_if_flag_is_two();
      wait_if_flag_is_two();
      uVar5 = wait_for_bit6_and_return_word();
      bVar2 = IO8(0x4);
      IO8(0x4) = bVar2 & 0x8f | (*(byte *)(uVar8 + 0xfc5c0) & 7) << 4;
      uVar6 = (ushort)(uVar5 >> 0x10);
      iVar3 = uVar8 * 2;
      uVar9 = (undefined2)uVar5;
      if (((uVar5 & 0xffff) < (uint)*(ushort *)(iVar3 + 0x3c700)) &&
         (*(undefined2 *)(iVar3 + 0x3c700) = uVar9, uVar8 == 7)) {
        if ((IO8(0x3c022) & 2) != 0) {
          IO16(0x3c052) = (short)uVar7 - (short)uVar4;
        }
        compute_offset_from_flag();
      }
      if ((uint)*(ushort *)(iVar3 + 0x3c720) < (uVar5 & 0xffff)) {
        *(undefined2 *)(iVar3 + 0x3c720) = uVar9;
      }
      if (uVar6 < *(ushort *)(iVar3 + 0x3c710)) {
        *(ushort *)(iVar3 + 0x3c710) = uVar6;
      }
      if (*(ushort *)(iVar3 + 0x3c730) < uVar6) {
        *(ushort *)(iVar3 + 0x3c730) = uVar6;
      }
      if (((IO8(0x3c022) & 2) != 0) && (uVar8 == 7)) {
        *(undefined2 *)((uVar7 - uVar4) * 2 + 0x3c740) = uVar9;
      }
    } while (uVar8 != 0);
    uVar4 = uVar4 - 1 & 0xffff;
  } while (uVar4 != 0);
  uVar4 = 8;
  do {
    uVar4 = uVar4 - 1 & 0xffff;
    bVar2 = *(byte *)(uVar4 + 0xfc5c8);
    iVar3 = uVar4 * 2;
    *(short *)((uint)bVar2 * 4 + 0x3c500) =
         (short)((uint)*(ushort *)(iVar3 + 0x3c700) + (uint)*(ushort *)(iVar3 + 0x3c720) >> 1);
    *(short *)(((uint)bVar2 * 2 + 1) * 2 + 0x3c500) =
         (short)((uint)*(ushort *)(iVar3 + 0x3c730) + (uint)*(ushort *)(iVar3 + 0x3c710) >> 1);
  } while (uVar4 != 0);
  if ((IO8(0x3c022) & 2) != 0) {
    uVar6 = 0x3ff;
    if ((uint)IO16(0x3c052) < (uint)((int)uVar7 >> 1)) {
      uVar7 = (uint)(ushort)(IO16(0x3c052) + 0x14);
      if (uVar7 < IO16(0x3c052) + 0x30) {
        do {
          uVar1 = *(ushort *)(uVar7 * 2 + 0x3c740);
          if (uVar1 < uVar6) {
            IO8(0x3c051) = (signed char)uVar7 - (signed char)IO16(0x3c052);
            uVar6 = uVar1;
          }
          uVar7 = uVar7 + 1 & 0xffff;
        } while (uVar7 < IO16(0x3c052) + 0x30);
      }
    }
    else {
      uVar7 = IO16(0x3c052) - 0x14 & 0xffff;
      if (IO16(0x3c052) - 0x30 < uVar7) {
        do {
          uVar1 = *(ushort *)(uVar7 * 2 + 0x3c740);
          if (uVar1 < uVar6) {
            IO8(0x3c051) = (signed char)IO16(0x3c052) - (signed char)uVar7;
            uVar6 = uVar1;
          }
          uVar7 = uVar7 - 1 & 0xffff;
        } while (IO16(0x3c052) - 0x30 < uVar7);
      }
    }
    IO8(0x3c023) = IO8(0x3c023) & 0xf7;
    if (IO8(0x3c051) < IO8(0x3f51e)) {
      IO8(0x3c023) = IO8(0x3c023) | 8;
    }
  }
  bVar2 = IO8(0x4);
  IO8(0x4) = bVar2 & 0x8f;
  IO16(0x78) = 0;
  IO16(0x84) = 0;
  IO8(0x3c02b) = IO8(0x3c02b) & 0xf7;
  if (IO8(0x3f501) != '\0') {
    FUN_000cdeb8();
    bVar2 = IO8(0x6);
    IO8(0x6) = bVar2 & 0xbf;
    FUN_000d5642(1);
    FUN_000cdeb8();
    busy_wait_on_mode_flag(500);
    bVar2 = IO8(0x6);
    IO8(0x6) = bVar2 | 0x40;
  }
  return;
}
