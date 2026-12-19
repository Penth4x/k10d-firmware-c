/* @k10d cpucom_ring_push @ 0x104675d2
 * name: verified (structural evidence: 9-byte stride ring, armed flag at +0x20, write_idx at +0x14)
 * unit: 146_firmware_update
 * purpose:
 *   Pushes a byte buffer into the next slot of a CPUCOM 'A' record ring. The first record
 *   seeds both slots (0 and 1) with the initial switch state so button-edge detection has
 *   a valid baseline; subsequent records overwrite only ring->slots[write_idx]. After
 *   copying, advances the wrapping counters.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_updater.h"

int cpucom_ring_push(int ring_base, int src, uint32_t tag, int len)
{
  CpucomRing *ring = (CpucomRing *)ring_base;
  int slot;
  int j;

  if (!ring->armed) {
    /* First record: seed both slots with the initial switch state. */
    for (slot = 0; slot < 2; slot++) {
      uint8_t *dst = ring->slots[slot];
      for (j = 0; j + 3 <= len; j += 3) {
        dst[j]     = ((const uint8_t *)src)[j];
        dst[j + 1] = ((const uint8_t *)src)[j + 1];
        dst[j + 2] = ((const uint8_t *)src)[j + 2];
      }
      for (; j < len; j++) {
        dst[j] = ((const uint8_t *)src)[j];
      }
    }
    ring->armed = 1;
  } else if (len > 0) {
    /* Subsequent records: overwrite only the write_idx slot. */
    uint8_t *dst = ring->slots[ring->write_idx];
    for (j = 0; j + 3 <= len; j += 3) {
      dst[j]     = ((const uint8_t *)src)[j];
      dst[j + 1] = ((const uint8_t *)src)[j + 1];
      dst[j + 2] = ((const uint8_t *)src)[j + 2];
    }
    for (; j < len; j++) {
      dst[j] = ((const uint8_t *)src)[j];
    }
  }

  cpucom_ring_advance(ring_base);
  return len;
}
