/* @k10d companion_init_sub_000e3d52 @ 0x000e3d52
 * Part of start-up: copies the flash table, sets the settings block defaults.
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
void companion_init_sub_000e3d52(void)
{
  companion_copy_flash_table_000d1de4();
  companion_init_settings_000e3d74();
  BITS8(0x3f3e1).b7 = 0;
  BITS8(0x3f3f2).b1 = 0;
  IO16(0x3c398) = 0;
}
