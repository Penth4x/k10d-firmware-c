/* @k10d read_bytes_if_enabled @ 0x000e14be
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Conditionally reads param_3 bytes into param_2 based on a global enable flag and
 *   param_1 range.
 * summary:
 *   Checks bit 5 of DAT_0003c127 and validates param_1 against specific ranges (0x38-0x3b
 *   or 0x65-0x6c) to determine if a read operation should proceed. If enabled, it calls
 *   clear_status_flags_and_reset_counters, initializes a read via
 *   retry_two_times_and_return_status, and loops calling wait_for_flag_and_return_state to
 *   fill the buffer until param_3 bytes are read or a timeout/status flag (DAT_0003c122) is
 *   set. Finally, it calls FUN_000e16d8 and returns the status from DAT_0003c122.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

signed char read_bytes_if_enabled(uint param_1,volatile uint8_t *param_2,short param_3)

{
  byte bVar1;
  int iVar2;
  undefined1 uVar3;
  bool bVar4;
  
  bVar4 = false;
  if ((BITS8(0x3c127).b5 != 0)) {
    if ((param_1 < 0x3c) && (0x37 < param_1)) {
      if (((BITS8(0x3c127).b6 != 0)) && ((param_1 != 0x3b || ((BITS8(0x3c114).b2 != 0))))) {
        bVar4 = true;
      }
    }
    else if ((param_1 < 0x65) || (0x6c < param_1)) {
      bVar4 = true;
    }
    else {
      bVar4 = (BITS8(0x3c128).b7 != 0);
    }
  }
  if (bVar4) {
    clear_status_flags_and_reset_counters();
    iVar2 = retry_two_times_and_return_status(param_1 & 0xff);
    if (iVar2 == 0) {
      bVar1 = IO8(0x0);
      IO8(0x0) = bVar1 | 8;
      do {
        uVar3 = wait_for_flag_and_return_state();
        *param_2 = uVar3;
        param_2 = param_2 + 1;
        param_3 = param_3 + -1;
        if (param_3 == 0) break;
      } while (IO8(0x3c122) == '\0');
      poll_status_flag_and_set_ready();
      if (IO8(0x3c122) != '\0') {
        IO8(0x3c122) = IO8(0x3c122) + '@';
      }
    }
    FUN_000e16d8();
  }
  return IO8(0x3c122);
}
