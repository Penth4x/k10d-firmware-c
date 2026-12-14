/* @k10d FUN_000cbb18 @ 0x000cbb18
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t FUN_000cbb18(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = 0xb;
  extract_nibble_from_byte();
  if ((IO8(0x3ce00) & 0x20) == 0) {
    iVar2 = read_bits_4_to_6_of_dat_0003c037();
    if ((iVar2 == 0) && ((IO8(0x3ce06) & 0x40) == 0)) {
      IO8(0x3ce06) = IO8(0x3ce06) | 0x40;
    }
    else {
      update_nibble_and_flag_state();
    }
    iVar2 = read_bits_4_to_6_of_dat_0003c037();
    if (((iVar2 != 0) && (bVar1 = IO8(0x5), (bVar1 & 4) == 0)) || ((IO8(0x3ce06) & 0x10) == 0))
    {
      IO8(0x3ce06) = IO8(0x3ce06) | 0x80;
      wait_for_bit2_of_dat_00000057();
    }
    clear_flag_and_call_helpers();
    compute_and_dispatch_adjusted_value();
    check_and_clear_state_flags_000ce88c();
    uVar3 = 0;
    iVar2 = poll_event_and_dispatch_000cbe84(3,1);
    if ((iVar2 == 0) || (((IO8(0x3ce00) & 0x40) == 0 && (IO8(0x3ce10) != '\x01')))) {
      while( true ) {
        if ((IO8(0x3ce00) & 0x40) == 0) {
          IO8(0x3ce10) = 2;
          return 0;
        }
        if (((IO8(0x3ce00) & 0x40) != 0) && ((IO8(0x3ce06) & 0x40) == 0)) break;
        iVar2 = poll_event_and_dispatch_000cbe84(3,1);
        if (iVar2 != 0) {
          if ((IO8(0x3ce00) & 0x40) != 0) {
            return 0;
          }
          if (IO8(0x3ce10) == '\x01') {
            return 0;
          }
        }
      }
      if ((IO8(0x3ce06) & 0x20) == 0) {
        uVar3 = 1;
      }
      else {
        set_flag_bits_in_dat_0003ce00();
        uVar3 = 0xb;
      }
    }
  }
  return uVar3;
}
