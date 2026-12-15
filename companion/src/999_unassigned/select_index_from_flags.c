/* @k10d select_index_from_flags @ 0x000ed4d0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Selects a 1-4 index by comparing a flag-selected constant against three thresholds.
 * summary:
 *   The function uses bit flags in DAT_0003c02b, DAT_0003c066, DAT_0003c086, and
 *   DAT_0003c05d along with a mode byte DAT_0003c25b to pick a base value from constants
 *   DAT_0003c240 through DAT_0003c247. It compares this value against thresholds
 *   DAT_0003c228, DAT_0003c229, and DAT_0003c22a to derive an initial index (1-4), then
 *   adjusts it based on additional flag conditions. The final index and a secondary value
 *   are stored in DAT_0003c24c/DAT_0003c24e and DAT_0003c256/DAT_0003c257 respectively, and
 *   the index is returned.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

int select_index_from_flags(void)

{
  signed char cVar1;
  undefined1 uVar2;
  int iVar3;
  undefined1 uVar4;
  
  iVar3 = 4;
  uVar4 = 4;
  if ((BITS8(0x3c02b).b7 == 0)) {
    if ((BITS8(0x3c066).b0 == 0)) {
      IO8(0x3c02d) = IO8(0x3c244);
      if (IO8(0x3c25b) == '\x02') {
        IO8(0x3c02d) = IO8(0x3c245);
      }
    }
    else if (IO8(0x3c25b) == '\x02') {
      IO8(0x3c02d) = IO8(0x3c247);
    }
    else {
      IO8(0x3c02d) = IO8(0x3c246);
    }
  }
  else if ((BITS8(0x3c066).b0 == 0)) {
    IO8(0x3c02d) = IO8(0x3c240);
    if (IO8(0x3c25b) == '\x02') {
      IO8(0x3c02d) = IO8(0x3c241);
    }
  }
  else if (IO8(0x3c25b) == '\x02') {
    IO8(0x3c02d) = IO8(0x3c243);
  }
  else {
    IO8(0x3c02d) = IO8(0x3c242);
  }
  cVar1 = IO8(0x3c24d);
  if (IO8(0x3c25b) != '\x01') {
    cVar1 = '\x04';
  }
  if (IO8(0x3c25b) == '\x02') {
    cVar1 = IO8(0x3c24f);
  }
  uVar2 = IO8(0x3c02d) < IO8(0x3c228);
  if ((bool)uVar2) {
    uVar4 = 3;
    iVar3 = 3;
  }
  if (IO8(0x3c02d) < IO8(0x3c229)) {
    uVar4 = 2;
    iVar3 = 2;
    uVar2 = 2;
  }
  if (IO8(0x3c02d) < IO8(0x3c22a)) {
    uVar4 = 1;
    iVar3 = 1;
    uVar2 = 3;
  }
  if ((BITS8(0x3c086).b2 == 0)) {
    if ((BITS8(0x3c066).b0 != 0)) {
      if (cVar1 == '\x04') {
        if (iVar3 == 2) {
          uVar4 = 3;
          iVar3 = 3;
        }
        if (iVar3 == 1) {
          uVar4 = 2;
          iVar3 = 2;
        }
      }
      if ((cVar1 == '\x01') && (iVar3 == 4)) {
        uVar4 = 3;
        iVar3 = 3;
      }
    }
    if ((BITS8(0x3c05d).b2 == 0)) {
      if ((cVar1 == '\x02') && ((iVar3 == 4 || (iVar3 == 3)))) {
        uVar4 = 2;
        iVar3 = 2;
      }
      if ((cVar1 == '\x03') && (iVar3 == 4)) {
        uVar4 = 3;
        iVar3 = 3;
      }
    }
  }
  if (IO8(0x3c25b) == '\x01') {
    IO8(0x3c24c) = uVar4;
    IO8(0x3c256) = uVar2;
  }
  if (IO8(0x3c25b) == '\x02') {
    IO8(0x3c24e) = uVar4;
    IO8(0x3c257) = uVar2;
  }
  return iVar3;
}
