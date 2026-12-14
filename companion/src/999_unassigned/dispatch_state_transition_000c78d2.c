/* @k10d dispatch_state_transition_000c78d2 @ 0x000c78d2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Routes execution to one of several handler functions based on a complex hierarchy of
 *   state flags and counters.
 * summary:
 *   The function reads a primary state value from DAT_0003c499 and a secondary counter from
 *   DAT_0003c440. It uses a nested decision tree involving multiple flag bytes
 *   (DAT_0003c000, DAT_0003c035, DAT_0003c4df) to select one of eight callee functions. The
 *   specific handler chosen depends on the combination of the counter value and various
 *   sub-state indicators.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void dispatch_state_transition_000c78d2(void)

{
  int iVar1;
  
  if (IO8(0x3c499) != '\0') {
    iVar1 = call_d9ac0_with_fixed_args((int)IO8(0x3c499));
    if ((IO8(0x3c4df) & 0x20) == 0) {
      if ((IO8(0x3c000) & 0x80) != 0) {
        if (IO8(0x3c440) == 0) {
          if (IO8(0x3c3bd) == '\x01') {
            if ((IO8(0x3c035) & 0x10) != 0) {
              adjust_clamped_counter(-iVar1);
            }
          }
          else if ((IO8(0x3c3bd) == '\x02') && ((IO8(0x3c035) & 0x10) != 0)) {
            dispatch_on_flag_zero_000c8252();
          }
        }
        else if (IO8(0x3c440) == 5) {
          if (IO8(0x3c3bd) == '\x04') {
            dispatch_state_update(__frv_reg_unset(4));
          }
        }
        else if (IO8(0x3c440) == 4) {
          if (IO8(0x3c3bd) == '\0') {
            FUN_000c7eea(__frv_reg_unset(4));
          }
        }
        else if (IO8(0x3c440) == 3) {
          if (IO8(0x3c3c0) != '\0') {
            if (IO8(0x3c3c0) == '\x01') {
              if ((IO8(0x3c035) & 0x10) != 0) {
                dispatch_on_flag_zero_000c8252();
              }
            }
            else if (IO8(0x3c3c0) == '\x02') {
              if ((IO8(0x3c035) & 0x10) != 0) {
                dispatch_state_update(__frv_reg_unset(4));
              }
            }
            else if (IO8(0x3c3c0) == '\x03') {
              if ((IO8(0x3c035) & 0x10) != 0) {
                clear_flags_and_dispatch();
              }
            }
            else if (IO8(0x3c3c0) == '\x04') {
              if ((IO8(0x3c035) & 0x10) != 0) {
                dispatch_state_update(__frv_reg_unset(4));
              }
            }
            else {
              dispatch_state_update(__frv_reg_unset(4));
            }
          }
        }
        else if (IO8(0x3c440) == 2) {
          if (IO8(0x3c3bf) == '\0') {
            if ((IO8(0x3c035) & 0x10) != 0) {
              FUN_000c7eea(__frv_reg_unset(4));
            }
          }
          else if (IO8(0x3c3bf) == '\x02') {
            if ((IO8(0x3c035) & 0x10) != 0) {
              dispatch_on_flag_zero_000c8252();
            }
          }
          else if (IO8(0x3c3bf) == '\x01') {
            if ((IO8(0x3c035) & 0x10) != 0) {
              FUN_000c7eea(__frv_reg_unset(4));
            }
          }
          else if (IO8(0x3c3bf) == '\x04') {
            if ((IO8(0x3c035) & 0x10) != 0) {
              clear_flags_and_dispatch();
            }
          }
          else if (IO8(0x3c3bf) == '\x03') {
            if ((IO8(0x3c035) & 0x10) != 0) {
              FUN_000c7eea(__frv_reg_unset(4));
            }
          }
          else {
            FUN_000c7eea(__frv_reg_unset(4));
          }
        }
        else if ((IO8(0x3c440) < 9) || (0x10 < IO8(0x3c440))) {
          if (IO8(0x3c440) == 8) {
            if (((IO8(0x3c035) & 0x10) != 0) || ((IO8(0x3c4db) & 0x20) != 0)) {
              if ((IO8(0x3c4de) & 1) == 0) {
                if ((IO8(0x3c4df) & 8) == 0) {
                  FUN_000c7eea(__frv_reg_unset(4));
                }
                else {
                  FUN_000c7eea(__frv_reg_unset(4));
                }
              }
              else if ((IO8(0x3c036) & 0x80) != 0) {
                FUN_000c7eea(__frv_reg_unset(4));
              }
            }
          }
          else if (IO8(0x3c440) != 0x11) {
            if (IO8(0x3c440) == 7) {
              if (((IO8(0x3c035) & 0x10) != 0) || ((IO8(0x3c4db) & 0x20) != 0)) {
                FUN_000c7eea(__frv_reg_unset(4));
              }
            }
            else if (IO8(0x3c440) == 6) {
              if (IO8(0x3c3be) == '\x02') {
                if ((IO8(0x3c035) & 0x10) != 0) {
                  adjust_clamped_counter(-iVar1);
                }
              }
              else if ((IO8(0x3c035) & 0x10) != 0) {
                dispatch_on_flag_zero_000c830a();
              }
            }
          }
        }
        else if ((IO8(0x3c3bf) == '\x04') && ((IO8(0x3c035) & 0x10) != 0)) {
          clear_flags_and_dispatch();
        }
      }
    }
    else if (IO8(0x3c44a) != '\0') {
      FUN_000c841e(__frv_reg_unset(4));
    }
  }
  return;
}
