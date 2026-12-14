/* @k10d FUN_000d9e2c @ 0x000d9e2c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000d9e2c(void)

{
  IO8(0x3c589) = IO8(0x3c589) & 0xfe;
  IO8(0x3c588) = IO8(0x3c588) & 0xf7;
  FUN_000da752();
  if ((IO8(0x3c193) & 1) == 0) {
    IO8(0x3c18d) = 0;
    IO8(0x3c18e) = 0;
    IO8(0x3c18f) = 0;
    IO8(0x3c190) = 0;
    IO8(0x3c191) = 0;
    IO8(0x420) = 0;
    write_nibble_to_ram_region(4);
    if ((IO8(0x3c004) & 2) == 0) {
      IO16(0x3c57a) = 0;
    }
    else {
      wait_for_flag_and_set_bits();
    }
  }
  else {
    busy_wait_on_mode_flag(0x1b2);
    reset_and_update_status_flags();
  }
  set_flag_bits_and_clear_counters();
  return;
}
