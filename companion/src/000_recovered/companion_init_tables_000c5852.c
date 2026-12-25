/* @k10d companion_init_tables_000c5852 @ 0x000c5852
 * Default ae_values for the tables at 0x3c44e..0x3c578.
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
void companion_init_tables_000c5852(void)
{
  IO8(0x3c47d) = 0x7c;
  IO8(0x3c47e) = 0x7c;
  IO8(0x3c496) = 0x7c;
  IO8(0x3c47f) = 0x7c;
  IO8(0x3c578) = 0xa4;
  IO8(0x3c480) = 0x74;
  IO8(0x3c481) = 0x74;
  IO8(0x3c497) = 0x74;
  IO8(0x3c482) = 0x74;
  IO8(0x3c577) = 0x74;
  IO8(0x3c575) = 0x74;
  IO8(0x3c48a) = 0x40;
  IO8(0x3c48b) = 0x40;
  IO8(0x3c48c) = 0x40;
  IO8(0x3c44e) = 0x0;
  IO8(0x3c450) = 0x0;
  IO8(0x3c451) = 0x0;
  IO8(0x3c452) = 0x4;
  IO8(0x3c453) = 0x4;
  IO8(0x3c454) = 0x4;
  IO8(0x3c487) = 0x20;
  IO8(0x3c488) = 0x20;
  IO8(0x3c489) = 0x20;
  IO8(0x3c483) = 0x20;
  IO8(0x3c484) = 0x20;
  IO8(0x3c485) = 0x20;
  IO8(0x3c486) = 0x20;
  IO8(0x3c566) = 0x20;
  IO8(0x3c57f) = 0x20;
  IO8(0x3c467) = 0x6;
  IO8(0x3c468) = 0x6;
  IO16(0x3c4a0) = 0xc000;
  IO8(0x3c491) = 0x0;
  IO8(0x3c49e) = IO8(0x3f328);
  IO8(0x3c49f) = IO8(0x3f328);
  BITS8(0x3c410).b3 = 1;
  BITS8(0x3c410).b5 = 1;
  BITS8(0x3c410).b2 = 1;
  BITS8(0x3c410).b4 = 0;
  IO8(0x3c3b5) = 1;
}
