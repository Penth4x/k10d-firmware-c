/* @k10d FUN_000dbc14 @ 0x000dbc14
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000dbc14(void)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  
  sVar2 = IO16(0x3c812);
  sVar1 = IO16(0x3c810);
  if (1 < IO16(0x3c884)) {
    IO16(0x3c810) = (short)(((int)IO16(0x3c810) + (int)IO16(0x3c886)) / 2);
    IO16(0x3c812) = (short)(((int)IO16(0x3c812) + (int)IO16(0x3c888)) / 2);
    uVar3 = 1;
    if (1 < IO16(0x3c884)) {
      do {
        update_two_axis_pid_loops();
        uVar3 = uVar3 + 1;
      } while (uVar3 < IO16(0x3c884));
    }
  }
  IO16(0x3c810) = sVar1;
  IO16(0x3c812) = sVar2;
  update_two_axis_pid_loops();
  IO16(0x3c886) = IO16(0x3c810);
  IO16(0x3c888) = IO16(0x3c812);
  return;
}
