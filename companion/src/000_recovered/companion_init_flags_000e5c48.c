/* @k10d companion_init_flags_000e5c48 @ 0x000e5c48
 * Start-up flag initialisation.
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
void companion_init_flags_000e5c48(void)
{
  BITS8(0x3c030).b2 = 1;
  IO16(0x3c1f0) = 0x50;
  IO16(0x3c1f2) = 0xc8;
  companion_init_tables_000c5852();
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
