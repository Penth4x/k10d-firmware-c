/* ---------------------------------------------------------------------------
 * cpucom_ring.c — CpucomRing class (0x24 bytes, 20 methods)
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

/* @k10d cpucom_ring_is_key_pressed @ 0x104673fa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 144_table_bitmask_check (unit names are model-proposed)
 * purpose:
 *   Tests whether a specific bit (param_3) is set in a byte located at an offset computed
 *   from a base pointer and an index.
 * summary:
 *   The function dereferences a pointer at param_1 + 0x18 to get a stride, multiplies it by
 *   9, adds param_2, and reads a byte from that location. It then XORs this byte with
 *   param_3 and checks if the result has any bits set that are also set in param_3. This is
 *   a standard bit-test idiom: it returns true if the bits specified by param_3 are set in
 *   the target byte. The stride of 9 suggests the data structure might be an array of
 *   9-byte records or a packed bitfield structure.
 * @end */
bool cpucom_ring_is_key_pressed(CpucomRing *self, int byte_idx, uint mask)
{
  return ((self->slots[self->read_idx][byte_idx] ^ mask) & mask) != 0;
}

/* @k10d cpucom_ring_is_key_released @ 0x10467416
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 144_table_bitmask_check (unit names are model-proposed)
 * @end */
bool cpucom_ring_is_key_released(CpucomRing *self, int byte_idx, uint8_t mask)
{
  return (self->slots[self->read_idx][byte_idx] & mask) != 0;
}

/* @k10d cpucom_ring_is_key_just_pressed @ 0x10467430
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 144_table_bitmask_check (unit names are model-proposed)
 * @end */
bool cpucom_ring_is_key_just_pressed(CpucomRing *self, int byte_idx, uint8_t mask)
{
  return ((self->slots[self->read_idx][byte_idx] ^ mask) &
          self->slots[self->prev_read_idx][byte_idx] & mask) != 0;
}

/* @k10d cpucom_ring_check_key0_pressed @ 0x104674ac
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 144_table_bitmask_check (unit names are model-proposed)
 * purpose:
 *   Calls a helper passing param_1, a masked byte from a global, and another global
 *   pointer.
 * summary:
 *   The function extracts the low byte of DAT_105a7f68, ANDs it with 0xff, and passes it
 *   along with param_1 and DAT_105a7f6c to cpucom_ring_is_key_pressed. It acts as a thin
 *   wrapper that prepares specific arguments from global state before delegating to the
 *   callee. No other operations or side effects are visible in this function.
 * @end */
void cpucom_ring_check_key0_pressed(CpucomRing *self)
{
  cpucom_ring_is_key_pressed(self, (int)(_DAT_105a7f68/*ROM*/ & 0xff), DAT_105a7f6c/*ROM*/);
}

/* @k10d cpucom_ring_check_key1_pressed @ 0x104674c6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 144_table_bitmask_check (unit names are model-proposed)
 * purpose:
 *   Passes a byte and a word from fixed memory locations to a helper function.
 * summary:
 *   The function reads the low byte of uRam105a7f70 and the full word at uRam105a7f74. It
 *   forwards these two values along with param_1 to the callee cpucom_ring_is_key_pressed.
 *   The specific role of the data or the helper is not determinable from the provided
 *   pseudocode and unknown callee name.
 * @end */
void cpucom_ring_check_key1_pressed(CpucomRing *self)
{
  cpucom_ring_is_key_pressed(self, (int)(uRam105a7f70 & 0xff), uRam105a7f74);
}

/* @k10d cpucom_ring_check_key2_pressed @ 0x104674dc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 144_table_bitmask_check (unit names are model-proposed)
 * purpose:
 *   Reads two bytes from fixed RAM addresses and passes them with param_1 to a single
 *   callee.
 * summary:
 *   The function extracts the low byte of uRam105a7f78 and the byte at uRam105a7f7c, then
 *   calls cpucom_ring_is_key_pressed with param_1 and those two values. No other operations
 *   or side effects are visible. The role of the callee and the RAM locations is unknown.
 * @end */
void cpucom_ring_check_key2_pressed(CpucomRing *self)
{
  cpucom_ring_is_key_pressed(self, (int)(uRam105a7f78 & 0xff), uRam105a7f7c);
}

/* @k10d cpucom_ring_check_key3_pressed @ 0x104674f2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 144_table_bitmask_check (unit names are model-proposed)
 * purpose:
 *   Reads two bytes from fixed RAM addresses and passes them with param_1 to a single
 *   helper.
 * summary:
 *   The function loads uRam105a7f80 masked to 8 bits and uRam105a7f84, then calls
 *   cpucom_ring_is_key_pressed with param_1 and those two values. No other side effects are
 *   visible in this function. The role of the RAM bytes and the callee is not determinable
 *   from the provided information.
 * @end */
void cpucom_ring_check_key3_pressed(CpucomRing *self)
{
  cpucom_ring_is_key_pressed(self, (int)(uRam105a7f80 & 0xff), uRam105a7f84);
}

/* @k10d cpucom_ring_check_up_pressed @ 0x10467508
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 144_table_bitmask_check (unit names are model-proposed)
 * purpose:
 *   Calls a helper passing param_1, a masked byte from DAT_105a7f88, and DAT_105a7f8c.
 * summary:
 *   The function forwards its single argument to cpucom_ring_is_key_pressed along with the
 *   low byte of DAT_105a7f88 and the value at DAT_105a7f8c. It performs no other operations
 *   and returns void. The roles of the globals and the callee are not determinable from
 *   this snippet alone.
 * @end */
void cpucom_ring_check_up_pressed(CpucomRing *self)
{
  cpucom_ring_is_key_pressed(self, (int)(_DAT_105a7f88/*ROM*/ & 0xff), DAT_105a7f8c/*ROM*/);
}

/* @k10d cpucom_ring_check_down_pressed @ 0x1046751e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 144_table_bitmask_check (unit names are model-proposed)
 * purpose:
 *   Calls a helper passing param_1, a masked byte from DAT_105a7f90, and DAT_105a7f94.
 * summary:
 *   This function is a thin wrapper that forwards its single argument along with two
 *   globals to cpucom_ring_is_key_pressed. It masks the low byte of DAT_105a7f90 and passes
 *   DAT_105a7f94 as the third argument. No other operations or side effects are visible in
 *   this function itself.
 * @end */
void cpucom_ring_check_down_pressed(CpucomRing *self)
{
  cpucom_ring_is_key_pressed(self, (int)(_DAT_105a7f90/*ROM*/ & 0xff), DAT_105a7f94/*ROM*/);
}

/* @k10d cpucom_ring_check_ok_pressed @ 0x10467534
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 144_table_bitmask_check (unit names are model-proposed)
 * purpose:
 *   Calls a helper passing param_1, a masked byte from DAT_105a7f98, and DAT_105a7f9c.
 * summary:
 *   This function is a thin wrapper that invokes cpucom_ring_is_key_pressed with three
 *   arguments: the input parameter, the low byte of the global DAT_105a7f98, and the global
 *   DAT_105a7f9c. It performs no other operations and returns void. The specific role of
 *   the callee and the globals is not determinable from this snippet alone.
 * @end */
void cpucom_ring_check_ok_pressed(CpucomRing *self)
{
  cpucom_ring_is_key_pressed(self, (int)(_DAT_105a7f98/*ROM*/ & 0xff), DAT_105a7f9c/*ROM*/);
}

/* @k10d cpucom_ring_check_key2_edge @ 0x1046754a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 144_table_bitmask_check (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_ring_is_key_just_pressed with param_1 and two byte values read from fixed RAM
 *   addresses.
 * summary:
 *   The function reads the low byte of uRam105a7f78 (masked with 0xff) and the byte at
 *   uRam105a7f7c, then passes them along with param_1 to cpucom_ring_is_key_just_pressed. It
 *   performs no other operations and returns immediately. The role of the RAM locations and
 *   the callee is not determinable from the provided information.
 * @end */
void cpucom_ring_check_key2_edge(CpucomRing *self)
{
  cpucom_ring_is_key_just_pressed(self, (int)(uRam105a7f78 & 0xff), (uint8_t)uRam105a7f7c);
}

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
void cpucom_ring_check_key3_edge(CpucomRing *self)
{
  cpucom_ring_is_key_just_pressed(self, (int)(uRam105a7f80 & 0xff), (uint8_t)uRam105a7f84);
}

/* @k10d cpucom_ring_test_up_edge @ 0x10467576
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 145_record_bitmask_check (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_ring_is_key_just_pressed with param_1, a low byte of DAT_105a7f88, and
 *   DAT_105a7f8c, returning the result.
 * summary:
 *   This is a thin wrapper that forwards its single argument plus two globals (a masked
 *   byte and a pointer/value) to cpucom_ring_is_key_just_pressed and returns that callee's return
 *   value unchanged. No other logic, loops, or side effects are visible in this function
 *   itself. The role of the underlying operation depends entirely on
 *   cpucom_ring_is_key_just_pressed, which is not named.
 * @end */
uint32_t cpucom_ring_test_up_edge(CpucomRing *self)
{
  return (uint32_t)cpucom_ring_is_key_just_pressed(self, (int)(_DAT_105a7f88/*ROM*/ & 0xff), (uint8_t)DAT_105a7f8c/*ROM*/);
}

/* @k10d cpucom_ring_test_down_edge @ 0x1046758c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 145_record_bitmask_check (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_ring_is_key_just_pressed with param_1, a low byte of DAT_105a7f90, and
 *   DAT_105a7f94, returning the result.
 * summary:
 *   This function is a thin wrapper that forwards its single argument to
 *   cpucom_ring_is_key_just_pressed along with two global values: the low byte of DAT_105a7f90 and
 *   the value of DAT_105a7f94. It returns the result of that call directly. The specific
 *   role of the callee and the globals is not determinable from this pseudocode alone.
 * @end */
uint32_t cpucom_ring_test_down_edge(CpucomRing *self)
{
  return (uint32_t)cpucom_ring_is_key_just_pressed(self, (int)(_DAT_105a7f90/*ROM*/ & 0xff), (uint8_t)DAT_105a7f94/*ROM*/);
}

/* @k10d cpucom_ring_test_ok_edge @ 0x104675a2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 145_record_bitmask_check (unit names are model-proposed)
 * purpose:
 *   Calls cpucom_ring_is_key_just_pressed with param_1, a low byte of DAT_105a7f98, and
 *   DAT_105a7f9c, returning the result.
 * summary:
 *   This is a thin wrapper that forwards its single argument plus two globals (a masked
 *   byte and a pointer) to cpucom_ring_is_key_just_pressed and returns that callee's return value.
 *   No other logic, loops, or side effects are visible in this function itself.
 * @end */
uint32_t cpucom_ring_test_ok_edge(CpucomRing *self)
{
  return (uint32_t)cpucom_ring_is_key_just_pressed(self, (int)(_DAT_105a7f98/*ROM*/ & 0xff), (uint8_t)DAT_105a7f9c/*ROM*/);
}

/* @k10d cpucom_ring_test_cancel_key @ 0x104675b8
 * name: verified (tests the cancel key bit in the CPUCOM key-state ring)
 * unit: 146_firmware_update
 * @end */
uint32_t cpucom_ring_test_cancel_key(CpucomRing *self)
{
  return (uint32_t)cpucom_ring_is_key_released(self, (int)(_DAT_105a7f68/*ROM*/ & 0xff), (uint8_t)DAT_105a7f6c/*ROM*/);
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
