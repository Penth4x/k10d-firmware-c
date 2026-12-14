/* @k10d compute_buffer_size_and_flags @ 0x000c123c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Calculates a size by summing conditional fields and sets two status bits based on the
 *   result.
 * summary:
 *   The function sums a series of values from DAT_0003c520 through DAT_0003c52d,
 *   conditionally adding some based on comparisons with DAT_0003f503. It passes the total
 *   and a count to unsigned_divide. If the result times 4 exceeds 0x350, it sets bit 1 of
 *   DAT_0003c581; if it is less than 0x90, it sets bit 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void compute_buffer_size_and_flags(void)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  IO8(0x3c581) = IO8(0x3c581) & 0xfc;
  uVar1 = (uint)IO8(0x3c520);
  if (IO8(0x3f503) < IO8(0x3c521)) {
    uVar1 = uVar1 + IO8(0x3c521);
  }
  uVar3 = (uint)(IO8(0x3c521) <= IO8(0x3f503));
  iVar2 = uVar1 + IO8(0x3c522);
  if (IO8(0x3f503) < IO8(0x3c523)) {
    iVar2 = iVar2 + (uint)IO8(0x3c523);
  }
  else {
    uVar3 = uVar3 + 1;
  }
  iVar2 = iVar2 + (uint)IO8(0x3c524) + (uint)IO8(0x3c525) + (uint)IO8(0x3c526) + (uint)IO8(0x3c527);
  if (IO8(0x3f503) < IO8(0x3c528)) {
    iVar2 = iVar2 + (uint)IO8(0x3c528);
  }
  else {
    uVar3 = uVar3 + 1;
  }
  if (IO8(0x3f503) < IO8(0x3c529)) {
    iVar2 = iVar2 + (uint)IO8(0x3c529);
  }
  else {
    uVar3 = uVar3 + 1;
  }
  if (IO8(0x3f503) < IO8(0x3c52a)) {
    iVar2 = iVar2 + (uint)IO8(0x3c52a);
  }
  else {
    uVar3 = uVar3 + 1;
  }
  if (IO8(0x3f503) < IO8(0x3c52b)) {
    iVar2 = iVar2 + (uint)IO8(0x3c52b);
  }
  else {
    uVar3 = uVar3 + 1;
  }
  if (IO8(0x3f503) < IO8(0x3c52c)) {
    iVar2 = iVar2 + (uint)IO8(0x3c52c);
  }
  else {
    uVar3 = uVar3 + 1;
  }
  if (IO8(0x3f503) < IO8(0x3c52d)) {
    iVar2 = iVar2 + (uint)IO8(0x3c52d);
  }
  else {
    uVar3 = uVar3 + 1;
  }
  iVar2 = unsigned_divide(iVar2,0xe - uVar3);
  if (0x350 < (uint)(iVar2 * 4)) {
    IO8(0x3c581) = IO8(0x3c581) | 2;
  }
  if ((uint)(iVar2 * 4) < 0x90) {
    IO8(0x3c581) = IO8(0x3c581) | 1;
  }
  return;
}
