/* @k10d configure_and_wait_status_flags @ 0x000e873a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Modifies multiple global flag registers and waits for specific bits in a status word
 *   before calling a handler.
 * summary:
 *   The function performs a series of bitwise operations on global variables (DAT_0000000a,
 *   DAT_0000040a, etc.) to set or clear specific control bits. It then enters a busy-wait
 *   loop polling bit 9 (0x200) of _DAT_00000003. Depending on the state of other flags, it
 *   calls either clear_and_set_flag_bits_000d59c4 or branch_on_flag_bit7. The specific
 *   hardware or subsystem context is not identifiable from the provided pseudocode and
 *   unknown callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Removing unreachable block (ram,0x000e8812) */
/* WARNING: Removing unreachable block (ram,0x000e8824) */
/* WARNING: Removing unreachable block (ram,0x000e87e0) */
/* WARNING: Removing unreachable block (ram,0x000e87f2) */
/* WARNING: Removing unreachable block (ram,0x000e8860) */
/* WARNING: Removing unreachable block (ram,0x000e8872) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void configure_and_wait_status_flags(void)

{
  byte bVar1;
  
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 & 0x7f;
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 & 0xbf;
  bVar1 = IO8(0x40a);
  IO8(0x40a) = bVar1 | 0x40;
  bVar1 = IO8(0x42a);
  IO8(0x42a) = bVar1 & 0xbf;
  bVar1 = IO8(0x405);
  IO8(0x405) = bVar1 & 0xfe;
  bVar1 = IO8(0xd1);
  IO8(0xd1) = bVar1 & 0xfe;
  bVar1 = IO8(0x402);
  IO8(0x402) = bVar1 & 0x7f;
  if ((IO8(0x3c035) & 0x80) == 0) {
    bVar1 = IO8(0x3);
    IO8(0x3) = bVar1 & 0xfd;
  }
  else {
    bVar1 = IO8(0x3);
    IO8(0x3) = bVar1 & 0xfc;
  }
  if ((IO8(0x3c035) & 0x80) == 0) {
    bVar1 = IO8(0x3);
    IO8(0x3) = bVar1 | 1;
    IO8(0x3c069) = '\x0f';
  }
  else {
    IO8(0x3c069) = '\x05';
  }
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 | 3;
  IO8(0x423) = 0;
  IO8(0x48c) = 6;
  IO8(0x3c066) = IO8(0x3c066) & 0xfd;
  if ((IO8(0x3c020) & 2) == 0) {
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 | 0x40;
    bVar1 = IO8(0x5);
    while ((bVar1 & 2) == 0) {
      bVar1 = IO8(0x48c);
      if ((bVar1 & 0x80) != 0) {
        bVar1 = IO8(0x48c);
        IO8(0x48c) = bVar1 & 0x7f;
        IO8(0x3c069) = IO8(0x3c069) + -1;
        if (IO8(0x3c069) < '\x01') {
          IO8(0x3c066) = IO8(0x3c066) | 2;
          break;
        }
      }
      bVar1 = IO8(0x5);
    }
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0xbf;
  }
  else {
    bVar1 = IO8(0x5);
    while ((bVar1 & 2) == 0) {
      bVar1 = IO8(0x48c);
      if ((bVar1 & 0x80) != 0) {
        bVar1 = IO8(0x48c);
        IO8(0x48c) = bVar1 & 0x7f;
        IO8(0x3c069) = IO8(0x3c069) + -1;
        if (IO8(0x3c069) < '\x01') {
          IO8(0x3c066) = IO8(0x3c066) | 2;
          break;
        }
      }
      bVar1 = IO8(0x5);
    }
  }
  if ((((IO8(0x3c020) & 2) == 0) || ((IO8(0x3c066) & 2) != 0)) ||
     (bVar1 = IO8(0x5), (bVar1 & 1) == 0)) {
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 | 0x80;
    bVar1 = IO8(0x5);
    while ((bVar1 & 2) != 0) {
      bVar1 = IO8(0x48c);
      if ((bVar1 & 0x80) != 0) {
        bVar1 = IO8(0x48c);
        IO8(0x48c) = bVar1 & 0x7f;
        IO8(0x3c069) = IO8(0x3c069) + -1;
        if (IO8(0x3c069) < '\x01') {
          IO8(0x3c066) = IO8(0x3c066) | 2;
          break;
        }
      }
      bVar1 = IO8(0x5);
    }
    bVar1 = IO8(0x48c);
    IO8(0x48c) = bVar1 & 0x7f;
    clear_and_set_flag_bits_000d59c4();
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0x7f;
  }
  else {
    branch_on_flag_bit7();
  }
  if ((IO8(0x3c066) & 2) != 0) {
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0xfd;
  }
  return;
}
