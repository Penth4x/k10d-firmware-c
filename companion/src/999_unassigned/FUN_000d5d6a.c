/* @k10d FUN_000d5d6a @ 0x000d5d6a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

signed char FUN_000d5d6a(void)

{
  byte bVar1;
  uint uVar2;
  undefined1 uVar3;
  uint uVar4;
  
  uVar2 = IO32(0x3c280) - 1;
  (*(code *)(&PTR_LAB_000fb50c)[IO8(0x3c320)])();
  uVar4 = 0;
  if (IO32(0x3c280) != 0) {
    do {
      bVar1 = IO8(0xa);
      IO8(0xa) = bVar1 | 0x40;
      if (uVar4 < IO32(0x3c314)) {
        uVar3 = (&DAT_0003c2ca)[uVar4];
      }
      else {
        uVar3 = 0;
      }
      dispatch_pending_event_000d5e64();
      if (IO8(0x3c319) == '\0') {
        IO8(0xc1) = uVar3;
        bVar1 = IO8(0xa);
        IO8(0xa) = bVar1 & 0xbf;
        wait_flag_and_call_helper();
        bVar1 = IO8(0xd0);
        IO8(0xd0) = bVar1 & 0xfe;
        uVar3 = IO8(0xc1);
        if (IO8(0x3c319) != '\0') {
          return IO8(0x3c319);
        }
        if (uVar4 < IO32(0x3c310)) {
          (&DAT_0003c284)[uVar4] = uVar3;
        }
        if (uVar4 < uVar2) {
          dispatch_pending_event_000d5ec0();
        }
      }
      else {
        bVar1 = IO8(0xd0);
        IO8(0xd0) = bVar1 & 0xfe;
        bVar1 = IO8(0xa);
        IO8(0xa) = bVar1 & 0xbf;
      }
      if (IO8(0x3c319) != '\0') {
        return IO8(0x3c319);
      }
      uVar4 = uVar4 + 1;
    } while (uVar4 < IO32(0x3c280));
  }
  if (IO8(0x3c319) == '\0') {
    (*(code *)(&PTR_FUN_000fb90c)[IO8(0x3c31a)])();
  }
  return IO8(0x3c319);
}
