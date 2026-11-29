/* @k10d write_masked_shorts_to_mmio_block @ 0x1044edf2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes 16 masked 16-bit values from two input arrays into a contiguous MMIO region at
 *   0x40100d02.
 * summary:
 *   The function takes two arrays of 8 unsigned shorts (param_2 and param_3) and writes
 *   each element, masked with 0x1fe, to consecutive 16-bit offsets starting at 0x40100d02.
 *   The target address 0x40100d02 is not listed in the project brief's verified memory
 *   regions, so the specific hardware block is unknown. No other side effects or callees
 *   are present.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_shorts_to_mmio_block(uint32_t unused_base, ushort *src_a, ushort *src_b)
{
  /* 8 masked halfword stores: src_a[0..7] -> 0x40100d02 .. 0x40100d10 */
  _DAT_40100d02 = *src_a     & 0x1fe;
  _DAT_40100d04 = src_a[1]   & 0x1fe;
  _DAT_40100d06 = src_a[2]   & 0x1fe;
  _DAT_40100d08 = src_a[3]   & 0x1fe;
  _DAT_40100d0a = src_a[4]   & 0x1fe;
  _DAT_40100d0c = src_a[5]   & 0x1fe;
  _DAT_40100d0e = src_a[6]   & 0x1fe;
  _DAT_40100d10 = src_a[7]   & 0x1fe;

  /* 8 masked halfword stores: src_b[0..7] -> 0x40100d12 .. 0x40100d20 */
  _DAT_40100d12 = *src_b     & 0x1fe;
  _DAT_40100d14 = src_b[1]   & 0x1fe;
  _DAT_40100d16 = src_b[2]   & 0x1fe;
  _DAT_40100d18 = src_b[3]   & 0x1fe;
  _DAT_40100d1a = src_b[4]   & 0x1fe;
  _DAT_40100d1c = src_b[5]   & 0x1fe;
  _DAT_40100d1e = src_b[6]   & 0x1fe;
  _DAT_40100d20 = src_b[7]   & 0x1fe;
}
