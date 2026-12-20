/* ---------------------------------------------------------------------------
 * cpucom_ring.c — CpucomRing class (0x24 bytes, 5 methods)
 *
 * Methods (in ROM address order):
 *   fw_cpucom_rx_ring_init      @ 0x104672d8
 *   fw_cpucom_rx_ring_delete    @ 0x10467326
 *   cpucom_ring_test_cancel_key @ 0x104675b8
 *   cpucom_ring_push            @ 0x104675d2
 *   cpucom_ring_advance         @ 0x104676bc
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_ring.h"

/* @k10d fw_cpucom_rx_ring_init @ 0x104672d8
 * name: verified (FwUpdater cpucom_rx_ring constructor, 0x24 bytes)
 * unit: 146_firmware_update
 * purpose:
 *   Zero-initializes the 2x9-byte switch-record slots, index counters, and armed flag.
 * @end */
CpucomRing *fw_cpucom_rx_ring_init(CpucomRing *self)
{
  int i;

  if (self != NULL || (self = (CpucomRing *)heap_alloc((void *)sizeof(CpucomRing)), self != NULL)) {
    uint8_t *buf = &self->slots[0][0];
    self->write_idx = 0;
    self->read_idx = 0;
    self->prev_read_idx = 0;
    self->armed = 0;
    for (i = 0; i < 0x12; i += 3) {
      buf[i] = 0;
      buf[i + 1] = 0;
      buf[i + 2] = 0;
    }
  }
  return self;
}

/* @k10d fw_cpucom_rx_ring_delete @ 0x10467326
 * name: verified (FwUpdater cpucom_rx_ring destructor)
 * unit: 146_firmware_update
 * @end */
void fw_cpucom_rx_ring_delete(CpucomRing *self, uint flags)
{
  if (self != NULL && (flags & 1) != 0) {
    heap_free(self);
  }
}

/* @k10d cpucom_ring_test_cancel_key @ 0x104675b8
 * name: verified (tests the cancel key bit in the CPUCOM key-state ring)
 * unit: 146_firmware_update
 * @end */
uint32_t cpucom_ring_test_cancel_key(CpucomRing *self)
{
  return cpucom_ring_is_key_released((uint32_t)(uintptr_t)self, _DAT_105a7f68/*ROM*/ & 0xff, DAT_105a7f6c/*ROM*/);
}

/* @k10d cpucom_ring_push @ 0x104675d2
 * name: verified (structural evidence: 9-byte stride ring, armed flag at +0x20, write_idx at +0x14)
 * unit: 146_firmware_update
 * purpose:
 *   Pushes a byte buffer into the next slot of the CPUCOM 'A' record ring. The first record
 *   seeds both slots (0 and 1) for edge-detection baseline; subsequent records overwrite
 *   only slots[write_idx], then advances the wrapping counters.
 * @end */
int cpucom_ring_push(CpucomRing *self, const void *src, uint32_t tag, int len)
{
  const uint8_t *src_bytes = (const uint8_t *)src;
  int slot;
  int j;

  (void)tag;
  if (!self->armed) {
    for (slot = 0; slot < 2; slot++) {
      uint8_t *dst = self->slots[slot];
      for (j = 0; j + 3 <= len; j += 3) {
        dst[j]     = src_bytes[j];
        dst[j + 1] = src_bytes[j + 1];
        dst[j + 2] = src_bytes[j + 2];
      }
      for (; j < len; j++) {
        dst[j] = src_bytes[j];
      }
    }
    self->armed = 1;
  } else if (len > 0) {
    uint8_t *dst = self->slots[self->write_idx];
    for (j = 0; j + 3 <= len; j += 3) {
      dst[j]     = src_bytes[j];
      dst[j + 1] = src_bytes[j + 1];
      dst[j + 2] = src_bytes[j + 2];
    }
    for (; j < len; j++) {
      dst[j] = src_bytes[j];
    }
  }

  cpucom_ring_advance(self);
  return len;
}

/* @k10d cpucom_ring_advance @ 0x104676bc
 * name: verified (increments write_idx and read_idx with wrap-at-2, saves read_idx to prev_read_idx)
 * unit: 146_firmware_update
 * @end */
void cpucom_ring_advance(CpucomRing *self)
{
  if (self->write_idx < 1) {
    self->write_idx++;
  } else {
    self->write_idx = 0;
  }

  self->prev_read_idx = self->read_idx;
  if (self->read_idx < 1) {
    self->read_idx++;
  } else {
    self->read_idx = 0;
  }
}
