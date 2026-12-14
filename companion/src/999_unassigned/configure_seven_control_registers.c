/* @k10d configure_seven_control_registers @ 0x000d80a0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets specific bit fields in a series of control registers and calls associated handler
 *   functions for each.
 * summary:
 *   The function modifies bits in DAT_00000004 and DAT_0000000b, then iterates through
 *   seven distinct configurations. For each, it sets a unique 2-bit value in DAT_00000004,
 *   copies data from DAT_00000082/88 to a corresponding location in the 0x3c640-0x3c65e
 *   range, and calls a specific handler function (e.g.,
 *   wait_and_set_status_flags_000d82ce). It also calls busy_wait_on_mode_flag with
 *   arguments 0x75 and 0x46, and waits for bit 3 of DAT_00000004 to clear.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void configure_seven_control_registers(void)

{
  byte bVar1;
  
  bVar1 = IO8(0xb);
  IO8(0xb) = bVar1 | 1;
  bVar1 = IO8(0xb);
  IO8(0xb) = bVar1 & 0xfd;
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f | 0x30;
  initialize_three_byte_state();
  bVar1 = IO8(0x13e);
  IO8(0x13e) = bVar1 | 0x80;
  bVar1 = IO8(0x13e);
  IO8(0x13e) = bVar1 | 0x40;
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 | 0x40;
  busy_wait_on_mode_flag(0x75);
  bVar1 = IO8(0x4);
  while ((bVar1 & 8) != 0) {
    bVar1 = IO8(0x4);
  }
  wait_and_toggle_status_flags();
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f | 0x10;
  IO16(0x3c64c) = IO16(0x82);
  IO16(0x3c64e) = IO16(0x88);
  wait_and_set_status_flags_000d82ce();
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f;
  IO16(0x3c644) = IO16(0x82);
  IO16(0x3c646) = IO16(0x88);
  wait_and_set_status_flags_000d826e();
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f | 0x20;
  IO16(0x3c640) = IO16(0x82);
  IO16(0x3c642) = IO16(0x88);
  wait_and_set_status_flags_000d832e();
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f | 0x60;
  IO16(0x3c648) = IO16(0x82);
  IO16(0x3c64a) = IO16(0x88);
  wait_and_set_status_flags_000d84ae();
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f | 0x40;
  IO16(0x3c658) = IO16(0x82);
  IO16(0x3c65a) = IO16(0x88);
  wait_and_set_status_flags_000d83ee();
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f | 0x50;
  IO16(0x3c650) = IO16(0x82);
  IO16(0x3c652) = IO16(0x88);
  wait_and_set_status_flags_000d844e();
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f | 0x70;
  IO16(0x3c654) = IO16(0x82);
  IO16(0x3c656) = IO16(0x88);
  IO16(0x13a) = 0x10;
  IO16(0x13c) = 6;
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f | 0x70;
  busy_wait_on_mode_flag(0x46);
  FUN_000d850e();
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f | 0x30;
  IO16(0x3c65c) = IO16(0x82);
  IO16(0x3c65e) = IO16(0x88);
  bVar1 = IO8(0xb);
  IO8(0xb) = bVar1 & 0xfe;
  bVar1 = IO8(0xb);
  IO8(0xb) = bVar1 & 0xfd;
  return;
}
