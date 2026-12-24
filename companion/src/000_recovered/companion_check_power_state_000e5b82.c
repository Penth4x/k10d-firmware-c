/* @k10d companion_check_power_state_000e5b82 @ 0x000e5b82
 * Start-up power/state checks.
 * Recovered from stock: Ghidra folded this entry into the preceding function and emitted no C.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void companion_init_000e3c88(void);
void companion_init_sub_000e3d52(void);
void companion_init_settings_000e3d74(void);
void companion_init_tables_000c5852(void);
void companion_copy_flash_table_000d1de4(void);
void companion_empty_000e5b80(void);
void companion_check_power_state_000e5b82(void);
void companion_init_flags_000e5c48(void);
void companion_check_power_state_000e5b82(void)
{
  if ((IO8(0x3c030) & 7) == 0 &&
      (IO8(0x3c000) & 4) == 4 &&
      (IO8(0x3c037) & 0x30) == 0x10) {
    if (!(IO8(0x3c000) & 0x01)) {
      if ((IO8(0x3c000) & 0x80) == 0x80) {
        IO8(0x3c3b5) = 1;
      }
      else {
        BITS8(0x3f3e1).b7 = 1;
      }
    }
    else if ((IO8(0x3c000) & 0x80) == 0) {
      BITS8(0x3f326).b0 = 1;
    }
  }
  lens_update_state_machine_flags();
  if (BITS8(0x3c127).b5) {
    if (lens_read_bytes_if_enabled(0xef, (uint8_t *)0x3c13c, 1) == 0) {
      BITS8(0x3f326).b0 = 1;
    }
  }
  else if (BITS8(0x3c127).b7) {
    if (dispatch_key_event(0xef, 0x3c13c) == 0 && IO8(0x3c13c) != 0) {
      BITS8(0x3f326).b0 = 1;
    }
  }
  lens_call_four_helpers();
}
