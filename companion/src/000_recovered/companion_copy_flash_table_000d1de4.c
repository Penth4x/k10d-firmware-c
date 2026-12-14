/* @k10d companion_copy_flash_table_000d1de4 @ 0x000d1de4
 * Copies the 0xc0-byte table at flash 0xffa00 to RAM 0x3f400, halfword by halfword.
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
void companion_copy_flash_table_000d1de4(void)
{
  int i;
  for (i = 0; i < 0xc0 / 2; i++) {
    ((volatile unsigned short *)0x3f400)[i] = ((const volatile unsigned short *)0xffa00)[i];
  }
}
