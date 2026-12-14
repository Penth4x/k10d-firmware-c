/* @k10d FUN_000d765c @ 0x000d765c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000d765c(void)

{
  write_byte_to_ram_and_call_two_routines(IO8(0x3c3f2),IO16(0x3c3f0));
  return;
}
