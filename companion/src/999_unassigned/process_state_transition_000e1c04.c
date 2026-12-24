/* @k10d process_state_transition_000e1c04 @ 0x000e1c04
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Updates a state counter and toggles control flags based on status bits and helper
 *   function results.
 * summary:
 *   The function checks bit 6 of DAT_0003c114 and, if set, calls clear_bit7_and_call_helper
 *   and wait_for_flag_with_timeout_000e22da, setting DAT_0003c122 to 2 on success. It then
 *   conditionally calls wait_for_flag_bits and poll_flag_and_set_state with argument 100,
 *   modifying flags in DAT_00000403, DAT_00000503, and DAT_00000003. Finally, it increments
 *   DAT_0003c122 if non-zero and calls lens_handler_0e1798, returning the updated value of
 *   DAT_0003c122.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

signed char process_state_transition_000e1c04(void)

{
  byte bVar1;
  int iVar2;
  
  if ((BITS8(0x3c114).b6 != 0)) {
    clear_bit7_and_call_helper();
    iVar2 = wait_for_flag_with_timeout_000e22da();
    if (iVar2 == 0) {
      IO8(0x3c122) = '\x02';
    }
  }
  if ((IO8(0x3c122) == '\0') && (iVar2 = wait_for_flag_bits(100), iVar2 == 0)) {
    bVar1 = IO8(0x3);
    IO8(0x3) = bVar1 | 0x10;
    bVar1 = IO8(0x403);
    IO8(0x403) = bVar1 | 0x10;
    bVar1 = IO8(0x503);
    IO8(0x503) = bVar1 & 0xef;
    bVar1 = IO8(0x3);
    IO8(0x3) = bVar1 & 0xef;
    iVar2 = poll_flag_and_set_state(100);
    if (iVar2 == 0) {
      bVar1 = IO8(0x3);
      IO8(0x3) = bVar1 | 0x10;
      poll_flag_and_set_status(5);
    }
    bVar1 = IO8(0x403);
    IO8(0x403) = bVar1 & 0xef;
    bVar1 = IO8(0x503);
    IO8(0x503) = bVar1 | 0x10;
  }
  if (IO8(0x3c122) != '\0') {
    IO8(0x3c122) = IO8(0x3c122) + ' ';
    lens_handler_0e1798();
  }
  return IO8(0x3c122);
}
