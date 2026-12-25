/* @k10d companion_copy_flash_table_000d1de4 @ 0x000d1de4
 * Copies the 0xc0-byte table at flash 0xffa00 to RAM 0x3f400, halfword by halfword.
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
void __attribute__((noinline, noipa)) companion_copy_flash_table(void)
{
  int i;
  for (i = 0; i < 0xc0 / 2; i++) {
    ((volatile unsigned short *)0x3f400)[i] = ((const volatile unsigned short *)0xffa00)[i];
  }
}
