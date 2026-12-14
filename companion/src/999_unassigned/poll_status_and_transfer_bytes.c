/* @k10d poll_status_and_transfer_bytes @ 0x000e9b66
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Polls a status flag and transfers bytes between a register pair and a memory buffer
 *   based on a command code.
 * summary:
 *   The function waits for bit 1 of DAT_0003c218 to clear, then reads a command code from
 *   DAT_0003c219. Depending on the code (-0x10 to -0xd), it either reads a byte or word
 *   from the buffer into registers, or writes registers to the buffer. It calls helper
 *   functions poll_status_bit_sequence, FUN_000e9d46, set_global_to_eight_and_call_helper,
 *   and set_flag_and_call_helper_000e9e08 during the process. The loop terminates when bit
 *   2 of the status register is set.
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
void poll_status_and_transfer_bytes(void)

{
  uint8_t st;

  poll_status_bit_sequence();
  IO16(0x3c220) = IO16(0x3c21e);
  poll_status_bit_sequence();
  IO16(0x3c222) = IO16(0x3c21e);
  for (;;) {
    set_flag_and_call_helper_000e9e08();
    do {
      set_global_to_eight_and_call_helper();
    } while (IO8(0x3c218) & 2);
    st = IO8(0x3c218);
    set_flag_and_call_helper_000e9e08();
    IO8(0x3c218) = st;
    if (IO8(0x3c218) & 4) break;
    if (IO8(0x3c219) == 0xf0) {
      IO8(0x3c21f) = *LINK_PTR;
      IO8(0x3c21e) = 0;
      FUN_000e9d46();
    }
    else if (IO8(0x3c219) == 0xf1) {
      IO8(0x3c21e) = *LINK_PTR;
      LINK_PTR = LINK_PTR + 1;
      IO8(0x3c21f) = *LINK_PTR;
      FUN_000e9d46();
    }
    else if (IO8(0x3c219) == 0xf2) {
      poll_status_bit_sequence();
      *LINK_PTR = IO8(0x3c21f);
    }
    else if (IO8(0x3c219) == 0xf3) {
      poll_status_bit_sequence();
      *LINK_PTR = IO8(0x3c21e);
      LINK_PTR = LINK_PTR + 1;
      *LINK_PTR = IO8(0x3c21f);
    }
    LINK_PTR = LINK_PTR + 1;
    IO16(0x3c21a) = IO16(0x3c21a) + 1;
  }
}
