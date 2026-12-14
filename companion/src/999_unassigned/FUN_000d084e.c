/* @k10d FUN_000d084e @ 0x000d084e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000d084e(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = IO16(0x3f2aa);
  if ((((IO8(0x3ce00) & 0x80) != 0) && ((IO8(0x3f55e) & 0x10) != 0)) &&
     (IO16(0x3ce18) < (ushort)((ushort)IO8(0x3f49d) + (ushort)IO8(0x3f49c)))) {
    FUN_000d5642((ushort)IO8(0x3f49d) - (IO16(0x3ce18) - IO8(0x3f49c)));
  }
  if ((uVar2 != 0) &&
     ((((IO8(0x3ce00) & 0x40) != 0 && (IO8(0x3cfc7) < '\x01')) || ((IO8(0x3ce09) & 0xc0) != 0)))) {
    if ((IO8(0x3ce01) & 1) != 0) {
      uVar2 = uVar2 >> 3;
    }
    clear_bit3_and_halt(IO16(0x3f2ae));
    do {
      busy_wait_on_mode_flag(100);
      bVar1 = IO8(0x2);
      if ((bVar1 & 0x10) == 0) break;
      uVar2 = uVar2 - 1;
    } while (uVar2 != 0);
    clear_bit3_and_halt(IO16(0x3cf0a) | 8);
    if (((IO8(0x3ce01) & 1) == 0) && (uVar2 == 0)) {
      poll_status_and_set_flags();
    }
  }
  step_pointer_by_flagged_interval(0);
  call_d05b8_with_fffb();
  IO16(0x3cf0a) = IO16(0x3f2ae);
  if ((IO8(0x3cf0e) & 0xf) != 0) {
    IO16(0x3cf0a) = IO16(0x3f2ae) & 0xffef;
  }
  clear_bit3_and_halt(IO16(0x3cf0a));
  return;
}
