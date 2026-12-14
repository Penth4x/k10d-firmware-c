/* @k10d update_status_flags_and_write_state @ 0x000d4b7a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Computes and updates a set of global status flags based on input parameters, then
 *   writes the resulting state to memory.
 * summary:
 *   The function initializes a global flag (DAT_0003cb80) and conditionally updates several
 *   other global bytes (DAT_0003cbd4, DAT_0003cbb7, DAT_0003cbd2, DAT_0003cbd3) based on
 *   the value of param_1 and calls to helper functions. It then writes these computed
 *   values back to memory locations relative to param_1 (e.g., param_1 + 0x3cb9c). The
 *   logic involves bit manipulation and conditional branching based on the return values of
 *   FUN_000d51a2, FUN_000d5236, and dispatch_state_machine_000d52dc.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_status_flags_and_write_state(int param_1)

{
  bool bVar1;
  byte bVar2;
  int iVar3;
  
  IO8(0x3cb80) = 0;
  if ((((&DAT_0003cf10)[param_1] & 0x80) == 0) || (iVar3 = select_priority_level(param_1), iVar3 != 3))
  goto LAB_000d4d3e;
  populate_global_state_from_index(param_1);
  IO8(0x3cc95) = *(undefined1 *)(param_1 + 0x3cc96);
  IO8(0x3cbd4) = *(byte *)(param_1 + 0x3cbd5) & 0x82;
  IO8(0x3cbb7) = *(byte *)(param_1 + 0x3cbb8) & 0x60;
  bVar2 = (&DAT_0003cf10)[param_1] & 0xf;
  if ((uint)IO8(0x3cc6f) == param_1 + 1U) {
    IO8(0x3cbef) = IO8(0x3cbef) & 0xbf;
  }
  else {
    IO8(0x3cbef) = IO8(0x3cbef) | 0x40;
  }
  if ((param_1 == 0x10) || (param_1 == 9)) {
    IO8(0x3cbd2) = IO8(0x3cbd2) | 2;
  }
  else {
    IO8(0x3cbd2) = IO8(0x3cbd2) | 1;
  }
  if ((IO8(0x3cbd2) & 0xf & IO8(0x3cbd2) >> 4) == 0) {
    IO8(0x3cbd3) = bVar2 | IO8(0x3cbd3) & 0xe0;
  }
  else {
    IO8(0x3cbd3) = bVar2 | IO8(0x3cbd3) & 0xf0 | 0x10;
  }
  update_state_flags_and_call_helpers();
  iVar3 = FUN_000d51a2();
  if ((iVar3 == 0) && (iVar3 = FUN_000d5236(), iVar3 == 0)) {
    iVar3 = dispatch_state_machine_000d52dc();
  }
  if (iVar3 == 1) {
    IO8(0x3cb80) = IO8(0x3cb80) | 0x20;
    IO8(0x3cbb7) = IO8(0x3cbb7) | 0x20;
LAB_000d4c8e:
    IO8(0x3cb80) = IO8(0x3cb80) & 0xfe;
    IO8(0x3cbd4) = IO8(0x3cbd4) & 0x7d;
  }
  else if (iVar3 == 2) goto LAB_000d4c8e;
  if ((IO8(0x3cb9b) & 0x10) == 0) {
    IO8(0x3cb80) = IO8(0x3cb80) & 0xef;
  }
  else {
    IO8(0x3cb80) = IO8(0x3cb80) | 0x10;
  }
  if ((IO8(0x3cb9b) & 0x20) == 0) {
    IO8(0x3cb80) = IO8(0x3cb80) & 0xdf;
  }
  else {
    IO8(0x3cb80) = IO8(0x3cb80) | 0x20;
  }
  IO8(0x3cbd2) = IO8(0x3cbd2) & 0xf0;
  bVar1 = false;
  if (((IO8(0x3cb80) & 8) != 0) && ((IO8(0x3ce07) & 8) == 0)) {
    bVar1 = true;
  }
  if (bVar1) {
    IO8(0x3cbb7) = IO8(0x3cbb7) | 0x40;
  }
  else {
    IO8(0x3cbb7) = IO8(0x3cbb7) & 0xbf;
  }
  *(byte *)(param_1 + 0x3cb9c) = IO8(0x3cb9b);
  *(byte *)(param_1 + 0x3cbd5) = IO8(0x3cbd4);
  *(byte *)(param_1 + 0x3cbb8) = IO8(0x3cbb7);
  *(undefined1 *)(param_1 + 0x3cc96) = IO8(0x3cc95);
  iVar3 = param_1 * 2;
  *(undefined2 *)(iVar3 + 0x3cbf2) = IO16(0x3cbf0);
  *(undefined2 *)(iVar3 + 0x3cc32) = IO16(0x3cc30);
  *(undefined1 *)(param_1 + 0x3ccdc) = IO8(0x3ccd6);
  *(undefined2 *)(iVar3 + 0x3ccf6) = IO16(0x3ccd8);
  update_two_signed_offsets(param_1);
LAB_000d4d3e:
  *(byte *)(param_1 + 0x3cb81) = IO8(0x3cb80);
  return;
}
