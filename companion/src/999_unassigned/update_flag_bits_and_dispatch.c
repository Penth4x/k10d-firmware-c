/* @k10d update_flag_bits_and_dispatch @ 0x000cad34
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Clears specific bits in multiple flag bytes and conditionally calls a series of state
 *   handlers based on bit conditions.
 * summary:
 *   The function clears specific bits in several DAT globals if DAT_0003c022 is low. It
 *   then branches on DAT_0003c02f and DAT_0003c4d0 to execute different sequences of
 *   callees. It performs complex bit-manipulation on DAT_0003c4d4 and DAT_0003c4db, and
 *   conditionally calls update_state_flags_000c6dd0 or FUN_000c7526. The specific subsystem
 *   is not identifiable from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_flag_bits_and_dispatch(void)

{
  byte bVar1;
  
  if ((IO8(0x3c022) & 1) == 0) {
    IO8(0x3c58b) = IO8(0x3c58b) & 0xfe;
    IO8(0x3c4d0) = IO8(0x3c4d0) & 0x7f;
    IO8(0x3c4d2) = IO8(0x3c4d2) & 0x6f;
    IO8(0x3c041) = 0;
    IO8(0x3c580) = IO8(0x3c580) & 0x3f;
    IO8(0x3c581) = IO8(0x3c581) & 0xf3;
    IO8(0x3c4a6) = 0;
    IO8(0x3c4db) = IO8(0x3c4db) & 0x7d;
  }
  compute_flagged_offset_values();
  if ((IO8(0x3c02f) & 1) == 0) {
    update_status_flag_bits_000cb4c6();
    if ((IO8(0x3c4d0) & 1) == 0) {
      IO8(0x3c070) = IO8(0x3c043);
      IO8(0x3c071) = -IO8(0x3c044);
      if ((IO8(0x3c393) & 0x10) == 0) {
        IO8(0x3c498) = IO8(0x3c043);
        IO8(0x3c499) = -IO8(0x3c044);
        if (((signed char)(signed char)IO8(0x3c043) < -32) || (' ' < IO8(0x3c043))) {
          IO8(0x3c498) = '\0';
        }
        if (((signed char)(signed char)IO8(0x3c499) < -32) || (' ' < IO8(0x3c499))) {
          IO8(0x3c499) = '\0';
        }
      }
      else {
        IO8(0x3c498) = '\0';
        IO8(0x3c499) = '\0';
      }
      clamp_two_byte_counters();
      if (((IO8(0x3c394) & 0xf) >> 2 == 1) || ((IO8(0x3c394) & 0xf) >> 2 == 2)) {
        update_status_flags_000f41ac();
        if ((IO8(0x3c4d6) & 8) == 0) {
          if (((IO8(0x3c393) & 0x10) == 0) && ((IO8(0x3c391) & 0x20) == 0)) {
            update_state_flags_000c6dd0();
          }
        }
        else {
          FUN_000c7526();
        }
        IO8(0x3c4a4) = 1;
      }
      else {
        if ((IO8(0x3c4d3) & 8) == 0) {
          IO8(0x3c4a4) = IO8(0x3c3bb);
        }
        update_flag_based_on_state_000c72ac();
        toggle_bit7_and_count();
        bVar1 = IO8(0x3c4d4) & 0x9f;
        IO8(0x3c4d4) = bVar1;
        if (((((IO8(0x3c129) & 1) != 0) && ((IO8(0x3c127) & 1) == 0)) &&
            (IO8(0x3c4d4) = bVar1 | 0x20, IO8(0x3c3b5) == '\0')) && ((IO8(0x3c4dd) & 1) == 0)) {
          IO8(0x3c4d4) = bVar1 | 0x60;
        }
        if ((IO8(0x3c4d4) & 0x40) == 0) {
          process_key_event_flags();
          update_status_flags_000f41ac();
          if ((IO8(0x3c393) & 0x10) == 0) {
            dispatch_state_transition_000c762a();
            dispatch_state_transition_000c78d2();
            update_status_flag_bits_000c7240();
            update_state_flags_000c70da();
          }
        }
        else {
          update_status_flags_000f41ac();
          if ((IO8(0x3c393) & 0x10) == 0) {
            update_status_flag_bits_000c7240();
          }
          IO8(0x3c4d1) = IO8(0x3c4d1) & 0x83;
          IO8(0x3c4d0) = IO8(0x3c4d0) & 0xf7;
          IO8(0x3c4d2) = IO8(0x3c4d2) & 0xef;
        }
        if ((IO8(0x3c030) & 1) != 0) {
          IO8(0x3c4d0) = IO8(0x3c4d0) & 0x7f;
        }
        if (((IO8(0x3c035) & 0x10) != 0) && ((IO8(0x3c4db) & 0x20) == 0)) {
          IO8(0x3c4db) = IO8(0x3c4db) & 0xfd;
          IO8(0x3c4a6) = 0;
        }
        if ((((((((IO8(0x3c030) & 1) == 0) || ((IO8(0x3c030) & 2) == 0)) ||
               (((IO8(0x3c035) & 0x10) == 0 ||
                ((((IO8(0x3c036) & 0x80) == 0 || ((IO8(0x3c000) & 0x80) == 0)) ||
                 ((IO8(0x3c037) & 1) == 0)))))) ||
              (((IO8(0x3c030) & 8) == 0 || ((IO8(0x3c000) & 4) == 0)))) ||
             (((IO8(0x3c000) & 0x10) == 0 ||
              ((((IO8(0x3c035) & 0x80) == 0 || ((IO8(0x3c000) & 0x20) == 0)) ||
               (((IO8(0x3c000) & 0x10) == 0 ||
                ((((IO8(0x3c037) & 0x40) == 0 || ((IO8(0x3c038) & 0x80) != 0)) ||
                 ((IO8(0x3c4df) & 2) != 0)))))))))) ||
            (((IO8(0x3c4df) & 4) != 0 || (bVar1 = IO8(0x3c4db), IO8(0x3c440) != IO8(0x3c441))))) &&
           (bVar1 = IO8(0x3c4db) & 0x7f, (IO8(0x3c4db) & 0x20) != 0)) {
          IO8(0x3c4a6) = 0;
          bVar1 = IO8(0x3c4db) & 0x7d;
        }
        IO8(0x3c4db) = bVar1;
        if ((IO8(0x3c000) & 2) == 0) {
          IO8(0x3c4db) = IO8(0x3c4db) & 0x7f;
        }
        if ((IO8(0x3c4d6) & 8) == 0) {
          if (((IO8(0x3c393) & 0x10) == 0) && ((IO8(0x3c391) & 0x20) == 0)) {
            update_state_flags_000c6dd0();
          }
        }
        else {
          FUN_000c7526();
        }
        update_flag_bit_from_state_000c7488();
      }
    }
    else {
      update_status_flags_000f41ac();
    }
  }
  else {
    update_status_flags_000f41ac();
  }
  return;
}
