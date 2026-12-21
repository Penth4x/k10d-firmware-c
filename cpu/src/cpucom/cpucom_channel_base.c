/* CpucomChannelBase (28 methods) — Common base class for all 10 CPUCOM channels. */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_semaphore.h"
#include "rtos_mutex.h"
#include "cpucom_channel_base.h"
#include "async_listener_slot.h"

/* @k10d cpucom_ch_base_init @ 0x10464d78
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Initializes an object by setting two internal fields and allocating a 0x18-byte heap
 *   buffer stored at offset 0x18.
 * summary:
 *   This function is virtual method slot 2 of class cls_105a7bf0. It calls
 *   forward_three_args_to_helper_10459edc on the field at offset 0x20 with arguments (1,1),
 *   calls wait_flg_obj on the field at offset 0x34 with argument 0, allocates a 0x18-byte
 *   heap buffer, initializes it via cpucom_msg_new, and stores the pointer in the
 *   field at offset 0x18. Returns 1 on success.
 * @end */
uint32_t cpucom_ch_base_init(CpucomChannelBase *self)
{
  CpucomMsg *msg;
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(void *)&self->lock_obj[1]), 1, 1);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)((char *)(void *)self->event_flg), 0);
  msg = (CpucomMsg *)heap_alloc((void *)sizeof(CpucomMsg));
  if (msg != NULL) {
    cpucom_msg_new(msg, 0);
  }
  self->tx_msg = msg;
  return 1;
}

/* @k10d cpucom_ch_base_stub_true @ 0x10464dcc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 with no side effects.
 * summary:
 *   The function body consists solely of `return 1;`. It is a virtual method shared by 11
 *   vtable slots, likely serving as a default or inherited implementation within the
 *   cpucom_spi_driver module. No callees are invoked and no memory is accessed.
 * @end */
uint32_t cpucom_ch_base_stub_true(void)
{
  return 1;
}

/* @k10d cpucom_ch_base_release_tx_msg @ 0x10464dd0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Frees the object stored at offset 0x18 of the transaction context and nulls the
 *   pointer.
 * summary:
 *   Checks if the pointer at param_1+0x18 is non-null. If so, calls
 *   cpucom_msg_delete with that pointer and the argument 3, likely a
 *   deallocation or release operation. Finally, sets the pointer at param_1+0x18 to zero.
 *   This is a virtual method shared by 11 vtable slots, acting as a default cleanup
 *   implementation for the cpucom_spi_driver module.
 * @end */
void cpucom_ch_base_release_tx_msg(CpucomChannelBase *self)
{
  if (self->tx_msg != NULL) {
    cpucom_msg_delete(self->tx_msg, 3);
  }
  self->tx_msg = NULL;
}

/* @k10d cpucom_ch_base_notify_slot15 @ 0x10464df4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
void cpucom_ch_base_notify_slot15(CpucomChannelBase *self)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)self;
  vt[15].fn((uint8_t *)self + vt[15].adj);
}

/* @k10d cpucom_ch_base_rx_copy_out @ 0x10464e0e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies a byte buffer from an object's internal pointer to a destination, bracketed by
 *   two helper calls.
 * summary:
 *   The function calls cpucom_ch_base_lock_rx on the object, then reads a pointer
 *   from offset 8 of the object. If that pointer is non-null, it performs a byte-wise copy
 *   of param_3 bytes from the internal buffer to the destination at param_2. Finally, it
 *   calls cpucom_ch_base_unlock_rx. The specific subsystem (e.g., SPI) is not
 *   confirmed by the code itself.
 * @end */
void cpucom_ch_base_rx_copy_out(CpucomChannelBase *self, void *dst, int len)
{
  uint8_t *out = (uint8_t *)dst;
  uint8_t *rx;
  cpucom_ch_base_lock_rx(self);
  rx = self->rx_buf;
  if (rx != NULL) {
    while (len != 0) {
      len--;
      out[len] = rx[len];
    }
  }
  cpucom_ch_base_unlock_rx(self);
}

/* @k10d cpucom_ch_base_rx_mask_byte @ 0x10464e3a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads a byte from a buffer at an offset, applying a bitmask, while calling lock/unlock
 *   helpers.
 * summary:
 *   The function calls cpucom_ch_base_lock_rx (likely a lock or acquire operation)
 *   on the object in param_1. It checks if the pointer at offset 8 of the object is NULL;
 *   if so, it returns 0. Otherwise, it reads the byte at (pointer + param_2), ANDs it with
 *   param_3, and returns the result. It finally calls cpucom_ch_base_unlock_rx
 *   (likely an unlock or release operation). Given the module is cpucom_spi_driver, this
 *   likely reads a byte from a SPI transaction buffer or status register with
 *   synchronization.
 * @end */
uint8_t cpucom_ch_base_rx_mask_byte(CpucomChannelBase *self, int offset, uint8_t mask)
{
  uint8_t result = 0;
  cpucom_ch_base_lock_rx(self);
  if (self->rx_buf != NULL) {
    result = self->rx_buf[offset] & mask;
  }
  cpucom_ch_base_unlock_rx(self);
  return result;
}

/* @k10d cpucom_ch_base_rx_test_bits @ 0x10464e68
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Tests a specific bit in a buffer pointed to by an object field, returning 1 if set and
 *   0 otherwise.
 * summary:
 *   The function calls cpucom_ch_base_lock_rx on the object, then checks if the
 *   pointer at offset 8 is null. If non-null, it reads the byte at the given offset and
 *   masks it with the provided bit mask. It calls cpucom_ch_base_unlock_rx before
 *   returning the result (0 or 1). The surrounding module is a SPI driver, suggesting this
 *   checks a status or control bit in a transaction context.
 * @end */
uint32_t cpucom_ch_base_rx_test_bits(CpucomChannelBase *self, int offset, uint8_t mask)
{
  uint32_t result = 0;
  cpucom_ch_base_lock_rx(self);
  if ((self->rx_buf != NULL) && ((self->rx_buf[offset] & mask) != 0)) {
    result = 1;
  }
  cpucom_ch_base_unlock_rx(self);
  return result;
}

/* @k10d cpucom_ch_base_tx_write_bits @ 0x10464e98
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Updates a specific bit field in a status word at an offset within a buffer, guarded by
 *   lock/unlock calls.
 * summary:
 *   The function calls cpucom_ch_base_lock_tx (likely a lock) on the object, reads an offset
 *   from the object at +0x10, and if non-zero, performs a bit-field update on the byte at
 *   param_2 + offset using param_3 (value) and param_4 (mask). It then calls
 *   cpucom_ch_base_unlock_tx (likely an unlock). The operation is a standard read-modify-
 *   write for setting/clearing bits in a status or control register.
 * @end */
void cpucom_ch_base_tx_write_bits(CpucomChannelBase *self, int offset, uint8_t val, uint8_t mask)
{
  cpucom_ch_base_lock_tx(self);
  if (self->tx_buf != NULL) {
    self->tx_buf[offset] = (uint8_t)((self->tx_buf[offset] & (uint8_t)~mask) | (val & mask));
  }
  cpucom_ch_base_unlock_tx(self);
}

/* @k10d cpucom_ch_base_tx_copy_in @ 0x10464eca
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies param_3 bytes from param_2 to the object's field at offset 0x10, bracketed by
 *   two helper calls.
 * summary:
 *   The function calls cpucom_ch_base_lock_tx on the object pointer, then reads the pointer
 *   stored at offset 0x10. If that pointer is non-null, it performs a byte-wise copy of
 *   param_3 bytes from the source buffer (param_2) to the destination buffer (param_1 +
 *   0x10). Finally, it calls cpucom_ch_base_unlock_tx on the object. The module context
 *   suggests this is part of a CPUcom SPI transaction context, likely copying transaction
 *   data into a buffer managed by the object.
 * @end */
void cpucom_ch_base_tx_copy_in(CpucomChannelBase *self, const void *src, int len)
{
  const uint8_t *in = (const uint8_t *)src;
  uint8_t *tx;
  cpucom_ch_base_lock_tx(self);
  tx = self->tx_buf;
  if (tx != NULL) {
    while (len != 0) {
      len--;
      tx[len] = in[len];
    }
  }
  cpucom_ch_base_unlock_tx(self);
}

/* @k10d cpucom_ch_base_tx_mask_byte @ 0x10464ef6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
uint8_t cpucom_ch_base_tx_mask_byte(CpucomChannelBase *self, int offset, uint8_t mask)
{
  uint8_t result = 0;
  cpucom_ch_base_lock_tx(self);
  if (self->tx_buf != NULL) {
    result = self->tx_buf[offset] & mask;
  }
  cpucom_ch_base_unlock_tx(self);
  return result;
}

/* @k10d cpucom_ch_base_tx_test_bits @ 0x10464f24
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Tests a specific bit in a flag byte of the CPUCOM transaction context and returns 1 if
 *   set.
 * summary:
 *   This virtual method acquires a lock (cpucom_ch_base_lock_tx), checks if the pointer at
 *   offset 0x10 in the object is non-null, and if so, tests bit param_3 of the byte at
 *   offset param_2 in that pointed-to structure. It releases the lock
 *   (cpucom_ch_base_unlock_tx) and returns 1 if the bit is set, 0 otherwise. The object is a
 *   CPUCOM transaction context, and this likely checks a status or control flag within the
 *   transaction data.
 * @end */
uint32_t cpucom_ch_base_tx_test_bits(CpucomChannelBase *self, int offset, uint8_t mask)
{
  uint32_t result = 0;
  cpucom_ch_base_lock_tx(self);
  if ((self->tx_buf != NULL) && ((self->tx_buf[offset] & mask) != 0)) {
    result = 1;
  }
  cpucom_ch_base_unlock_tx(self);
  return result;
}

/* @k10d cpucom_ch_base_get_tx_buf @ 0x10464f54
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
uint8_t *cpucom_ch_base_get_tx_buf(CpucomChannelBase *self)
{
  return self->tx_buf;
}

/* @k10d cpucom_ch_base_on_rx_msg @ 0x10464f5a
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed copy_payload_and_notify_context)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies a data payload from a source buffer to a destination buffer and invokes virtual
 *   methods on the context object.
 * summary:
 *   The function takes a context object (param_1) and a data buffer (param_2). It extracts
 *   source, destination, and length values from the buffer using helper functions. If the
 *   destination pointer in the context is non-null, it copies the payload bytes. It then
 *   calls virtual methods at offsets 0x84 and 0x8c on the context, passing the result of
 *   the first call to the second, and returns a flag indicating whether a copy occurred.
 * @end */
uint32_t cpucom_ch_base_on_rx_msg(CpucomChannelBase *self, CpucomMsg *msg)
{
  const uint8_t *src;
  uint32_t cmd_byte;
  int len;
  uint32_t ok = 0;
  const vtbl_entry *vt;
  uint32_t match_idx;

  cpucom_ch_base_lock_rx(self);
  src = (const uint8_t *)cpucom_msg_get_data_ptr(msg);
  cmd_byte = (uint32_t)cpucom_msg_get_cmd(msg);
  len = (int)cpucom_msg_get_data_len(msg);
  if (self->rx_buf != NULL) {
    while (len != 0) {
      len--;
      self->rx_buf[len] = src[len];
    }
    ok = 1;
  }
  vt = *(const vtbl_entry *const *)self;
  match_idx = vt[16].fn((uint8_t *)self + vt[16].adj, cmd_byte);
  cpucom_ch_base_unlock_rx(self);
  vt = *(const vtbl_entry *const *)self;
  vt[17].fn((uint8_t *)self + vt[17].adj, match_idx, 0);
  return ok;
}

/* @k10d cpucom_ch_base_new @ 0x10464fda
 * name: verified (structural evidence: decomp + emulator trace)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Allocates and initialises a 0x48-byte CPUCOM transaction context.
 * summary:
 *   VERIFIED: decomp + emulator trace
 * @end */
CpucomChannelBase *cpucom_ch_base_new(CpucomChannelBase *self, uint32_t rx_size, uint32_t tx_size)
{
  if ((self != NULL) ||
      (self = (CpucomChannelBase *)heap_alloc((void *)sizeof(CpucomChannelBase)), self != NULL)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)(void *)self));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)((uint32_t *)(void *)&self->reply_vtable));
    self->vtable = 0x105a7bf0u/*ROM*/;
    self->reply_vtable = 0x105a7c80u/*ROM*/;
    self->rx_buf = NULL;
    self->rx_size = rx_size;
    self->tx_buf = NULL;
    self->tx_size = tx_size;
    self->tx_msg = NULL;
    async_listener_slot_new((AsyncListenerSlot *)(AsyncListenerSlot *)(void *)self->lock_obj);
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(void *)self->event_flg));
    self->rx_mutex = NULL;
    self->tx_mutex = NULL;
    self->registry = NULL;
    if (self->rx_size != 0) {
      void *mtx;
      int i;
      self->rx_buf = (uint8_t *)(uintptr_t)heap_alloc_2((int)self->rx_size);
      mtx = heap_alloc((void *)8);
      if (mtx != NULL) {
        rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)mtx));
      }
      self->rx_mutex = (uint32_t *)mtx;
      rtos_mutex_create_auto((RtosMutex *)(void *)mtx, 1, 0x1f);
      for (i = 0; i < (int)self->rx_size; i++) {
        self->rx_buf[i] = 0;
      }
    }
    if (self->tx_size != 0) {
      void *mtx;
      int i;
      self->tx_buf = (uint8_t *)(uintptr_t)heap_alloc_2((int)self->tx_size);
      mtx = heap_alloc((void *)8);
      if (mtx != NULL) {
        rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)mtx));
      }
      self->tx_mutex = (uint32_t *)mtx;
      rtos_mutex_create_auto((RtosMutex *)(void *)mtx, 1, 0x1f);
      for (i = 0; i < (int)self->tx_size; i++) {
        self->tx_buf[i] = 0;
      }
    }
    self->registry = cpucom_registry_get_instance();
  }
  return self;
}

/* @k10d cpucom_ch_base_delete @ 0x1046513e
 * name: verified (structural evidence: stores vtable 0x105a7bf0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a7bf0 (vtable 0x105a7bf0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a7bf0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_ch_base_delete(CpucomChannelBase *self, uint flags)
{
  if (self != NULL) {
    self->vtable = 0x105a7bf0u/*ROM*/;
    self->reply_vtable = 0x105a7c80u/*ROM*/;
    rtos_event_flag_delete((RtosEventFlag *)(void *)((cls_105a2af8 *)(void *)self->event_flg), 2);
    async_listener_slot_delete((AsyncListenerSlot *)(AsyncListenerSlot *)(void *)self->lock_obj, 2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)((cls_1059e478 *)(void *)&self->reply_vtable), 0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)(void *)self), 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_ch_base_get_rx_buf @ 0x104651a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
uint8_t *cpucom_ch_base_get_rx_buf(CpucomChannelBase *self)
{
  return self->rx_buf;
}

/* @k10d cpucom_ch_base_register_cmd @ 0x104651ae
 * name: verified (structural evidence: d313: settings manager init calls it for the 25 letter codes; registry snapshot (0x80048318) shows the context under each)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Register this context in its CPUCOM response registry under one reply code (via
 *   0x104652d8).
 * summary:
 *   VERIFIED: d313: settings manager init calls it for the 25 letter codes; registry
 *   snapshot (0x80048318) shows the context under each
 * @end */
uint32_t cpucom_ch_base_register_cmd(CpucomChannelBase *self, int cmd_byte)
{
  if (self->registry == NULL) {
    return 0;
  }
  return cpucom_registry_add(self->registry, cmd_byte, self);
}

/* @k10d cpucom_ch_base_submit_msg @ 0x104651cc
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the CPUCOM reply code stored at offset 0x44 of the transaction context, or 0 if
 *   none is set.
 * summary:
 *   Reads the integer at param_1+0x44. If it is zero, returns 0. Otherwise passes that
 *   value to cpucom_registry_submit_tx and returns the result. Given the module context
 *   (cpucom_spi_driver) and the neighboring verified function cpucom_ch_base_register_cmd which
 *   registers a context under a reply code, this function likely retrieves or validates the
 *   registered reply code for a transaction context.
 * @end */
uint32_t cpucom_ch_base_submit_msg(CpucomChannelBase *self, CpucomMsg *msg)
{
  if (self->registry == NULL) {
    return 0;
  }
  return cpucom_registry_submit_tx(self->registry, msg);
}

/* @k10d cpucom_ch_base_stub_zero_a @ 0x104651e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
uint32_t cpucom_ch_base_stub_zero_a(void)
{
  return 0;
}

/* @k10d cpucom_ch_base_stub_zero_b @ 0x104651ec
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 142_cpucom_spi_driver (address-natural: after cpucom_ch_base_stub_zero_a 0x104651e8)
 * purpose:
 *   Reached from the candidate only through 4 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cpucom_ch_base_stub_zero_b(void)
{
  return 0;
}

/* @k10d cpucom_ch_base_noop_stub @ 0x104651f0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 142_cpucom_spi_driver (address-natural: after cpucom_ch_base_stub_zero_a 0x104651e8)
 * purpose:
 *   Reached from the candidate only through 5 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cpucom_ch_base_noop_stub(uint32_t arg)
{
  return arg;
}

/* @k10d cpucom_ch_base_pack_u16 @ 0x10465228
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Combines a high byte (param_3) and a low byte (param_2) into a single 16-bit value.
 * summary:
 *   The function performs a simple bit-shift and OR operation to construct a 16-bit integer
 *   from two 8-bit inputs. It is located in the cpucom_spi_driver module, likely used to
 *   format command or status words for SPI communication with the companion chip. No other
 *   functions are called.
 * @end */
ushort cpucom_ch_base_pack_u16(CpucomChannelBase *self, ushort lo, short hi)
{
  (void)self;
  return (ushort)((hi << 8) | lo);
}

/* @k10d cpucom_ch_base_pack_u32_words @ 0x10465232
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
uint cpucom_ch_base_pack_u32_words(CpucomChannelBase *self, uint lo, int hi)
{
  (void)self;
  return ((uint)hi << 16) | lo;
}

/* @k10d cpucom_ch_base_pack_u32_bytes @ 0x1046523a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
uint cpucom_ch_base_pack_u32_bytes(CpucomChannelBase *self, uint b0, int b1, int b2, uint8_t b3)
{
  (void)self;
  return ((uint)b3 << 24) | ((uint)b2 << 16) | ((uint)b1 << 8) | b0;
}

/* @k10d cpucom_ch_base_lock_rx @ 0x1046524e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls call_kernel_with_short_id on the pointer stored at offset 0x3c of the object if
 *   it is non-null.
 * summary:
 *   Reads the 4-byte value at offset 0x3c of param_1. If it is not zero, it passes that
 *   value as the first argument to call_kernel_with_short_id. The function returns void.
 *   The specific role of call_kernel_with_short_id is not provided, so the exact nature of
 *   the operation (free, close, destroy) is unknown.
 * @end */
void cpucom_ch_base_lock_rx(CpucomChannelBase *self)
{
  if (self->rx_mutex != NULL) {
    rtos_mutex_lock((RtosMutex *)(void *)self->rx_mutex);
  }
}

/* @k10d cpucom_ch_base_unlock_rx @ 0x10465264
 * name: model (proposed by the local model from the decompile, confidence 0.72)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Frees the object pointer stored at offset 0x3c of the given context if it is non-null.
 * summary:
 *   Reads a pointer from offset 0x3c of param_1 and, if non-zero, passes it to
 *   check_kernel_call_success_10459d88 (likely a deallocator or release routine). The
 *   function is called from several shared virtual method slots in the cpucom_spi_driver
 *   module, suggesting it is a default cleanup/teardown step for a transaction or context
 *   object. No other side effects are visible.
 * @end */
void cpucom_ch_base_unlock_rx(CpucomChannelBase *self)
{
  if (self->rx_mutex != NULL) {
    rtos_mutex_unlock((RtosMutex *)(void *)self->rx_mutex);
  }
}

/* @k10d cpucom_ch_base_lock_tx @ 0x1046527a
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Releases the CPUCOM transaction context pointer stored at offset 0x40 of the given
 *   object.
 * summary:
 *   Checks if the pointer at param_1+0x40 is non-NULL and, if so, passes it to
 *   call_kernel_with_short_id. Given the module is cpucom_spi_driver and the caller
 *   cpucom_ctx_resubmit deals with transaction contexts, this function likely frees or
 *   invalidates a CPUCOM transaction context. The callee call_kernel_with_short_id is not
 *   named, but its role as a deallocator or cleanup routine is implied by the pattern.
 * @end */
void cpucom_ch_base_lock_tx(CpucomChannelBase *self)
{
  if (self->tx_mutex != NULL) {
    rtos_mutex_lock((RtosMutex *)(void *)self->tx_mutex);
  }
}

/* @k10d cpucom_ch_base_unlock_tx @ 0x10465290
 * name: model (proposed by the local model from the decompile, confidence 0.62)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Releases the object pointer stored at offset 0x40 of a CPUCOM transaction context if it
 *   is non-null.
 * summary:
 *   Reads the pointer at param_1+0x40 and, if non-zero, passes it to
 *   check_kernel_call_success_10459d88. It is called from cpucom_ctx_resubmit and several
 *   virtual slots of cls_105a7994 in the cpucom_spi_driver module, consistent with
 *   releasing a held reference or sub-object during context teardown or re-submission. The
 *   callee check_kernel_call_success_10459d88 is not yet named, so the exact deallocation
 *   semantics are inferred from the null-check-and-call pattern.
 * @end */
void cpucom_ch_base_unlock_tx(CpucomChannelBase *self)
{
  if (self->tx_mutex != NULL) {
    rtos_mutex_unlock((RtosMutex *)(void *)self->tx_mutex);
  }
}
