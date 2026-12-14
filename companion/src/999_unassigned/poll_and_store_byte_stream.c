/* @k10d poll_and_store_byte_stream @ 0x000d7000
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Waits for a status flag, then reads a byte from a register and optionally copies a
 *   0x1bfe-byte buffer.
 * summary:
 *   The function polls DAT_00000005 and _DAT_00000001 for specific bit conditions. If a
 *   condition is met, it updates a flag in DAT_0003c030 and calls FUN_000d5fbe. Otherwise,
 *   it waits for DAT_00000005 bit 0, calls initialize_several_globals, and reads a byte
 *   from _DAT_000000c1 into DAT_0003c31a. If that byte is 0xf1, it loops 0x1bfe times,
 *   reading bytes from _DAT_000000c1 and writing them to memory at 0x3d000.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int poll_and_store_byte_stream(void)

{
  byte bVar1;
  undefined1 uVar2;
  uint uVar3;
  int iVar4;
  
  iVar4 = 0;
  bVar1 = IO8(0x5);
  do {
    if ((bVar1 & 2) != 0) {
LAB_000d7044:
      if (iVar4 == 0) {
        __DI();
        bVar1 = IO8(0xd1);
        IO8(0xd1) = bVar1 & 0xfe;
        bVar1 = IO8(0xa);
        IO8(0xa) = bVar1 | 0x80;
        bVar1 = IO8(0x5);
        while ((bVar1 & 1) == 0) {
          bVar1 = IO8(0x5);
        }
        initialize_several_globals();
        bVar1 = IO8(0xa);
        IO8(0xa) = bVar1 | 0x40;
        IO8(0xc1) = 0;
        bVar1 = IO8(0xa);
        IO8(0xa) = bVar1 & 0xbf;
        bVar1 = IO8(0xc0);
        while ((bVar1 & 0x10) == 0) {
          bVar1 = IO8(0xc0);
        }
        IO8(0x3c31a) = IO8(0xc1);
        bVar1 = IO8(0x5);
        while ((bVar1 & 1) != 0) {
          bVar1 = IO8(0x5);
        }
        if (IO8(0x3c31a) == -0xf) {
          uVar3 = 0;
          do {
            bVar1 = IO8(0xa);
            IO8(0xa) = bVar1 | 0x40;
            bVar1 = IO8(0x5);
            while ((bVar1 & 1) == 0) {
              bVar1 = IO8(0x5);
            }
            IO8(0xc1) = 0;
            bVar1 = IO8(0xa);
            IO8(0xa) = bVar1 & 0xbf;
            bVar1 = IO8(0xc0);
            while ((bVar1 & 0x10) == 0) {
              bVar1 = IO8(0xc0);
            }
            uVar2 = IO8(0xc1);
            *(undefined1 *)(uVar3 + 0x3d000) = uVar2;
            bVar1 = IO8(0x5);
            while ((bVar1 & 1) != 0) {
              bVar1 = IO8(0x5);
            }
            uVar3 = uVar3 + 1;
          } while (uVar3 < 0x1bfe);
        }
      }
      return iVar4;
    }
    bVar1 = IO8(0x1);
    if ((bVar1 & 4) != 0) {
      bVar1 = IO8(0x1);
      if ((bVar1 & 7) >> 2 == 0) {
        IO8(0x3c030) = IO8(0x3c030) & 0xfb;
      }
      else {
        IO8(0x3c030) = IO8(0x3c030) | 4;
      }
      FUN_000d5fbe();
      iVar4 = 1;
      goto LAB_000d7044;
    }
    bVar1 = IO8(0x5);
  } while( true );
}
