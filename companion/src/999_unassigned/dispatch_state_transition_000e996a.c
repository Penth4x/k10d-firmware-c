/* @k10d dispatch_state_transition_000e996a @ 0x000e996a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Dispatches actions based on the value of DAT_0003c219, calling specific handlers and
 *   updating state flags.
 * summary:
 *   The function checks the integer value stored at DAT_0003c219 against several negative
 *   constants (-9, -6, -5, -3). Depending on the match, it calls different subroutines
 *   (FUN_000e9d46, poll_status_bit_sequence, busy_wait_on_mode_flag, FUN_000d5642) and
 *   modifies global state variables like DAT_0003c022 and DAT_000000d8. It returns 1 only
 *   in the -3 case, otherwise 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t dispatch_state_transition_000e996a(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (IO8(0x3c219) == 0xf7) {
    IO16(0x3c21e) = (ushort)IO8(0x3c018);
    FUN_000e9d46();
  }
  else if (IO8(0x3c219) == 0xfa) {
    poll_status_bit_sequence();
    busy_wait_on_mode_flag(IO16(0x3c21e));
  }
  else if (IO8(0x3c219) == 0xfb) {
    poll_status_bit_sequence();
    FUN_000d5642(IO16(0x3c21e));
  }
  else if ((IO8(0x3c219) != 0xfc) && (IO8(0x3c219) == 0xfd)) {
    uVar1 = 1;
    IO8(0xdb) = 0x1f;
    IO16(0xd8) = 0;
    IO16(0xea) = 32000;
    IO16(0xe8) = 0x100;
    IO16(0xec) = 3;
    IO8(0xdb) = 0xb;
    poll_status_bit_sequence();
    if (IO8(0x3c21f) == '\0') {
      IO16(0x3c058) = 0;
      FUN_000e786a();
      IO8(0x3c022) = IO8(0x3c022) & 0xf7;
    }
    if (IO8(0x3c21f) == '\x01') {
      IO8(0x3c022) = IO8(0x3c022) | 8;
    }
    if (IO8(0x3c21f) == '\x02') {
      IO8(0x3c022) = IO8(0x3c022) & 0xf7;
    }
    if (IO8(0x3c21f) == '\x03') {
      dispatch_on_flag_bits_000e7846();
      uVar1 = 0;
    }
  }
  return uVar1;
}
