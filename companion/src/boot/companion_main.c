/* @k10d companion_main @ 0x000e3c42
 * The companion main loop (called by the reset code). _companion_main_resume marks stock 0xe3c7c, where interrupt 49 restarts the loop with a fresh stack.
 * Recovered from stock: Ghidra folded this entry into the preceding function and emitted no C.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void companion_init(void);
void companion_init_sub(void);
void companion_init_settings(void);
void companion_init_tables(void);
void companion_copy_flash_table(void);
void companion_return_immediately(void);
void companion_check_power_state(void);
void companion_init_flags(void);
void companion_main(void)
{
  IO8(0x7004) = 1;
  companion_init();
  for (;;) {
    pa_write_3c01e();
    __asm("\tLDI:32\t#0x0003FFFC, R15");
    __EI();
    wait_for_state_flag_clear();
    if (pa_set_3c020_b5() == 1) {
      pa_write_3c01e();
      __asm("\tLDI:32\t#0x0003FFFC, R15");
      __EI();
      pa_set_3c020_b6();
    }
    __asm("\t.GLOBAL\t_companion_main_resume");
    __asm("_companion_main_resume:");
    pa_set_3c020_b7();
  }
}
