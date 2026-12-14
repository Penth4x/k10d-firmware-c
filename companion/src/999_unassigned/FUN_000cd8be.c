/* @k10d FUN_000cd8be @ 0x000cd8be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000cd8be(void)

{
  short sVar1;
  short sVar2;
  int iVar3;
  
  sVar2 = 0;
  IO8(0x3ce07) = IO8(0x3ce07) & 0xbf;
  IO8(0x3ce7e) = IO8(0x3ce7e) & 0xfe;
  IO8(0x3ce08) = IO8(0x3ce08) & 0xfd;
  IO8(0x3ce10) = 1;
  conditional_call_gate();
  if ((IO8(0x3ce00) & 0x40) != 0) {
    FUN_000cc6d6();
    FUN_000d19f0();
    IO8(0x3ce08) = IO8(0x3ce08) | 0x10;
    IO8(0x3ce06) = IO8(0x3ce06) & 0xef | 0x40;
    IO8(0x3ce10) = 3;
    if ((IO8(0x3c447) == '\x01') && (IO8(0x3ce2f) == 0)) {
      IO8(0x3ce2f) = IO8(0x3cbef) & 0xf;
    }
  }
  if (((IO8(0x3ce00) & 0x40) == 0) || (IO8(0x3c447) != '\x01')) {
    clear_flag_bit_and_counter();
  }
  sVar1 = IO16(0x3ce18);
  iVar3 = 0x12 - (uint)(IO8(0x3c564) >> 3);
  if (-1 < iVar3) {
    sVar2 = 1;
    for (; iVar3 != 0; iVar3 = iVar3 + -1) {
      sVar2 = sVar2 << 1;
    }
  }
  IO16(0x3ce38) = compute_offset_with_flag();
  IO16(0x3ce38) = IO16(0x3ce38) + sVar1;
  IO16(0x3ce18) = (IO8(0x3f4aa) & 0xf) + sVar2 + IO16(0x3c1f2);
  sVar2 = compute_offset_from_flags();
  IO16(0x3ce34) = IO16(0x3ce38);
  accumulate_signed_offsets();
  copy_two_record_blocks();
  IO16(0x3ce50) = IO16(0x3ce52);
  IO16(0x3ce3a) = -sVar2;
  IO16(0x3ce30) = -sVar2;
  return;
}
