/* @k10d FUN_000f869c @ 0x000f869c
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f869c(void)
{
  IO8(0xa4) = 0xec;
  return;
}
