/* @k10d process_pending_state_flags @ 0x000e3512
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Checks and clears bits in DAT_0003c333 and DAT_0003c41d to trigger corresponding
 *   handler functions.
 * summary:
 *   The function acts as a dispatcher for state changes, testing specific bits in
 *   DAT_0003c333 (bits 3, 4, 5) and DAT_0003c41d (bits 0, 5). When a bit is set, it clears
 *   the bit and calls a specific handler (e.g., FUN_000d6144,
 *   write_two_bit_field_to_dat_0003c008). It also updates status flags in DAT_0003c038 and
 *   DAT_0003c086 based on the value of DAT_0003c3ee and calls several other functions
 *   (branch_on_state_byte, update_value_if_flags_set, update_bit1_of_0x3c00a)
 *   unconditionally at the end.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void process_pending_state_flags(void)

{
  byte bVar1;
  
  if ((IO8(0x3c333) & 8) != 0) {
    IO8(0x3c333) = IO8(0x3c333) & 0xf7;
    FUN_000d6144();
    if (IO8(0x3c3ed) == '\x01') {
      IO8(0x3c3ed) = '\0';
      if ((IO8(0x3c023) & 1) == 0) {
        check_and_set_flag_bit2_000e3bd0();
        IO8(0x3c041) = 0;
      }
      IO8(0x3c41d) = IO8(0x3c41d) & 0xdf;
    }
  }
  if ((IO8(0x3c333) & 0x10) != 0) {
    IO8(0x3c333) = IO8(0x3c333) & 0xef;
    FUN_000d614e();
  }
  if ((IO8(0x3c333) & 0x20) != 0) {
    IO8(0x3c333) = IO8(0x3c333) & 0xdf;
    FUN_000d6158();
  }
  if ((IO8(0x3c41d) & 1) == 0) {
    IO8(0x3c038) = IO8(0x3c038) & 0xe7;
    IO8(0x3c086) = IO8(0x3c086) & 0xfe;
  }
  else {
    if (IO8(0x3c3ee) == 3) {
      IO8(0x3c038) = IO8(0x3c038) | 8;
      clear_bit7_of_dat_00000006();
      bVar1 = IO8(0x6);
      IO8(0x6) = bVar1 & 0xbf;
    }
    else {
      IO8(0x3c038) = IO8(0x3c038) & 0xf7;
      update_bit7_from_dat_0003c00f();
      bVar1 = IO8(0x6);
      IO8(0x6) = bVar1 | 0x40;
    }
    if ((IO8(0x3c3ee) < 10) || (0x15 < IO8(0x3c3ee))) {
      IO8(0x3c038) = IO8(0x3c038) & 0xef;
    }
    else {
      IO8(0x3c038) = IO8(0x3c038) | 0x10;
    }
    if (IO8(0x3c3ee) == 2) {
      IO8(0x3c086) = IO8(0x3c086) | 1;
      IO8(0x3c00a) = IO8(0x3c00a) | 2;
      write_byte_to_ram_and_call_two_routines(9,IO8(0x3c00a));
    }
    else {
      IO8(0x3c086) = IO8(0x3c086) & 0xfe;
      IO8(0x3c00a) = IO8(0x3c00a) & 0xfd;
      write_byte_to_ram_and_call_two_routines(9,IO8(0x3c00a));
    }
  }
  if ((IO8(0x3c41d) & 0x20) != 0) {
    if (IO8(0x3c3ed) == '\x02') {
      write_two_bit_field_to_dat_0003c008(2);
    }
    else {
      IO8(0x3c41d) = IO8(0x3c41d) & 0xdf;
      write_two_bit_field_to_dat_0003c008(0);
    }
  }
  branch_on_state_byte();
  update_value_if_flags_set();
  if ((IO8(0x3c038) & 0x10) == 0) {
    if ((IO8(0x3c023) & 1) == 0) {
      handle_15bit_event_code(*(undefined2 *)(((uint8_t *)&DAT_000fc5e0) + (uint)IO8(0x3c467) * 2));
    }
  }
  else {
    process_flag_0x10_event();
  }
  update_bit1_of_0x3c00a();
  return;
}
