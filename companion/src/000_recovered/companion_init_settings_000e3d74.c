/* @k10d companion_init_settings_000e3d74 @ 0x000e3d74
 * Default ae_values for the settings block at 0x3f500.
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
void companion_init_settings_000e3d74(void)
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
