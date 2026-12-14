/* @k10d update_camera_state_flags @ 0x000cab36
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates multiple state flag bytes based on current mode and status conditions.
 * summary:
 *   The function reads several global state variables (DAT_0003c030, DAT_0003c066,
 *   DAT_0003c392, etc.) and conditionally clears or sets specific bits in DAT_0003c410,
 *   DAT_0003c330, DAT_0003c4d6, and DAT_0003c4db. It branches on the value of DAT_0003c392
 *   (likely a mode indicator) to determine which flags to modify. It calls several helper
 *   functions (clear_flag_bits_if_condition_met_000cb528, update_flag_bits_and_dispatch,
 *   reset_state_and_call_helpers, etc.) to perform side effects or further state updates
 *   depending on the flag states.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_camera_state_flags(void)

{
  clear_flag_bits_if_condition_met_000cb528();
  if (((IO8(0x3c030) & 4) == 0) || ((IO8(0x3c066) & 1) != 0)) {
    if (((IO8(0x3c066) & 0x10) == 0) || ((IO8(0x3c066) & 1) != 0)) {
      if (((IO8(0x3c4d6) & 2) == 0) && ((IO8(0x3c036) & 0x1f) >> 1 == 9)) {
        IO8(0x3c410) = IO8(0x3c410) & 0xfe;
      }
      if (((IO8(0x3c392) != '\x02') && (IO8(0x3c392) != '\x03')) || ((IO8(0x3c000) & 8) == 0)) {
        IO8(0x3c330) = IO8(0x3c330) & 0xcf;
      }
      if ((IO8(0x3c392) == '\x01') || (IO8(0x3c392) == '\x04')) {
        IO8(0x3c410) = IO8(0x3c410) & 0xfe;
      }
      else {
        if (IO8(0x3c392) == '\x02') {
          IO8(0x3c410) = IO8(0x3c410) & 0xfe;
        }
        IO8(0x3c4d6) = IO8(0x3c4d6) & 0xfe;
        if ((((IO8(0x3c41a) == '\0') && (IO8(0x3c41b) == '\0')) &&
            (((IO8(0x3c41c) & 3) == 0 &&
             ((((IO8(0x3c412) == '\0' && (IO8(0x3c413) == '\0')) && (IO8(0x3c414) == '\0')) &&
              ((IO8(0x3c415) == '\0' && (IO8(0x3c416) == '\0')))))))) &&
           ((IO8(0x3c417) == '\0' && ((IO8(0x3c418) == '\0' && ((IO8(0x3c419) & 3) == 0)))))) {
          update_flag_bits_and_dispatch();
          process_pending_event_flags_000f35d6();
        }
        else {
          IO8(0x3c4d6) = IO8(0x3c4d6) | 1;
          reset_state_and_call_helpers();
          process_pending_event_flags_000f35d6();
          update_state_variables_on_mode_change();
        }
        if ((((IO8(0x3c440) != IO8(0x3c441)) || (IO8(0x3c447) != IO8(0x3c448))) ||
            (IO8(0x3c472) != IO8(0x3c471))) ||
           ((IO16(0x3c49c) != IO16(0x3c126) || (IO8(0x3c390) == '\x04')))) {
          IO8(0x3c041) = 0;
        }
        if ((IO8(0x3c4d6) & 2) == 0) {
          reset_status_flags();
        }
        else {
          reset_status_flags_and_call_initializers();
        }
        update_status_flag_bits_000c737c();
        if ((((IO8(0x3c4db) & 0x40) != 0) && ((IO8(0x3c394) & 0x10) == 0)) &&
           (IO8(0x3c3cf) == '\x02')) {
          if ((IO8(0x3c46d) == '\x05') || (IO8(0x3c46d) == '\x06')) {
            IO8(0x3c4db) = IO8(0x3c4db) | 0x80;
          }
          else {
            IO8(0x3c4db) = IO8(0x3c4db) & 0x7f;
          }
        }
        copy_and_update_flag_bytes();
      }
    }
    else {
      clear_and_mask_state_flags();
    }
  }
  else {
    reset_state_flags_and_call_initializers_000f3220();
  }
  return;
}
