/* @k10d toggle_status_flags_with_delays @ 0x000ef0cc
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Sets and clears specific bits in multiple status registers based on conditions in
 *   DAT_0003c003-0003c005, with timed delays between phases.
 * summary:
 *   The function first calls configure_timer_channels and clears bit 6 of DAT_00000405. It
 *   then calls write_masked_field_and_call_two_routines and write_nibble_to_ram_region,
 *   followed by a 100-unit delay via busy_wait_on_mode_flag. It sets bits in DAT_00000004,
 *   DAT_00000001, and bRam00000000 based on the state of bits in DAT_0003c003,
 *   DAT_0003c004, and DAT_00000005. After a 500-unit delay, it clears the same bits it just
 *   set, followed by a 120-unit delay. The pattern suggests a pulse or handshake sequence
 *   on status/control flags.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void toggle_status_flags_with_delays(void)

{
  byte bVar1;
  
  configure_timer_channels();
  bVar1 = IO8(0x405);
  IO8(0x405) = bVar1 & 0xbf;
  write_masked_field_and_call_two_routines(7,IO8(0x3c008) | 4);
  busy_wait_on_mode_flag(100);
  write_nibble_to_ram_region(0x14);
  clear_low_nibble_and_write();
  if ((IO8(0x3c003) & 0x10) == 0) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 | 0x10;
  }
  if ((IO8(0x3c003) & 0x20) != 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 1;
  }
  if ((IO8(0x3c003) & 0x40) == 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 2;
  }
  if ((IO8(0x3c003) & 0x80) != 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 8;
  }
  if ((IO8(0x3c004) & 0x10) == 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x10;
  }
  if ((IO8(0x3c004) & 0x20) != 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x40;
  }
  if ((IO8(0x3c004) & 0x40) == 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x80;
  }
  bVar1 = IO8(0x5);
  if ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 0x80;
  }
  busy_wait_on_mode_flag(500);
  if ((IO8(0x3c003) & 0x10) == 0) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0xef;
  }
  if ((IO8(0x3c003) & 0x20) != 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfe;
  }
  if ((IO8(0x3c003) & 0x40) == 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfd;
  }
  if ((IO8(0x3c003) & 0x80) != 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xf7;
  }
  if ((IO8(0x3c004) & 0x10) == 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xef;
  }
  if ((IO8(0x3c004) & 0x20) != 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xbf;
  }
  if ((IO8(0x3c004) & 0x40) == 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0x7f;
  }
  bVar1 = IO8(0x5);
  if ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0x7f;
  }
  busy_wait_on_mode_flag(0x78);
  return;
}
