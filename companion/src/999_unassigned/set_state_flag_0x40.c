/* @k10d set_state_flag_0x40 @ 0x000f4e16
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Sets bit 0x40 in two state variables based on multiple conditional checks of other
 *   state variables.
 * summary:
 *   The function reads two values from FUN_000f5090 and compute_and_dispatch_value. It then
 *   performs a series of checks on various DAT_0003cxxx globals. Depending on the state, it
 *   sets bit 0x40 in DAT_0003c4bd and/or DAT_0003c4b1. It conditionally calls
 *   decode_two_nibble_indices, set_flags_and_call_handler, compute_and_emit_indexed_values,
 *   or compute_indexed_lookup_or with the retrieved values.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void set_state_flag_0x40(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  uVar1 = FUN_000f5090();
  uVar2 = compute_and_dispatch_value();
  if (((((IO8(0x3c393) & 0x10) == 0) && ((IO8(0x3c1eb) & 2) == 0)) && ((IO8(0x3c4d4) & 0x40) == 0))
     && (((IO8(0x3c000) & 0x80) == 0 && ((IO8(0x3c4de) & 0x20) == 0)))) {
    decode_two_nibble_indices(uVar1);
  }
  if (((IO8(0x3c440) == '\b') || (IO8(0x3c440) == '\x11')) || ((IO8(0x3c4d4) & 0x40) != 0)) {
    if ((IO8(0x3c4d4) & 0x40) == 0) {
      if ((IO8(0x3c4de) & 0x20) == 0) {
        if (IO8(0x3c48a) != '@') {
          IO8(0x3c4bd) = IO8(0x3c4bd) | 0x40;
        }
        if (IO8(0x3c48d) != '\0') {
          IO8(0x3c4b1) = IO8(0x3c4b1) | 0x40;
        }
        if (((IO8(0x3c393) & 0x10) == 0) && ((IO8(0x3c000) & 0x80) == 0)) {
          IO8(0x3c4bd) = IO8(0x3c4bd) | 0x40;
          set_flags_and_call_handler(uVar1,0);
        }
      }
      else if (IO8(0x3c48d) != '\0') {
        IO8(0x3c4b1) = IO8(0x3c4b1) | 0x40;
      }
    }
  }
  else if ((IO8(0x3c4d0) & 0x20) == 0) {
    if ((IO8(0x3c4de) & 0x20) == 0) {
      if ((IO8(0x3c000) & 0x80) == 0) {
        IO8(0x3c4bd) = IO8(0x3c4bd) | 0x40;
        set_flags_and_call_handler(uVar1,0);
      }
      else if ((IO8(0x3c440) == '\0') && ((IO8(0x3c3bd) == '\x01' || (IO8(0x3c3bd) == '\x02')))) {
        IO8(0x3c4bd) = IO8(0x3c4bd) | 0x40;
        set_flags_and_call_handler(uVar1,0);
        if (IO8(0x3c48d) != '\0') {
          IO8(0x3c4b1) = IO8(0x3c4b1) | 0x40;
        }
      }
      else if ((IO8(0x3c440) == '\x03') && ((IO8(0x3c3c0) == '\x01' || (IO8(0x3c3c0) == '\x02')))) {
        IO8(0x3c4bd) = IO8(0x3c4bd) | 0x40;
        set_flags_and_call_handler(uVar1,0);
        if (IO8(0x3c48d) != '\0') {
          IO8(0x3c4b1) = IO8(0x3c4b1) | 0x40;
        }
      }
      else if ((IO8(0x3c440) == '\x02') && ((IO8(0x3c3bf) == '\x01' || (IO8(0x3c3bf) == '\x02')))) {
        IO8(0x3c4bd) = IO8(0x3c4bd) | 0x40;
        set_flags_and_call_handler(uVar1,0);
        if (IO8(0x3c48d) != '\0') {
          IO8(0x3c4b1) = IO8(0x3c4b1) | 0x40;
        }
      }
      else if (IO8(0x3c48a) == '@') {
        if ((IO8(0x3c48d) != '\0') &&
           (IO8(0x3c4b1) = IO8(0x3c4b1) | 0x40, (IO8(0x3f326) & 0x80) != 0)) {
          set_flags_and_call_handler(uVar2,1);
        }
      }
      else {
        IO8(0x3c4bd) = IO8(0x3c4bd) | 0x40;
        set_flags_and_call_handler(uVar1,0);
        if (IO8(0x3c48d) != '\0') {
          IO8(0x3c4b1) = IO8(0x3c4b1) | 0x40;
        }
      }
    }
    else if ((((IO8(0x3c4de) & 0x40) == 0) && (IO8(0x3c48d) != '\0')) &&
            (IO8(0x3c4b1) = IO8(0x3c4b1) | 0x40, (IO8(0x3f326) & 0x80) != 0)) {
      set_flags_and_call_handler(uVar2,1);
    }
  }
  else {
    if (IO8(0x3c48a) != '@') {
      IO8(0x3c4bd) = IO8(0x3c4bd) | 0x40;
    }
    if (IO8(0x3c48d) != '\0') {
      IO8(0x3c4b1) = IO8(0x3c4b1) | 0x40;
    }
    if (IO8(0x3c44a) == '\x01') {
      compute_and_emit_indexed_values(uVar1);
    }
    else if (IO8(0x3c44a) == '\x02') {
      compute_indexed_lookup_or(uVar1);
    }
  }
  return;
}
