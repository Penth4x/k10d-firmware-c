/* @k10d FUN_000cb63e @ 0x000cb63e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000cb63e(void)

{
  undefined4 uVar1;
  int iVar2;
  
  if ((((IO8(0x3c021) & 1) != 0) && (IO8(0x3c3b3) == '\x01')) && ((IO8(0x3c030) & 8) == 0)) {
    IO8(0x3c021) = IO8(0x3c021) & 0xfe;
  }
  IO8(0x3ce08) = IO8(0x3ce08) & 0xfe;
  if ((IO8(0x3f282) & 3) != 0) {
    IO8(0x48c) = (IO8(0x3f282) & 3) << 1 | 0x40;
  }
  update_status_flags_and_dispatch_000cd4ac();
  uVar1 = 0;
  if ((((IO8(0x3ce01) & 1) != 0) && ((IO8(0x3ce05) & 1) == 0)) &&
     ((uVar1 = 1, (IO8(0x3ce08) & 8) != 0 && ((IO8(0x3ce08) & 0x10) == 0)))) {
    uVar1 = 2;
  }
  IO8(0x3ce16) = clear_and_set_status_flags_000cb73c(uVar1);
  if ((IO8(0x3c18d) & 0x80) == 0) {
    IO8(0x3ce09) = IO8(0x3ce09) & 0xfe;
  }
  else {
    IO8(0x3ce09) = IO8(0x3ce09) | 1;
  }
  if ((((IO8(0x3ce01) & 0x40) == 0) && (IO8(0x3ce01) = IO8(0x3ce01) & 0x7f, (IO8(0x3ce00) & 1) != 0)
      ) && ((((IO8(0x3c021) & 1) != 0 && ((IO8(0x3c101) & 0x10) != 0)) &&
            ((((IO8(0x3c193) & 1) != 0 && ((IO8(0x3ce09) & 1) != 0)) ||
             (iVar2 = check_four_flag_conditions(), iVar2 != 0)))))) {
    IO8(0x3ce01) = IO8(0x3ce01) | 0x80;
  }
  if (((IO8(0x3c180) & 8) == 0) && ((IO8(0x3c18d) & 0x40) != 0)) {
    FUN_000d04ba(0);
  }
  if ((((IO8(0x3c4dd) & 2) != 0) && (IO16(0x3c4a0) != 0xce76)) && (IO16(0x3c4a0) != 0xce77)) {
    IO16(0x3c4a0) = -0x3189;
  }
  sync_two_state_variables();
  return;
}
