/* @k10d cpucom_ring_check_key3_edge @ 0x10467560
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 144_table_bitmask_check (unit names are model-proposed)
 * purpose:
 *   Forwards param_1 and two byte values from 0x105a7f80/0x105a7f84 to
 *   cpucom_ring_is_key_just_pressed.
 * summary:
 *   Reads the low byte of uRam105a7f80 (masked with 0xff) and the byte at uRam105a7f84,
 *   then calls cpucom_ring_is_key_just_pressed with param_1 and those two values. No other side
 *   effects are visible in this function.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_ring_check_key3_edge(uint32_t param_1)

{
  cpucom_ring_is_key_just_pressed(param_1,uRam105a7f80 & 0xff,uRam105a7f84);
  return;
}
