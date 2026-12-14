/* @k10d initialize_ram_control_words @ 0x000e554c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes a fixed set of constants and conditionally masked values to a block of RAM
 *   control/status words.
 * summary:
 *   The function performs a series of direct stores to addresses in the
 *   0x00000000-0x00000503 range. It uses bits from DAT_0003c066, DAT_0003c00f,
 *   DAT_0003c05d, and DAT_0003c021/22 to conditionally set or clear specific fields in the
 *   target words. No callees are invoked, and the function returns void.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* stock 0xe554c: port initialisation -- data (0x0-0xf), direction (0x40x) and pull-up (0x42x) registers. On a
   warm start (0x3c066 bit 0) several ports keep their current pins. Written from stock: Ghidra read the port
   data registers at the wrong addresses (dmovb @0x2 -> "DAT_00000005") and merged the read-modify-writes. */
void initialize_ram_control_words(void)
{
  int warm = BITS8(0x3c066).b0;

  IO8(0x0) = 0x60;
  IO8(0x400) = 0xff;
  IO8(0x420) = 0;
  IO8(0x1) = 0;
  IO8(0x401) = 0x8f;
  if (warm) {
    IO8(0x2) = IO8(0x2) & 0x80;
  }
  else {
    IO8(0x2) = 0;
  }
  IO8(0x402) = 0x7f;
  IO8(0x422) = 0;
  if (warm) {
    IO8(0x3) = IO8(0x3) & 3;
    IO8(0x403) = 0x93;
    IO8(0x503) = 0x6c;
    IO8(0x423) = IO8(0x423) & 3;
  }
  else {
    IO8(0x3) = 0;
    IO8(0x403) = 0x93;
    IO8(0x503) = 0x6c;
    IO8(0x423) = 0;
  }
  IO8(0xac) = 0;
  IO8(0x4) = 0;
  IO8(0x404) = 0xff;
  IO8(0x424) = 0x8f;
  if (warm) {
    IO8(0x5) = IO8(0x5) | 0x18;
    IO8(0x5) = IO8(0x5) & 0x1f;
  }
  else {
    IO8(0x5) = 0x18;
  }
  IO8(0x405) = 0x98;
  IO8(0x425) = 0;
  if (!BITS8(0x3c00f).b6) {
    IO8(0x6) = 0;
  }
  IO8(0x406) = 0xf0;
  IO8(0x426) = 0;
  IO8(0x7) = 0;
  IO8(0x407) = 0;
  IO8(0x427) = 0;
  if (!BITS8(0x3c05d).b6) {
    IO8(0x8) = 1;
  }
  IO8(0x408) = 0xfb;
  IO8(0x428) = 0;
  IO8(0x9) = 0xb1;
  IO8(0x409) = 0xff;
  IO8(0x429) = 0;
  if (warm) {
    IO8(0xa) = IO8(0xa) & 0xde;
  }
  else if (BITS8(0x3c067).b0) {
    IO8(0xa) = IO8(0xa) & 0x1c;
  }
  else {
    IO8(0xa) = IO8(0xa) & 0x18;
  }
  if (!(IO8(0x8) & 1)) {
    IO8(0xa) = IO8(0xa) | 0x10;
  }
  else {
    IO8(0xa) = IO8(0xa) & 0xef;
  }
  IO8(0x40a) = 0xfe;
  IO8(0x42a) = 0;
  IO8(0xb) = IO8(0xb) & 8;
  if (!BITS8(0x3c022).b0) {
    IO8(0xb) = 0;
  }
  IO8(0x40b) = 0xf;
  IO8(0x42b) = 0;
  IO8(0xc) = 0;
  IO8(0x40c) = 0;
  IO8(0x42c) = 0;
  if (!BITS8(0x3c00f).b6) {
    IO8(0xd) = 0;
  }
  if (BITS8(0x3c021).b7) {
    IO8(0x40d) = 3;
  }
  else {
    IO8(0x40d) = 2;
  }
  IO8(0xf) = 0x18;
  IO8(0x40f) = 0x18;
  IO8(0x42f) = 0;
}
