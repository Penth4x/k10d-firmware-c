/* @k10d wait_and_set_status_flags_000d826e @ 0x000d826e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls a status bit, calls an unknown function, and sets specific bits in two status
 *   bytes.
 * summary:
 *   The function waits for bit 3 of DAT_00000004 to be clear, then calls
 *   busy_wait_on_mode_flag with argument 0xe. It reads two bytes from DAT_00000079 and
 *   DAT_00000085, clears some related bytes, sets bit 1 in the two status bytes, and then
 *   waits for bit 6 to be set in both status bytes before finally waiting for bit 3 of
 *   DAT_00000004 to be set again. The specific hardware or subsystem involved is not
 *   identifiable from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void wait_and_set_status_flags_000d826e(void)

{
  byte bVar1;
  byte bVar2;
  
  do {
  } while ((DAT_00000004 & 8) == 0);
  busy_wait_on_mode_flag(0xe);
  bVar2 = DAT_00000085;
  bVar1 = DAT_00000079;
  IO16(0x78) = 0x3000;
  IO16(0x7a) = 0x8223;
  IO16(0x84) = 0x0;
  IO16(0x86) = 0x8223;
  DAT_00000079 = DAT_00000079 | 2;
  DAT_00000085 = DAT_00000085 | 2;
  do {
  } while ((bVar1 & 0x40) == 0);
  do {
  } while ((bVar2 & 0x40) == 0);
  do {
  } while ((DAT_00000004 & 8) != 0);
  return;
}
