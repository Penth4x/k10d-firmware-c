/* @k10d FUN_000c145c @ 0x000c145c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000c145c(void)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  uint uVar4;
  
  uVar4 = (uint)IO16(0x3c5a0);
  uVar1 = (ushort)IO8(0x3c568);
  sVar2 = compute_buffer_overflow_delta();
  sVar3 = read_shifted_status_field();
  IO16(0x3c562) = ((short)(uVar4 + 2 >> 2) + uVar1 + sVar2) - sVar3;
  return;
}
