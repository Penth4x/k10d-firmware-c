/* @k10d FUN_000f8274 @ 0x000f8274
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f8274(int param_1)
{
  byte bVar1;
  undefined1 uVar2;
  int iVar3;
  uint uVar4;
  
  do {
    FUN_000f85fe();
    if (param_1 == 1) {
      FUN_000f8646();
    }
    FUN_000f8734();
    FUN_000f845c();
    FUN_000f8556();
    uVar4 = 0;
    do {
      iVar3 = FUN_000f833a(uVar4,param_1);
      if (iVar3 != 0) break;
      uVar4 = uVar4 + 1;
    } while (uVar4 < 5);
    FUN_000f8556();
    FUN_000f8480();
    FUN_000f83ee(param_1);
    FUN_000f876c();
    if (iVar3 == 0) {
      if (param_1 == 1) {
        FUN_000f86f6();
      }
    }
    else {
      FUN_000f871c(iVar3);
    }
    iVar3 = FUN_000f8422();
    if (iVar3 == 1) {
      FUN_000f88a6();
      bVar1 = IO8(0xa);
      IO8(0xa) = bVar1 & 0xfd;
      FUN_000f88e8(0x270);
      bVar1 = IO8(0xa);
      IO8(0xa) = bVar1 & 0xfb;
      FUN_000f88e8(0x1869);
      IO8(0x3c00b) = IO8(0x3c00b) & 0xbf;
      FUN_000f890c(IO8(0x3c00b));
      FUN_000f88e8(0x270);
      IO8(0x484) = 0x78;
      IO8(0x482) = 0x11;
      IO8(0x483) = 0xa5;
      IO8(0x483) = 0x5a;
      bVar1 = IO8(0x482);
      while ((bVar1 & 0x80) == 0) {
        bVar1 = IO8(0x482);
      }
      do {
        IO8(0x481) = 1;
        uVar2 = IO8(0x481);
        uVar2 = IO8(0x481);
      } while( true );
    }
  } while( true );
}
