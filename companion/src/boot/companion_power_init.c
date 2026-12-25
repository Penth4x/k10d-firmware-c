/* companion_power_init.c - Consolidated from 3 single-function .c files.
 * VA range: 0x0e5b80..0x0e5c48. Power/state initialization.
 * @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Consolidated W3-S7. */

#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

void companion_init(void);
void companion_init_sub(void);
void companion_init_settings(void);
void companion_init_tables(void);
void companion_copy_flash_table(void);
void companion_return_immediately(void);
void companion_check_power_state(void);
void companion_init_flags(void);

/* @k10d companion_empty_000e5b80 @ 0x000e5b80
 * Empty in stock (a lone ret).
 * Recovered from stock: Ghidra folded this entry into the preceding function and emitted no C.
 * @end */
void __attribute__((noinline, noipa)) companion_return_immediately(void)
{
}

/* @k10d companion_check_power_state_000e5b82 @ 0x000e5b82
 * Start-up power/state checks.
 * Recovered from stock: Ghidra folded this entry into the preceding function and emitted no C.
 * @end */
void __attribute__((noinline, noipa)) companion_check_power_state(void)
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

/* @k10d companion_init_flags_000e5c48 @ 0x000e5c48
 * Start-up flag initialisation.
 * Recovered from stock: Ghidra folded this entry into the preceding function and emitted no C.
 * @end */
void __attribute__((noinline, noipa)) companion_init_flags(void)
{
  BITS8(0x3c030).b2 = 1;
  IO16(0x3c1f0) = 0x50;
  IO16(0x3c1f2) = 0xc8;
  companion_init_tables();
  BITS8(0x3c32c).b1 = 0;
  BITS8(0x3c066).b4 = 0;
  BITS8(0x3c066).b5 = 0;
  if (BITS8(0x3c003).b4) {
    BITS8(0x3c066).b7 = 1;
  }
  else {
    BITS8(0x3c066).b7 = 0;
  }
  if (BITS8(0x3c000).b6) {
    BITS8(0x3c067).b3 = 1;
  }
  else {
    BITS8(0x3c067).b3 = 0;
  }
  IO8(0x3c082) = IO8(0x3c3ab);
  if (BITS8(0x3c02f).b0) {
    BITS8(0x3c067).b5 = 1;
  }
  else {
    BITS8(0x3c067).b5 = 0;
  }
  BITS8(0x3c038).b6 = 0;
  BITS8(0x3c07e).b4 = 0;
}
