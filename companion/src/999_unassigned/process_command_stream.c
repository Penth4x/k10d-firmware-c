/* @k10d process_command_stream @ 0x000e9a6c
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Iterates through a command buffer, dispatching on command codes to read/write data via
 *   helper functions.
 * summary:
 *   The function initializes a pointer to a data buffer (DAT_0003c223) and enters a loop
 *   that polls a status register (DAT_0003c218) until a specific bit is clear. It then
 *   reads a command code from DAT_0003c219 and executes one of seven cases: reading
 *   byte/word data, writing byte/word data, calling a function with a parameter, or calling
 *   a two-argument function. The loop continues until a termination condition (bit 2 of
 *   status) is met. All callees are unverified, but the pattern strongly suggests a command
 *   interpreter or protocol handler.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

/* stock keeps a byte pointer in the word at 0x3c220 (0x30000 + a 16-bit offset) and addresses it as 0x3c223:
   FR word accesses ignore the low two address bits, so `ld @0x3c223` reads 0x3c220. Ghidra made that an
   odd-addressed ushort*; written from stock. */
#define LINK_PTR (*(volatile uint8_t * volatile *)0x3c220)
void process_command_stream(void)

{
  uint8_t st;

  poll_status_bit_sequence();
  IO16(0x3c222) = IO16(0x3c21e);
  IO32(0x3c220) = IO16(0x3c21e) + 0x30000;
  IO16(0x3c21a) = IO16(0x3c21e);
  for (;;) {
    set_flag_and_call_helper_000e9e08();
    do {
      set_global_to_eight_and_call_helper();
    } while (IO8(0x3c218) & 2);
    st = IO8(0x3c218);
    set_flag_and_call_helper_000e9e08();
    IO8(0x3c218) = st;
    if (IO8(0x3c218) & 4) break;
    switch (IO8(0x3c219)) {
    case 2:
      IO8(0x3c21f) = *LINK_PTR;
      IO8(0x3c21e) = 0;
      FUN_000e9d46();
      break;
    case 3:
      IO8(0x3c21e) = *LINK_PTR;
      LINK_PTR = LINK_PTR + 1;
      IO8(0x3c21f) = *LINK_PTR;
      FUN_000e9d46();
      break;
    case 4:
      poll_status_bit_sequence();
      *LINK_PTR = IO8(0x3c21f);
      break;
    case 5:
      poll_status_bit_sequence();
      *LINK_PTR = IO8(0x3c21e);
      LINK_PTR = LINK_PTR + 1;
      *LINK_PTR = IO8(0x3c21f);
      break;
    case 6:
      IO16(0x3c21e) = (uint16_t)FUN_000e9fd2(IO16(0x3c21a));
      FUN_000e9d46();
      break;
    case 7:
      poll_status_bit_sequence();
      check_and_run_two_routines(IO16(0x3c21a), IO16(0x3c21e));
      break;
    }
    LINK_PTR = LINK_PTR + 1;
    IO16(0x3c21a) = IO16(0x3c21a) + 1;
  }
}
