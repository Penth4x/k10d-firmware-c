/* @k10d FUN_000f8832 @ 0x000f8832
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

undefined4 FUN_000f8832(void)
{
  byte bVar1;
  undefined1 uVar2;
  int iVar3;
  signed char *pcVar4;
  
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 | 0x40;
  bVar1 = IO8(0x5);
  while ((bVar1 & 1) == 0) {
    bVar1 = IO8(0x5);
  }
  IO8(0xc1) = 0xf0;
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 & 0xbf;
  bVar1 = IO8(0xc0);
  while ((bVar1 & 0x10) == 0) {
    bVar1 = IO8(0xc0);
  }
  uVar2 = IO8(0xc1);
  bVar1 = IO8(0x5);
  while ((bVar1 & 1) != 0) {
    bVar1 = IO8(0x5);
  }
  pcVar4 = (signed char *)0x000C0000;   /* the start of the companion flash */
  iVar3 = 0x40000;
  do {
    iVar3 = iVar3 + -1;
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 | 0x40;
    bVar1 = IO8(0x5);
    while ((bVar1 & 1) == 0) {
      bVar1 = IO8(0x5);
    }
    IO8(0xc1) = *pcVar4;
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0xbf;
    bVar1 = IO8(0xc0);
    while ((bVar1 & 0x10) == 0) {
      bVar1 = IO8(0xc0);
    }
    uVar2 = IO8(0xc1);
    bVar1 = IO8(0x5);
    while ((bVar1 & 1) != 0) {
      bVar1 = IO8(0x5);
    }
    pcVar4 = pcVar4 + 1;
  } while (iVar3 != 0);
  return 0;
}
