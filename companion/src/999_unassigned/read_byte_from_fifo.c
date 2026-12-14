/* @k10d read_byte_from_fifo @ 0x000e2f3a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Waits for a FIFO status flag and returns the next byte from one of two 4-byte buffers.
 * summary:
 *   The function selects between two 4-byte buffers based on param_1 (0-3 for the first,
 *   4-7 for the second). It polls a status byte (DAT_00000079 or DAT_00000085) until bit 6
 *   is set, then clears the byte. It extracts the specific byte from the selected buffer
 *   and returns it masked to 8 bits. The behavior is consistent with reading from a
 *   hardware FIFO or serial buffer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint read_byte_from_fifo(int param_1,uint param_2)

{
  byte bVar1;
  
  if (param_1 < 4) {
    bVar1 = IO8(0x79);
    IO8(0x79) = bVar1 | 0x80;
    bVar1 = IO8(0x79);
    IO8(0x79) = bVar1 | 2;
    bVar1 = IO8(0x79);
    while ((bVar1 & 0x40) == 0) {
      bVar1 = IO8(0x79);
    }
    IO8(0x79) = 0;
    if (param_1 == 0) {
      param_2 = IO8(0x7d);
    }
    else if (param_1 == 1) {
      param_2 = IO8(0x7f);
    }
    else if (param_1 == 2) {
      param_2 = IO8(0x81);
    }
    else if (param_1 == 3) {
      param_2 = IO8(0x83);
    }
  }
  else {
    bVar1 = IO8(0x85);
    IO8(0x85) = bVar1 | 0x80;
    bVar1 = IO8(0x85);
    IO8(0x85) = bVar1 | 2;
    bVar1 = IO8(0x85);
    while ((bVar1 & 0x40) == 0) {
      bVar1 = IO8(0x85);
    }
    IO8(0x85) = 0;
    if (param_1 == 4) {
      param_2 = IO8(0x89);
    }
    else if (param_1 == 5) {
      param_2 = IO8(0x8b);
    }
    else if (param_1 == 6) {
      param_2 = IO8(0x8d);
    }
    else if (param_1 == 7) {
      param_2 = IO8(0x8f);
    }
  }
  return param_2;
}
