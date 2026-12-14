/* @k10d companion_init_000e3c88 @ 0x000e3c88
 * Start-up initialisation, called once by companion_main.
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
void companion_init_000e3c88(void)
{
  BITS8(0x3c020).b0 = 1;
  infinite_loop_000e7a46();
  BITS8(0x40d).b0 = 0;
  call_d5678_with_0x14();
  BITS8(0x3c021).b7 = 0;
  if (!(IO8(0xd) & 0x01)) {
    BITS8(0x3c021).b7 = 1;
  }
  initialize_global_state();
  call_d5642_with_100();
  configure_gpio_port_bits();
  call_subroutine_with_arg_9();
  IO16(0x3f512) = 0;
  IO8(0x3f515) = 0;
  initialize_buffer_pair();
  if (BITS8(0x3c023).b6) {
    initialize_buffer_pair();
  }
  companion_init_sub_000e3d52();
  IO16(0xf6) = 0;
  poll_keypad_until_release();
  update_low_address_byte_state();
  configure_timer_channels();
  companion_empty_000e5b80();
  companion_check_power_state_000e5b82();
  companion_init_flags_000e5c48();
  BITS8(0x3c00b).b3 = 1;
  write_byte_to_ram_and_call_two_routines(0xa, IO8(0x3c00b));
  FUN_000d5642(0x32);
  FUN_000e7c0a();
  dispatch_on_flag_bits_000e7846();
  reset_state_flags_and_call_initializers_000cd9de();
  BITS8(0x3c020).b0 = 0;
}
