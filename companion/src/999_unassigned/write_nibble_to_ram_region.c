/* @k10d write_nibble_to_ram_region @ 0x000e304e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Writes a 4-bit value to a byte in RAM at 0x3c000, masking existing bits based on the
 *   input index.
 * summary:
 *   The function takes an index (param_1) and a 4-bit value (derived from the low nibble of
 *   a global at 0x00000000). It calculates a byte offset (param_1 & 0xf) into the 0x3c000
 *   region. It reads the existing byte, masks out the relevant nibble (high or low
 *   depending on if param_1 >= 0x10), and writes the new value. It calls two unknown
 *   functions (toggle_ram_flag_bit5, empty_stub_000e33c4) which likely handle
 *   synchronization or hardware updates, and manipulates a global flag at DAT_00000400.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* stock 0xe304e: read a nibble over the port-0 bus. With interrupts masked and port 0x420 parked: put the select
   code on port 0's low 5 bits, strobe (bit 5), switch the low nibble to input (0x400 &= 0xf0), pull bit 6 low,
   wait, read the nibble, release bit 6, switch back to output; store it into the select table (high or low
   nibble by n >= 0x10) and return it. Ghidra did all of it as 64-bit read-modify-writes at address 0 (ports
   0x0-0x7) and read the nibble from the wrong byte. */
uint write_nibble_to_ram_region(uint param_1)
{
  unsigned char saved;
  unsigned char keep;
  unsigned char v;
  uint32_t ps;

  ps = companion_read_ps();
  __DI();
  saved = IO8(0x420);
  IO8(0x420) = 0;
  keep = ((int)param_1 < 0x10) ? 0xf0 : 0x0f;
  IO8(0x0) = (unsigned char)((IO8(0x0) & 0xe0) | (param_1 & 0x1f));
  toggle_ram_flag_bit5();
  IO8(0x400) = (unsigned char)(IO8(0x400) & 0xf0);
  BITS8(0x0).b6 = 0;
  empty_stub_000e33c4();
  v = (unsigned char)(IO8(0x0) & 0xf);
  BITS8(0x0).b6 = 1;
  IO8(0x400) = (unsigned char)(IO8(0x400) | 0xf);
  if ((int)param_1 >= 0x10) {
    v = (unsigned char)(v << 4);
  }
  param_1 = (unsigned short)(param_1 & 0xf);
  IO8(0x3c000 + param_1) = (unsigned char)((IO8(0x3c000 + param_1) & keep) | v);
  IO8(0x420) = saved;
  companion_write_ps(ps);
  return v;
}
