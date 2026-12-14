/* @k10d write_masked_field_and_call_two_routines @ 0x000e31d6
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * purpose:
 *   Writes a masked field to memory based on param_1 and calls two output routines with
 *   derived values.
 * summary:
 *   The function saves and clears a flag at DAT_00000420. It calculates a byte offset based
 *   on param_1 and writes a masked portion of param_2 into memory at 0x3c001 or 0x3bff4. It
 *   then constructs a value in uRam00000000 and calls toggle_ram_flag_bit5 and
 *   FUN_000e33b0. Finally, it restores the original flag value.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* stock 0xe31d6: with interrupts masked and port 0x420 cleared, update one field of the select table (a nibble at
   0x3c001+n, or 5 bits of the halfword at 0x3bff4+2n; n >= 0x10 selects the high field), then send the
   two-phase select code out through port 0x0's low 5 bits, strobing in between. Written from stock: Ghidra
   wrote all four bytes at address 0 (ports 0x0-0x3) and dropped the interrupt mask. */
void write_masked_field_and_call_two_routines(uint param_1,uint param_2)
{
  unsigned char saved;
  unsigned char hi;
  unsigned char second;

  __asm("\tST\tPS, @-R15");
  __DI();
  saved = IO8(0x420);
  IO8(0x420) = 0;
  if ((int)param_1 >= 0x10) {
    param_1 = (unsigned short)(param_1 & 0xf);
    if ((int)(param_1 & 0xf) < 13) {
      second = (unsigned char)(param_2 & 0xf0);
      IO8(0x3c001 + param_1) = (unsigned char)((IO8(0x3c001 + param_1) & 0x0f) | second);
      second = (unsigned char)((second >> 4) | 0x10);
    }
    else {
      unsigned short v = (unsigned short)(param_2 & 0x3e0);
      IO16(0x3bff4 + param_1 * 2) = (unsigned short)((IO16(0x3bff4 + param_1 * 2) & 0x1f) | v);
      second = (unsigned char)(v >> 5);
    }
    hi = 0x10;
  }
  else {
    if ((int)param_1 < 13) {
      second = (unsigned char)(param_2 & 0xf);
      IO8(0x3c001 + param_1) = (unsigned char)((IO8(0x3c001 + param_1) & 0xf0) | second);
    }
    else {
      second = (unsigned char)(param_2 & 0x1f);
      IO16(0x3bff4 + param_1 * 2) = (unsigned short)((IO16(0x3bff4 + param_1 * 2) & 0x3e0) | second);
    }
    hi = 0;
  }
  IO8(0x0) = (unsigned char)((IO8(0x0) & 0xe0) | hi | (unsigned char)param_1);
  toggle_ram_flag_bit5();
  IO8(0x0) = (unsigned char)((IO8(0x0) & 0xe0) | second);
  FUN_000e33b0();
  IO8(0x420) = saved;
  __asm("\tLD\t@R15+, PS");
}
