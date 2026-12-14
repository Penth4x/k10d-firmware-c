/* @k10d enter_infinite_loop_000e2622 @ 0x000e2622
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls two setup functions then spins in an infinite loop.
 * summary:
 *   Invokes write_masked_field_and_call_two_routines with arguments 0xf and 3, then
 *   busy_wait_on_mode_flag with argument 0x50, and finally enters a do-while(true) loop
 *   that never exits. The function never returns, suggesting it is a terminal state or
 *   watchdog handler. No further context is available from the unnamed callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* stock: select the converter mode, start a conversion on 0x78/0x79 and wait for its done flag
   (0x79 bit 6; Ghidra took the wait for a halt), then store the result */
void enter_infinite_loop_000e2622(void)
{
  write_masked_field_and_call_two_routines(0xf, 3);
  busy_wait_on_mode_flag(0x50);
  IO8(0x79) = 0;
  IO8(0x78) = 0x20;
  BITS8(0x79).b7 = 1;
  BITS8(0x79).b1 = 1;
  while (!BITS8(0x79).b6) {
  }
  IO8(0x79) = 0;
  call_d5678_with_0x14();
  IO16(0x3c07a) = (unsigned short)set_two_byte_nibble_fields(2);
  write_masked_field_and_call_two_routines(0xf, 0);
}
