/* @k10d clear_bit3_and_halt @ 0x000d05b8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears bit 3 of a global flag and calls a helper with 2 or 8 before entering an
 *   infinite loop.
 * summary:
 *   The function unconditionally clears bit 3 (mask 0xf7) of DAT_00000002. It then branches
 *   on the low 3 bits of param_1: if the value is 5, 6, or 7 (i.e., (param_1 ^ 0xffffffff)
 *   & 7 < 5), it calls busy_wait_on_mode_flag(2); otherwise it calls
 *   busy_wait_on_mode_flag(8). Finally, it enters an infinite do-while loop, effectively
 *   halting execution. The role of DAT_00000002 and busy_wait_on_mode_flag is not
 *   determinable from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* stock 0xd05b8: with interrupts masked, drop port 0x02 bit 3, send param_1's two bytes over the serial unit at
   0x70-0x77 (timing from 0x3f492/0x3f493), wait out a mode-dependent delay, raise the port bit again. Ghidra
   decompiled only the delay calls and took the transfer's status waits for a halt. */
void clear_bit3_and_halt(uint param_1)
{
  uint sel = ~param_1 & 7;
  uint t;
  uint32_t ps;
  volatile uint8_t rx;   /* fcc drops a discarded volatile read; reading SIDR clears RDRF */

  ps = companion_read_ps();
  __DI();
  BITS8(0x2).b3 = 0;
  if ((int)sel <= 4) {
    busy_wait_on_mode_flag(2);
    t = IO8(0x3f492);
  }
  else {
    busy_wait_on_mode_flag(8);
    t = IO8(0x3f493);
  }
  IO8(0x77) = 0;
  IO16(0x74) = (unsigned short)t;
  IO8(0x73) = 0xb2;
  IO8(0x72) = 0x13;
  IO8(0x70) = 0;
  IO8(0x77) = 2;
  IO8(0x71) = (unsigned char)param_1;
  while (!BITS8(0x70).b3) {
  }
  IO8(0x71) = (unsigned char)((int)param_1 >> 8);
  while (!BITS8(0x70).b4) {
  }
  rx = IO8(0x71);
  (void)rx;
  while (!BITS8(0x70).b4) {
  }
  rx = IO8(0x71);
  (void)rx;
  if (sel == 4) {
    IO16(0x3cf08) = (unsigned short)param_1;
    t = IO8(0x3f494);
  }
  else if ((int)sel >= 5) {
    t = IO8(0x3f495);
  }
  else {
    t = 8;
  }
  if (BITS8(0x3f284).b1) {
    t = t << 1;
  }
  busy_wait_on_mode_flag((unsigned short)t);
  BITS8(0x2).b3 = 1;
  companion_write_ps(ps);
}
