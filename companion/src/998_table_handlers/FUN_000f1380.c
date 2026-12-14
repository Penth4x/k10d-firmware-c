/* @k10d FUN_000f1380 @ 0x000f1380
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f1380(void)
{
  if ((IO8(0x3c33d) & 0x40) != 0) {
    if (IO8(0x3c8ab) == '\0') {
      initialize_512_entry_table();
    }
    else if (IO8(0x3c8ab) == '\x01') {
      run_sequenced_delayed_initialization();
    }
    else if (IO8(0x3c8ab) == '\x02') {
      FUN_000f25be();
    }
    else if (IO8(0x3c8ab) == '\x03') {
      run_timed_flag_toggle_sequence();
    }
    else if (IO8(0x3c8ab) == '\x04') {
      run_four_timed_actuation_loops();
    }
    IO8(0x3c33d) = IO8(0x3c33d) & 0xbf;
    call_d5afc_with_0xd6();
  }
  return;
}
