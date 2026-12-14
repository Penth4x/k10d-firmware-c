/* @k10d FUN_000e1dda @ 0x000e1dda
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* stock 0xe1dda: finish a transfer, then RESTORE the PS saved at 0x3c014 (re-enabling interrupts as they were).
   Ghidra turned the restore into a store to a stack slot, so interrupts stayed masked. */
void FUN_000e1dda(void)
{
  set_ram_flags_and_counters();
  write_masked_field_and_call_two_routines(0x17, 0xf0);
  if (IO8(0x3c122) != 0) {
    FUN_000e1798();
  }
  __asm("\tLDI:32\t#0x0003C014, R1");
  __asm("\tLD\t@R1, R0");
  __asm("\tST\tR0, @-R15");
  __asm("\tLD\t@R15+, PS");
}
