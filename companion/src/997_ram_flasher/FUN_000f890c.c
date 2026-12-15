/* @k10d FUN_000f890c @ 0x000f890c
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f890c(uint param_1)
{
  byte bVar1;
  undefined1 uVar2;
  
  uVar2 = IO8(0x420);
  IO8(0x420) = 0;
  IO8(0x3c00b) = IO8(0x3c00b) & 0xf | (byte)(param_1 & 0xf0);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xe0 | 0x1a;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xdf;
  FUN_000f88e8(5);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x20;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xe0 | (byte)((int)(param_1 & 0xf0) >> 4) | 0x10;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xbf;
  FUN_000f88e8(5);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x40;
  IO8(0x420) = uVar2;
  return;
}
