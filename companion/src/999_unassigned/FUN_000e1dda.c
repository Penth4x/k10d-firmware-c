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
  lens_set_ram_flags_counters();
  write_masked_field_and_call_two_routines(0x17, 0xf0);
  if (IO8(0x3c122) != 0) {
    lens_handler_0e1798();
  }
  companion_write_ps(IO32(0x3c014));
}
