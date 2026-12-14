/* @k10d FUN_000e8e52 @ 0x000e8e52
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000e8e52(void)

{
  IO8(0x3c00a) = IO8(0x3c00a) & 2;
  write_byte_to_ram_and_call_two_routines(9,IO8(0x3c00a));
  switch(IO8(0x3c21f)) {
  case 4:
    IO8(0x3c00a) = IO8(0x3c00a) | 0x14;
    break;
  case 5:
    IO8(0x3c00a) = IO8(0x3c00a) | 0x18;
    break;
  case 6:
    IO8(0x3c00a) = IO8(0x3c00a) | 0x11;
    break;
  case 7:
    IO8(0x3c00a) = IO8(0x3c00a) | 0x84;
    break;
  case 8:
    IO8(0x3c00a) = IO8(0x3c00a) | 0x24;
    break;
  case 9:
    IO8(0x3c00a) = IO8(0x3c00a) | 0x28;
    break;
  case 10:
    IO8(0x3c00a) = IO8(0x3c00a) | 0x21;
    break;
  case 0xb:
    IO8(0x3c00a) = IO8(0x3c00a) | 0x81;
    break;
  case 0xc:
    IO8(0x3c00a) = IO8(0x3c00a) | 0x44;
    break;
  case 0xd:
    IO8(0x3c00a) = IO8(0x3c00a) | 0x48;
    break;
  case 0xe:
    IO8(0x3c00a) = IO8(0x3c00a) | 0x41;
  }
  write_byte_to_ram_and_call_two_routines(9,IO8(0x3c00a));
  return;
}
