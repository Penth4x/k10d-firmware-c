/* companion_init.c - Consolidated from 3 single-function .c files.
 * VA range: 0x0e3c88..0x0e3d74. Boot initialization.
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

/* @k10d companion_init_000e3c88 @ 0x000e3c88
 * Start-up initialisation, called once by companion_main.
 * Recovered from stock: Ghidra folded this entry into the preceding function and emitted no C.
 * @end */
void __attribute__((noinline, noipa)) companion_init(void)
{
  BITS8(0x3c020).b0 = 1;
  pa_write_484_2();
  BITS8(0x40d).b0 = 0;
  cc_call_d5678_with_0x14();
  BITS8(0x3c021).b7 = 0;
  if (!(IO8(0xd) & 0x01)) {
    BITS8(0x3c021).b7 = 1;
  }
  initialize_global_state();
  cc_call_d5642_with_100();
  configure_gpio_port_bits();
  call_subroutine_with_arg_9();
  IO16(0x3f512) = 0;
  IO8(0x3f515) = 0;
  initialize_buffer_pair();
  if (BITS8(0x3c023).b6) {
    initialize_buffer_pair();
  }
  companion_init_sub();
  IO16(0xf6) = 0;
  poll_keypad_until_release();
  update_low_address_byte_state();
  configure_timer_channels();
  companion_return_immediately();
  companion_check_power_state();
  companion_init_flags();
  BITS8(0x3c00b).b3 = 1;
  write_byte_to_ram_and_call_two_routines(0xa, IO8(0x3c00b));
  cc_wait_for_mode_flag_and_toggle(0x32);
  pa_set_3c067_b1();
  pa_read_484();
  sm_reset_state_flags_and_call_initializers();
  BITS8(0x3c020).b0 = 0;
}

/* @k10d companion_init_sub_000e3d52 @ 0x000e3d52
 * Part of start-up: copies the flash table, sets the settings block defaults.
 * Recovered from stock: Ghidra folded this entry into the preceding function and emitted no C.
 * @end */
void __attribute__((noinline, noipa)) companion_init_sub(void)
{
  companion_copy_flash_table();
  companion_init_settings();
  BITS8(0x3f3e1).b7 = 0;
  BITS8(0x3f3f2).b1 = 0;
  IO16(0x3c398) = 0;
}

/* @k10d companion_init_settings_000e3d74 @ 0x000e3d74
 * Default ae_values for the settings block at 0x3f500.
 * Recovered from stock: Ghidra folded this entry into the preceding function and emitted no C.
 * @end */
void __attribute__((noinline, noipa)) companion_init_settings(void)
{
  IO8(0x3f500) = 0x38;
  IO8(0x3f501) = 0x32;
  IO8(0x3f502) = 0x60;
  IO8(0x3f503) = 0x28;
  IO8(0x3f504) = 0x29;
  IO8(0x3f505) = 0x8c;
  IO8(0x3f508) = 0xbb;
  IO8(0x3f509) = 0xcd;
  IO8(0x3f50a) = 0x84;
  IO8(0x3f50b) = 0xc4;
  IO8(0x3f50c) = 0x44;
  IO8(0x3f50d) = 0x3;
  IO8(0x3f50e) = 0x1f;
  IO16(0x3f512) = 0x0;
  IO8(0x3f514) = 0x0;
  IO8(0x3f515) = 0x0;
  IO8(0x3f516) = 0x4;
  IO8(0x3f517) = 0xb;
  IO8(0x3f518) = 0x1;
  IO8(0x3f51a) = 0x1;
  IO8(0x3f51b) = 0x64;
  IO8(0x3f51c) = 0x32;
  IO8(0x3f51d) = 0x32;
  IO8(0x3f51e) = 0x28;
  IO8(0x3f51f) = 0x1e;
}
