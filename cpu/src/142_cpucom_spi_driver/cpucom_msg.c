/* CpucomMsg (12 methods) — Companion CPUCOM TX/RX message descriptor. */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_msg.h"

/* @k10d cpucom_msg_new @ 0x10465504
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed alloc_init_request_context)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Allocates and initializes a 0x18-byte context structure, optionally with a data buffer
 *   of param_2 bytes.
 * summary:
 *   Allocates a 0x18-byte structure via heap_alloc. Initializes fields at offsets 0, 8,
 *   0x10, and 0x14 to zero, and stores param_2 at offset 0xc. If param_2 is non-zero,
 *   allocates a data buffer of that size via heap_alloc_2 and stores the pointer at offset
 *   4. Returns the context pointer or NULL on allocation failure.
 * @end */
CpucomMsg *cpucom_msg_new(CpucomMsg *self, int data_size)
{
  if ((self != NULL) ||
      (self = (CpucomMsg *)heap_alloc((void *)sizeof(CpucomMsg)), self != NULL)) {
    self->cmd = 0;
    self->data_ptr = NULL;
    self->data_len = 0;
    self->owned_size = data_size;
    self->event_id = 0;
    self->reply_ctx = NULL;
    if (data_size != 0) {
      self->data_ptr = (void *)(uintptr_t)heap_alloc_2(data_size);
    }
  }
  return self;
}

/* @k10d cpucom_msg_delete @ 0x10465554
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Optionally releases an object stored at offset 0x4 of a struct and frees the struct
 *   itself when bit 0 of the flags is set.
 * summary:
 *   Takes a struct pointer and a flags word. If the pointer is non-NULL and the fields at
 *   offsets 0x4 and 0xc are non-zero, it calls heap_free_2 on the value at offset 0x4. If
 *   bit 0 of the flags is set, it calls heap_free on the struct pointer. The caller
 *   cpucom_irq15_task_delete uses this to destroy a member and free the object, consistent with
 *   a generic cleanup routine.
 * @end */
void cpucom_msg_delete(CpucomMsg *self, uint flags)
{
  if (self != NULL) {
    if ((self->owned_size != 0) && (self->data_ptr != NULL)) {
      heap_free_2((cls_105c0074 *)self->data_ptr);
    }
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_msg_set_cmd @ 0x1046558e
 * name: verified (structural evidence: d313: every CPUCOM request builder passes its command byte (from its ROM table) here; TX byte 0 of the next transfer equals it)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Set the command byte of an outgoing CPUCOM message.
 * summary:
 *   VERIFIED: d313: every CPUCOM request builder passes its command byte (from its ROM
 *   table) here; TX byte 0 of the next transfer equals it
 * @end */
void cpucom_msg_set_cmd(CpucomMsg *self, uint8_t cmd_byte)
{
  self->cmd = cmd_byte;
}

/* @k10d cpucom_msg_get_cmd @ 0x10465592
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed get_first_byte_of_buffer)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the first byte of the provided buffer.
 * summary:
 *   The function takes a pointer to a byte array and returns the value at offset 0. It is a
 *   trivial accessor used within the CPUCOM SPI driver module, likely to retrieve the first
 *   byte of a command or response buffer. No side effects or complex logic are present.
 * @end */
uint8_t cpucom_msg_get_cmd(CpucomMsg *self)
{
  return self->cmd;
}

/* @k10d cpucom_msg_set_data_ptr @ 0x10465596
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Stores param_2 into the second pointer field of a structure if the fourth field is
 *   zero.
 * summary:
 *   Checks if the integer at offset 0xc of the structure pointed to by param_1 is zero. If
 *   it is, writes param_2 to offset 4 and returns true. Returns false if the field at
 *   offset 0xc was non-zero. The specific role of the structure fields is not determinable
 *   from the code alone.
 * @end */
bool cpucom_msg_set_data_ptr(CpucomMsg *self, void *data_ptr)
{
  bool can_set = (self->owned_size == 0);
  if (can_set) {
    self->data_ptr = data_ptr;
  }
  return can_set;
}

/* @k10d cpucom_msg_get_data_ptr @ 0x104655aa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns a pointer to the data field of a CPUCOM message structure.
 * summary:
 *   The function takes a pointer to a CPUCOM message object and returns the value stored at
 *   offset 4. Given the module context (cpucom_spi_driver) and the neighboring function
 *   cpucom_msg_set_cmd which sets the command byte, this function likely retrieves the data
 *   pointer or payload field of the message structure. It is called by cpucom_spi_xfer to
 *   access the message data during SPI transfer.
 * @end */
void *cpucom_msg_get_data_ptr(CpucomMsg *self)
{
  return self->data_ptr;
}

/* @k10d cpucom_msg_set_data_len @ 0x104655b0
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed store_value_at_offset_eight)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes the second argument into the fourth word (offset 8) of the structure pointed to
 *   by the first argument.
 * summary:
 *   The function performs a single 32-bit store to `*(param_1 + 8)`. It has no callees and
 *   no internal logic to determine the semantic role of the field. While the module context
 *   suggests it is part of a transaction context, the specific meaning of the field at
 *   offset 8 is not verifiable from this function's code alone.
 * @end */
void cpucom_msg_set_data_len(CpucomMsg *self, uint32_t data_len)
{
  self->data_len = data_len;
}

/* @k10d cpucom_msg_get_data_len @ 0x104655b6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the data pointer field (offset 8) of a CPUCOM message structure.
 * summary:
 *   A simple accessor that takes a pointer to a CPUCOM message object and returns the
 *   32-bit value stored at offset 8. It is called by cpucom_spi_xfer and other functions in
 *   the cpucom_spi_driver module, likely to retrieve the payload buffer pointer for SPI
 *   transfers. No side effects.
 * @end */
uint32_t cpucom_msg_get_data_len(CpucomMsg *self)
{
  return self->data_len;
}

/* @k10d cpucom_msg_set_reply_ctx @ 0x104655bc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Stores param_2 into the field at offset 0x14 of the object pointed to by param_1.
 * summary:
 *   A trivial setter that writes the second argument into a fixed offset (0x14) of the
 *   first argument's structure. It has no callees and no other side effects. The specific
 *   meaning of the field at 0x14 cannot be determined from this function alone, though it
 *   resides in the cpucom_spi_driver module.
 * @end */
void cpucom_msg_set_reply_ctx(CpucomMsg *self, void *reply_ctx)
{
  self->reply_ctx = reply_ctx;
}

/* @k10d cpucom_msg_get_reply_ctx @ 0x104655c2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
void *cpucom_msg_get_reply_ctx(CpucomMsg *self)
{
  return self->reply_ctx;
}

/* @k10d cpucom_msg_set_event_id @ 0x104655c8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a 32-bit value into the memory location at offset 0x10 of the object pointed to
 *   by param_1.
 * summary:
 *   The function performs a single store operation, placing param_2 into the memory address
 *   calculated as param_1 + 0x10. It has no callees and no other side effects. While
 *   located in the cpucom_spi_driver module, the function itself contains no specific
 *   CPUCOM identifiers or logic, making the specific role of this field (e.g., length,
 *   status, or data pointer) undeterminable from the code alone.
 * @end */
void cpucom_msg_set_event_id(CpucomMsg *self, uint32_t event_id)
{
  self->event_id = event_id;
}

/* @k10d cpucom_msg_get_event_id @ 0x104655ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
uint32_t cpucom_msg_get_event_id(CpucomMsg *self)
{
  return self->event_id;
}
