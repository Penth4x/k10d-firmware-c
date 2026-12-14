/* @k10d companion_main @ 0x000e3c42
 * The companion main loop (called by the reset code). _companion_main_resume marks stock 0xe3c7c, where interrupt 49 restarts the loop with a fresh stack.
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
void companion_main(void)
{
  IO8(0x7004) = 1;
  companion_init_000e3c88();
  for (;;) {
    clear_dat_0003c01e();
    __asm("\tLDI:32\t#0x0003FFFC, R15");
    __EI();
    wait_for_state_flag_clear();
    if (FUN_000e4d52() == 1) {
      clear_dat_0003c01e();
      __asm("\tLDI:32\t#0x0003FFFC, R15");
      __EI();
      run_camera_state_loop_000e4eaa();
    }
    __asm("\t.GLOBAL\t_companion_main_resume");
    __asm("_companion_main_resume:");
    FUN_000e52be();
  }
}
