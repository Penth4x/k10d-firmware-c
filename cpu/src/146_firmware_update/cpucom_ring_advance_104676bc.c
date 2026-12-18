/* @k10d cpucom_ring_advance_104676bc @ 0x104676bc
 * name: verified (structural evidence: increments write_idx and read_idx with wrap-at-2, saves read_idx to prev_read_idx)
 * unit: 146_firmware_update
 * purpose:
 *   Advances the write and read indices of a CPUCOM 'A' record ring. Both indices wrap
 *   at 2 (i.e., if already >= 1, reset to 0; otherwise increment). The current read_idx
 *   is saved to prev_read_idx before being advanced.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_updater.h"

void cpucom_ring_advance_104676bc(int ring_base)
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
