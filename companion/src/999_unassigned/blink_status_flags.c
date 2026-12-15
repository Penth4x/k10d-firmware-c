/* @k10d blink_status_flags @ 0x000ef260
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Sets and clears specific bits in global status variables with timed delays between
 *   states.
 * summary:
 *   The function initializes state via configure_timer_channels and
 *   write_masked_field_and_call_two_routines, then conditionally sets bits in DAT_00000001,
 *   DAT_00000004, and bRam00000000 based on flags in DAT_0003c003, DAT_0003c004, and
 *   DAT_00000005. It calls busy_wait_on_mode_flag with delay values (100, 500, 0x78) to
 *   create a timed sequence where the bits are set, held, and then cleared, suggesting a
 *   blinking or pulsing indicator behavior.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void blink_status_flags(void)

{
  byte bVar1;
  
  configure_timer_channels();
  BITS8(0x405).b6 = 0;
  write_masked_field_and_call_two_routines(7,IO8(0x3c008) | 4);
  busy_wait_on_mode_flag(100);
  write_nibble_to_ram_region(0x14);
  clear_low_nibble_and_write();
  if ((BITS8(0x3c003).b4 != 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c003).b5 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 1;
  }
  if ((BITS8(0x3c003).b6 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 2;
  }
  if ((BITS8(0x3c003).b7 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 8;
  }
  if ((BITS8(0x3c004).b4 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c004).b5 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x40;
  }
  if ((BITS8(0x3c004).b6 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x80;
  }
  bVar1 = IO8(0x5);
  if ((bVar1 & 0x40) != 0) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 0x80;
  }
  busy_wait_on_mode_flag(500);
  if ((BITS8(0x3c003).b4 != 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c003).b5 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfe;
  }
  if ((BITS8(0x3c003).b6 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfd;
  }
  if ((BITS8(0x3c003).b7 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xf7;
  }
  if ((BITS8(0x3c004).b4 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c004).b5 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xbf;
  }
  if ((BITS8(0x3c004).b6 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0x7f;
  }
  bVar1 = IO8(0x5);
  if ((bVar1 & 0x40) != 0) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0x7f;
  }
  busy_wait_on_mode_flag(0x78);
  return;
}
