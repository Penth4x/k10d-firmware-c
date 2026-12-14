/* @k10d poll_status_flag_and_set_ready @ 0x000e1a8e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Polls a status byte until bit 2 is set or a timeout flag is raised, then sets a ready
 *   flag.
 * summary:
 *   Checks if DAT_0003c122 is zero; if so, sets bit 3 of bRam00000000, calls
 *   set_two_byte_state_pair_000d5828, and enters a polling loop waiting for bit 2 of
 *   DAT_00000057 to be set or bit 0 of bRam00000000 to change. If the status bit is set, it
 *   updates DAT_0003c122 to 4. Returns the value of DAT_0003c122.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

signed char poll_status_flag_and_set_ready(void)

{
  byte bVar1;
  
  if (IO8(0x3c122) == '\0') {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 8;
    set_two_byte_state_pair_000d5828();
    bVar1 = IO8(0x0);
    if ((bVar1 & 1) == 0) {
      bVar1 = IO8(0x57);
      while (((bVar1 & 4) == 0 && (bVar1 = IO8(0x0), (bVar1 & 1) == 0))) {
        bVar1 = IO8(0x57);
      }
    }
    bVar1 = IO8(0x0);
    if ((bVar1 & 1) != 0) {
      bVar1 = IO8(0x57);
      while (((bVar1 & 4) == 0 && (bVar1 = IO8(0x0), (bVar1 & 1) != 0))) {
        bVar1 = IO8(0x57);
      }
    }
    bVar1 = IO8(0x0);
    if ((bVar1 & 1) == 0) {
      bVar1 = IO8(0x57);
      while (((bVar1 & 4) == 0 && (bVar1 = IO8(0x0), (bVar1 & 1) == 0))) {
        bVar1 = IO8(0x57);
      }
    }
    bVar1 = IO8(0x57);
    if ((bVar1 & 4) != 0) {
      IO8(0x3c122) = '\x04';
    }
  }
  return IO8(0x3c122);
}
