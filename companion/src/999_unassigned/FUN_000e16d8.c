/* @k10d FUN_000e16d8 @ 0x000e16d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* stock 0xe16d8: as 0xe1dda, with the port 3 bit swap; ends by restoring the PS saved at 0x3c014 */
void FUN_000e16d8(void)
{
  set_state_flags_and_call_handler();
  set_ram_flags_and_counters();
  if (BITS8(0x3c127).b7) {
    BITS8(0x403).b4 = 0;
    BITS8(0x503).b4 = 1;
  }
  if (IO8(0x3c122) != 0 && IO8(0x3c122) != 0x37) {
    FUN_000e1798();
  }
  __asm("\tLDI:32\t#0x0003C014, R1");
  __asm("\tLD\t@R1, R0");
  __asm("\tST\tR0, @-R15");
  __asm("\tLD\t@R15+, PS");
}
