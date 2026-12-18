/* @k10d advance_two_wrapping_counters @ 0x104676bc
 * name: verified (structural evidence: increments write_idx and read_idx with wrap-at-2, copies total_count to prev)
 * unit: 146_firmware_update
 * purpose:
 *   Advances the write and read indices of a CPUCOM 'A' record ring. Both indices wrap
 *   at 2 (i.e., if already >= 1, reset to 0; otherwise increment). The total_count is
 *   copied to prev_total before being incremented with the same wrap-at-2 logic.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_updater.h"

void advance_two_wrapping_counters(int ring_base)
{
  CpucomRing *ring = (CpucomRing *)ring_base;

  /* Advance write index: wraps at 2 */
  if (ring->write_idx < 1) {
    ring->write_idx++;
  } else {
    ring->write_idx = 0;
  }

  /* Save current read_idx to prev_read_idx, then advance it with wrap-at-2 */
  ring->prev_read_idx = ring->read_idx;
  if (ring->read_idx < 1) {
    ring->read_idx++;
  } else {
    ring->read_idx = 0;
  }
}
