/* CpucomRegistry (9 methods) — Companion CPUCOM command-byte dispatch registry. */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_registry.h"
#include "cpucom_task6.h"
#include "console_uart.h"

/* @k10d cpucom_static_init @ 0x10464a6a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies two 32-bit constants from ROM into two adjacent SDRAM locations.
 * summary:
 *   The function performs two simple memory assignments, loading 32-bit values from ROM
 *   addresses 0x105a7a3d and 0x105a7a41 into SDRAM addresses 0x80048310 and 0x80048314. It
 *   has no callees and no other side effects. The specific role of these constants or the
 *   SDRAM locations is not determinable from the pseudocode alone.
 * @end */
uint32_t cpucom_static_init(uint32_t arg)
{
  _DAT_80048310/*SDRAM*/ = (uint)DAT_105a7a3d[0]/*ROM*/;
  _DAT_80048314/*SDRAM*/ = (uint)DAT_105a7a41/*ROM*/;
  return arg;
}

/* @k10d cpucom_registry_get_instance @ 0x104652a6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns a pointer to a static CPUCOM context, initializing it once on first call.
 * summary:
 *   Checks the global flag iRam8004871c; if zero, sets it to 1 and calls two unnamed
 *   initializers (cpucom_registry_new on the context at 0x80048318 and
 *   prepend_to_singly_linked_list on 0x8000fe64). Always returns the address 0x80048318.
 *   The caller cpucom_ch_base_new uses this to obtain a base context for
 *   CPUCOM transactions.
 * @end */
CpucomRegistry *cpucom_registry_get_instance(void)
{
  if (iRam8004871c == 0) {
    iRam8004871c = 1;
    cpucom_registry_new((CpucomRegistry *)0x80048318/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8000fe64/*SDRAM*/);
  }
  return (CpucomRegistry *)0x80048318/*SDRAM*/;
}

/* @k10d cpucom_registry_add @ 0x104652d8
 * name: verified (structural evidence: d313: decompile (registry[code] = ctx when < 0xff and free))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Store a context in a 255-entry response registry slot if empty.
 * summary:
 *   VERIFIED: d313: decompile (registry[code] = ctx when < 0xff and free)
 * @end */
uint32_t cpucom_registry_add(CpucomRegistry *self, int cmd_byte, void *channel)
{
  if ((cmd_byte < 0xff) && (self->handlers[cmd_byte] == NULL)) {
    self->handlers[cmd_byte] = channel;
    return 1;
  }
  return 0;
}

/* @k10d cpucom_registry_dispatch_rx @ 0x104652f4
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_cpucom_response)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Extracts a reply code from a response buffer and invokes the registered handler for
 *   that code.
 * summary:
 *   Calls cpucom_msg_get_cmd to extract an identifier from param_2. Uses
 *   cpucom_registry_lookup to find the corresponding context object. If found, performs a
 *   virtual call to slot 14 (offset 0x74) of the context's vtable, passing the context and
 *   the response buffer. Returns the handler's result or 0 if no handler is registered.
 * @end */
uint32_t cpucom_registry_dispatch_rx(CpucomRegistry *self, CpucomMsg *msg)
{
  int cmd_byte = (int)cpucom_msg_get_cmd(msg);
  int *channel = (int *)cpucom_registry_lookup(self, cmd_byte);
  if (channel == NULL) {
    return 0;
  }
  {
    const vtbl_entry *vt = *(const vtbl_entry *const *)channel;
    return vt[14].fn((uint8_t *)channel + vt[14].adj, msg);
  }
}

/* @k10d cpucom_registry_submit_tx @ 0x10465330
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls the handler stored at offset 0x400 of the context if present.
 * summary:
 *   Checks if the pointer at param_1 + 0x400 is NULL. If not, it calls
 *   cpucom_repost_request with that pointer and the current r5 register, returning the
 *   result. If NULL, it returns 0. This acts as a dispatcher for a specific handler slot
 *   within a context structure.
 * @end */
uint32_t cpucom_registry_submit_tx(CpucomRegistry *self, CpucomMsg *msg)
{
  if (self->transport == NULL) {
    return 0;
  }
  return cpucom_repost_request(self->transport, msg);
}

/* @k10d cpucom_registry_lookup @ 0x1046534e
 * name: verified (structural evidence: d313: decompile; used by the response dispatcher 0x104652f4 with msg[0])
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Return the context registered for a reply code (0 if none).
 * summary:
 *   VERIFIED: d313: decompile; used by the response dispatcher 0x104652f4 with msg[0]
 * @end */
void *cpucom_registry_lookup(CpucomRegistry *self, int cmd_byte)
{
  if (cmd_byte < 0xff) {
    return self->handlers[cmd_byte];
  }
  return NULL;
}

/* @k10d cpucom_registry_dump_cmd05 @ 0x10465366
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Checks a reply code from a context and, if it equals 5, invokes a helper three times
 *   with extracted fields.
 * summary:
 *   The function calls cpucom_msg_get_cmd to retrieve a code from param_2. If the code
 *   is 5, it extracts additional fields using cpucom_msg_get_data_ptr and
 *   cpucom_msg_get_cmd, calls cpucom_msg_get_data_len, and then invokes
 *   console_printf three times with different constant addresses (0x105a7c98, 0x105a7ca8,
 *   0x105a7cb0) and the extracted data. This pattern suggests handling a specific type of
 *   response or event, likely dispatching to a handler registered for that reply code.
 * @end */
void cpucom_registry_dump_cmd05(CpucomRegistry *self, CpucomMsg *msg, void *arg2, void *arg3)
{
  (void)self;
  if (cpucom_msg_get_cmd(msg) == 5) {
    const uint8_t *data = (const uint8_t *)cpucom_msg_get_data_ptr(msg);
    void *val = (void *)(uintptr_t)cpucom_msg_get_cmd(msg);
    cpucom_msg_get_data_len(msg);
    console_printf((void *)0x105a7c98/*ROM*/, val, arg2, arg3);
    val = (void *)(uintptr_t)data[2];
    console_printf((void *)0x105a7ca8/*ROM*/, val, arg2, arg3);
    console_printf((void *)0x105a7cb0/*ROM*/, val, arg2, arg3);
  }
}

/* @k10d cpucom_registry_dump_lens_pkt @ 0x104653d2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Routes a payload to a handler when a two-byte code field matches 0x46 or 0x48.
 * summary:
 *   Reads a code from param_2 via cpucom_msg_get_cmd and checks it against 0x46 or 0x48.
 *   On match, it fetches a payload pointer (cpucom_msg_get_data_ptr) and length
 *   (cpucom_msg_get_data_len), then iterates the payload bytes in groups of three,
 *   calling console_printf with rodata addresses 0x105a7cb4, 0x105a7cc4, and 0x105a7ccc
 *   along with param_3 and param_4. The function acts as a conditional dispatcher for
 *   specific response codes.
 * @end */
void cpucom_registry_dump_lens_pkt(CpucomRegistry *self, CpucomMsg *msg, void *arg2, void *arg3)
{
  uint8_t cmd = cpucom_msg_get_cmd(msg);
  (void)self;
  if ((cmd == 0x46) || (cpucom_msg_get_cmd(msg) == 0x48)) {
    const uint8_t *data = (const uint8_t *)cpucom_msg_get_data_ptr(msg);
    void *last_val = (void *)(uintptr_t)cpucom_msg_get_cmd(msg);
    int len = (int)cpucom_msg_get_data_len(msg);
    int i;
    console_printf((void *)0x105a7cb4/*ROM*/, last_val, arg2, arg3);
    for (i = 0; i < len; i++) {
      last_val = (void *)(uintptr_t)data[i];
      console_printf((void *)0x105a7cc4/*ROM*/, last_val, arg2, arg3);
    }
    console_printf((void *)0x105a7ccc/*ROM*/, last_val, arg2, arg3);
  }
}

/* @k10d cpucom_registry_new @ 0x104654a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
void cpucom_registry_new(CpucomRegistry *self)
{
  if ((self != NULL) ||
      (self = (CpucomRegistry *)heap_alloc((void *)sizeof(CpucomRegistry)), self != NULL)) {
    int i;
    self->transport = NULL;
    for (i = 0; i < 256; i++) {
      self->handlers[i] = NULL;
    }
  }
}

/* @k10d cpucom_registry_delete @ 0x104654ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
void cpucom_registry_delete(CpucomRegistry *self, uint flags)
{
  if ((self != NULL) && ((flags & 1u) != 0)) {
    heap_free(self);
  }
}
