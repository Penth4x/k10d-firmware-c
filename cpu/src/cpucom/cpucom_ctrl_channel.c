/* CpucomCtrlChannel (cls_105a7230, 0xe4 B, 25 methods) — Companion CPUCOM Control Command Channel (0x70..0x7f). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_mutex.h"
#include "cpucom_msg.h"
#include "cpucom_channel_base.h"
#include "cpucom_ctrl_channel.h"
#include "async_listener_slot.h"

/* @k10d cpucom_ctrl_channel_new @ 0x10460fe2
 * name: verified (structural evidence: heap_alloc(0xe4) when NULL; stores vtable 0x105a7230; returns param_1)
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a7230 (vtable 0x105a7230, 0xe4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xe4) when NULL; stores vtable 0x105a7230; returns param_1
 * @end */
CpucomCtrlChannel *cpucom_ctrl_channel_new(CpucomCtrlChannel *self)
{
  if ((self != NULL) ||
      (self = (CpucomCtrlChannel *)heap_alloc((void *)sizeof(CpucomCtrlChannel)), self != NULL)) {
    int ch;
    int slot;
    cpucom_ch_base_new((CpucomChannelBase *)(uintptr_t)((uint32_t *)(void *)self), 0x100, 0x100);
    self->vtable = 0x105a7230u/*ROM*/;
    self->reply_vtable = 0x105a72c0u/*ROM*/;
    rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)(void *)self->sub_obj));
    self->busy_flag = 0;
    self->flag = 0;
    for (ch = 0; ch < 9; ch++) {
      for (slot = 0; slot < 4; slot++) {
        self->listeners[ch][slot] = (int *)0x0;
      }
    }
  }
  return self;
}

/* @k10d cpucom_ctrl_channel_delete @ 0x10461066
 * name: verified (structural evidence: stores vtable 0x105a7230 to *this; heap_free(this) under (param_2 & 1))
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a7230 (vtable 0x105a7230): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a7230 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_ctrl_channel_delete(CpucomCtrlChannel *self, uint flags)
{
  if (self != NULL) {
    self->vtable = 0x105a7230u/*ROM*/;
    self->reply_vtable = 0x105a72c0u/*ROM*/;
    rtos_mutex_delete((RtosMutex *)(void *)(uintptr_t)((char *)(void *)self->sub_obj), 2);
    cpucom_ch_base_delete((CpucomChannelBase *)(uintptr_t)((cls_105a7bf0 *)(void *)self), 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_ctrl_register_cmds @ 0x104610b4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling a base virtual method and registering six CPU command
 *   bytes in pairs.
 * summary:
 *   The function first invokes cpucom_ch_base_init (virtual slot 2 of the base class)
 *   and forward_three_args_to_helper_10459d64 on a sub-structure at offset 0x48. It then
 *   iterates twice, reading three bytes from a static table at 0x105a71f8 and registering
 *   each as a CPU command via cpucom_ch_base_register_cmd. This appears to be an initialization
 *   routine for a class that communicates with the companion chip (PRIME DSP) over the SPI-
 *   like CPUCOM interface.
 * @end */
void cpucom_ctrl_register_cmds(CpucomCtrlChannel *self)
{
  int i;
  cpucom_ch_base_init((CpucomChannelBase *)(uintptr_t)(self));
  rtos_mutex_create_auto((RtosMutex *)(void *)(uintptr_t)((char *)(void *)self->sub_obj), 1, 0x1f);
  for (i = 0; i < 9; i++) {
    cpucom_ch_base_register_cmd((CpucomChannelBase *)(uintptr_t)(self), (uint)*(byte *)(i * 2 + 0x105a71f8/*ROM*/));
  }
}

/* @k10d cpucom_ctrl_cmd_0x70 @ 0x1046111e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 137_settings_manager (unit names are model-proposed)
 * @end */
uint32_t cpucom_ctrl_cmd_0x70(CpucomCtrlChannel *self, void *reply_ctx, uint32_t payload_ptr)
{
  uint32_t ret = 0;
  if (async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)self->lock_obj, reply_ctx)) {
    void *tx_msg = self->tx_msg;
    cpucom_msg_set_bytes(self, (void *)(uintptr_t)payload_ptr, (int)bRam105a71d9);
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), uRam105a71d8);
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)bRam105a71d9);
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(cpucom_get_tx_buf(self)));
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(reply_ctx));
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x1040001);
    ret = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    async_listener_slot_detach((AsyncListenerSlot *)(AsyncListenerSlot *)self->lock_obj);
  }
  return ret;
}

/* @k10d cpucom_ctrl_cmd_0x71 @ 0x104611e2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Conditionally sends a series of commands and data to the companion chip via the CPUCOM
 *   interface.
 * summary:
 *   The function first checks a condition using set_pointer_and_clear_flag. If true, it
 *   configures the CPUCOM command register (DAT_105a71da) and sends a sequence of data
 *   packets using cpucom_msg_set_data_len, cpucom_msg_set_data_ptr,
 *   cpucom_msg_set_reply_ctx, and cpucom_msg_set_event_id. It then calls
 *   cpucom_ch_base_submit_msg to process the result and delete_signal_semaphore to finalize
 *   the state. The object pointer param_1 is used to access CPUCOM control structures and
 *   invoke a virtual method.
 * @end */
uint32_t cpucom_ctrl_cmd_0x71(CpucomCtrlChannel *self, void *reply_ctx)
{
  uint32_t ret = 0;
  if (async_listener_slot_attach((AsyncListenerSlot *)self->lock_obj, reply_ctx)) {
    void *tx_msg = self->tx_msg;
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), DAT_105a71da/*ROM*/);
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)DAT_105a71db/*ROM*/);
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(cpucom_get_tx_buf(self)));
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(reply_ctx));
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x1040002);
    ret = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    async_listener_slot_detach((AsyncListenerSlot *)self->lock_obj);
  }
  return ret;
}

/* @k10d cpucom_ctrl_cmd_0x72 @ 0x10461286
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sends a sequence of commands to the companion chip via CPUCOM after a pre-check
 *   succeeds.
 * summary:
 *   The function first calls set_pointer_and_clear_flag to validate or prepare state. If
 *   successful, it invokes cpucom_msg_set_cmd to set a command, followed by a series of
 *   calls (cpucom_msg_set_data_len, cpucom_msg_set_data_ptr,
 *   cpucom_msg_set_reply_ctx, cpucom_msg_set_event_id) that appear to transmit data
 *   or status to the companion chip. It concludes by calling cpucom_ch_base_submit_msg and
 *   delete_signal_semaphore, likely to finalize the transaction or update internal state.
 * @end */
uint32_t cpucom_ctrl_cmd_0x72(CpucomCtrlChannel *self, void *reply_ctx)
{
  uint32_t ret = 0;
  if (async_listener_slot_attach((AsyncListenerSlot *)self->lock_obj, reply_ctx)) {
    void *tx_msg = self->tx_msg;
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), DAT_105a71dc/*ROM*/);
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)DAT_105a71dd/*ROM*/);
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(cpucom_get_tx_buf(self)));
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(reply_ctx));
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x1040003);
    ret = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    async_listener_slot_detach((AsyncListenerSlot *)self->lock_obj);
  }
  return ret;
}

/* @k10d cpucom_ctrl_cmd_0x73 @ 0x1046132a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sends a sequence of commands and data to the companion chip via the CPUCOM interface.
 * summary:
 *   The function first calls an unknown check function (set_pointer_and_clear_flag). If the
 *   check passes, it sets a command via cpucom_msg_set_cmd, then calls a series of
 *   functions (cpucom_msg_set_data_len, cpucom_msg_set_data_ptr,
 *   cpucom_msg_set_reply_ctx, cpucom_msg_set_event_id) that appear to transmit data
 *   and status to the companion chip. It also performs a virtual call on the object pointed
 *   to by param_1. Finally, it calls cpucom_ch_base_submit_msg and delete_signal_semaphore,
 *   likely for cleanup or state update.
 * @end */
uint32_t cpucom_ctrl_cmd_0x73(CpucomCtrlChannel *self, void *reply_ctx)
{
  uint32_t ret = 0;
  if (async_listener_slot_attach((AsyncListenerSlot *)self->lock_obj, reply_ctx)) {
    void *tx_msg = self->tx_msg;
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), DAT_105a71de/*ROM*/);
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)DAT_105a71df/*ROM*/);
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(cpucom_get_tx_buf(self)));
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(reply_ctx));
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x1040004);
    ret = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    async_listener_slot_detach((AsyncListenerSlot *)self->lock_obj);
  }
  return ret;
}

/* @k10d cpucom_ctrl_cmd_0x74 @ 0x104613ce
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sends a command sequence to the companion chip via CPUCOM if a pre-check passes.
 * summary:
 *   Calls set_pointer_and_clear_flag to validate state. If true, sets a command via
 *   cpucom_msg_set_cmd, then invokes a series of FUN_104655xx functions to transmit data
 *   and parameters. Finally calls cpucom_ch_base_submit_msg and delete_signal_semaphore to
 *   finalize the operation.
 * @end */
uint32_t cpucom_ctrl_cmd_0x74(CpucomCtrlChannel *self, void *reply_ctx)
{
  uint32_t ret = 0;
  if (async_listener_slot_attach((AsyncListenerSlot *)self->lock_obj, reply_ctx)) {
    void *tx_msg = self->tx_msg;
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), DAT_105a71e0/*ROM*/);
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)DAT_105a71e1/*ROM*/);
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(cpucom_get_tx_buf(self)));
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(reply_ctx));
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x1040005);
    ret = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    async_listener_slot_detach((AsyncListenerSlot *)self->lock_obj);
  }
  return ret;
}

/* @k10d cpucom_ctrl_cmd_0x75 @ 0x10461472
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sends a sequence of commands to the companion chip via CPUCOM after a precondition
 *   check.
 * summary:
 *   Checks a condition using set_pointer_and_clear_flag. If true, it sets a command via
 *   cpucom_msg_set_cmd, then calls a series of functions (cpucom_msg_set_data_len,
 *   cpucom_msg_set_data_ptr, cpucom_msg_set_reply_ctx, cpucom_msg_set_event_id)
 *   that appear to transmit data or status to the companion chip. It finishes by calling
 *   cpucom_ch_base_submit_msg and delete_signal_semaphore.
 * @end */
uint32_t cpucom_ctrl_cmd_0x75(CpucomCtrlChannel *self, void *reply_ctx)
{
  uint32_t ret = 0;
  if (async_listener_slot_attach((AsyncListenerSlot *)self->lock_obj, reply_ctx)) {
    void *tx_msg = self->tx_msg;
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), DAT_105a71e2/*ROM*/);
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)DAT_105a71e3/*ROM*/);
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(cpucom_get_tx_buf(self)));
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(reply_ctx));
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x1040006);
    ret = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    async_listener_slot_detach((AsyncListenerSlot *)self->lock_obj);
  }
  return ret;
}

/* @k10d cpucom_ctrl_cmd_0x76 @ 0x10461516
 * name: model (proposed by the local model from the decompile, confidence 0.50)
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Conditionally sends a command sequence to a channel object and returns a result value.
 * summary:
 *   Checks a condition via set_pointer_and_clear_flag. If true, sets a command on the
 *   object at param_1[6] using a global value, calls a virtual method on the main object,
 *   and invokes several helper functions (cpucom_msg_set_data_len, cpucom_msg_set_data_ptr,
 *   cpucom_msg_set_reply_ctx, cpucom_msg_set_event_id) that likely handle
 *   transmission and status updates. Finally, calls cpucom_ch_base_submit_msg to retrieve a
 *   result and delete_signal_semaphore to update state.
 * @end */
uint32_t cpucom_ctrl_cmd_0x76(CpucomCtrlChannel *self, void *reply_ctx)
{
  uint32_t ret = 0;
  if (async_listener_slot_attach((AsyncListenerSlot *)self->lock_obj, reply_ctx)) {
    void *tx_msg = self->tx_msg;
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), uRam105a71e4);
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)bRam105a71e5);
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(cpucom_get_tx_buf(self)));
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(reply_ctx));
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x1040007);
    ret = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    async_listener_slot_detach((AsyncListenerSlot *)self->lock_obj);
  }
  return ret;
}

/* @k10d cpucom_ctrl_cmd_0x7f @ 0x104615ba
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sends a sequence of command and data bytes to the companion chip via the CPUCOM
 *   interface.
 * summary:
 *   The function first checks a condition using set_pointer_and_clear_flag. If true, it
 *   configures the CPUCOM command register (param_1[6]) with a value from DAT_105a71f6,
 *   then calls a series of functions (cpucom_msg_set_data_len, cpucom_msg_set_data_ptr,
 *   cpucom_msg_set_reply_ctx, cpucom_msg_set_event_id) that appear to write data or
 *   status to the companion chip. It concludes by calling cpucom_ch_base_submit_msg and
 *   potentially delete_signal_semaphore if the result is zero.
 * @end */
int cpucom_ctrl_cmd_0x7f(CpucomCtrlChannel *self, void *reply_ctx)
{
  int ret = 0;
  if (async_listener_slot_attach((AsyncListenerSlot *)self->lock_obj, reply_ctx)) {
    void *tx_msg = self->tx_msg;
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), DAT_105a71f6/*ROM*/);
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)DAT_105a71f7/*ROM*/);
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(cpucom_get_tx_buf(self)));
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(reply_ctx));
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x1040010);
    ret = (int)cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    if (ret == 0) {
      async_listener_slot_detach((AsyncListenerSlot *)self->lock_obj);
    }
  }
  return ret;
}

/* @k10d cpucom_ctrl_cmd_0x77 @ 0x10461662
 * name: verified (ROM-verified: CPUCOM control command 0x77, RTOS evt 0x1040008)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Sends CPUCOM control command 0x77 to the companion chip. Configures command register,
 *   sends command byte, retrieves virtual method result, and transmits status word 0x1040008.
 * @end */
uint32_t cpucom_ctrl_cmd_0x77(CpucomCtrlChannel *self, void *reply_ctx)

{
  bool bval2;
  void *tx_msg;
  uint32_t ret;
  
  bval2 = async_listener_slot_attach((AsyncListenerSlot *)self->lock_obj, reply_ctx);
  ret = 0;
  if (bval2) {
    tx_msg = self->tx_msg;
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), DAT_105a71e6/*ROM*/);
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)DAT_105a71e7/*ROM*/);
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(cpucom_get_tx_buf(self)));
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(reply_ctx));
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x1040008);
    ret = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    async_listener_slot_detach((AsyncListenerSlot *)self->lock_obj);
  }
  return ret;
}

/* @k10d cpucom_ctrl_cmd_0x78_set_busy @ 0x10461706
 * name: verified (ROM-verified: CPUCOM control command 0x78, sets busy flag +0x50, RTOS evt 0x1040009)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Sends CPUCOM control command 0x78 to the companion chip. Sets busy flag +0x50,
 *   configures command register, sends command byte, retrieves virtual method result,
 *   and transmits status word 0x1040009. Stores reply code in field +0x14.
 * @end */
uint8_t cpucom_ctrl_cmd_0x78_set_busy(CpucomCtrlChannel *self, void *reply_ctx)

{
  bool bval3;
  void *tx_msg;
  uint32_t ret;
  
  bval3 = async_listener_slot_attach((AsyncListenerSlot *)self->lock_obj, reply_ctx);
  if (bval3) {
    tx_msg = self->tx_msg;
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), uRam105a71e8);
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)bRam105a71e9);
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(cpucom_get_tx_buf(self)));
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(reply_ctx));
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x1040009);
    ret = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    self->busy_flag = ret;
    if (self->busy_flag == '\0') {
      async_listener_slot_detach((AsyncListenerSlot *)self->lock_obj);
    }
  }
  return self->busy_flag;
}

/* @k10d cpucom_ctrl_get_busy_flag @ 0x104617b2
 * name: verified (ROM-verified: get busy flag +0x50)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Returns the busy flag byte at offset +0x50 of the CPUCOM channel object.
 * @end */
uint8_t cpucom_ctrl_get_busy_flag(CpucomCtrlChannel *self)

{
  return self->busy_flag;
}

/* @k10d cpucom_ctrl_cmd_0x79_set_flag @ 0x104617b8
 * name: verified (ROM-verified: CPUCOM control command 0x79, sets flag +0x51, RTOS evt 0x104000a)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Sends CPUCOM control command 0x79 to the companion chip. Sets flag +0x51,
 *   configures command register, sends command byte, retrieves virtual method result,
 *   and transmits status word 0x104000a. Stores reply code in flag +0x51.
 * @end */
uint8_t cpucom_ctrl_cmd_0x79_set_flag(CpucomCtrlChannel *self, void *reply_ctx)

{
  bool bval3;
  void *tx_msg;
  uint32_t ret;
  
  bval3 = async_listener_slot_attach((AsyncListenerSlot *)self->lock_obj, reply_ctx);
  if (bval3) {
    tx_msg = self->tx_msg;
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), uRam105a71ea);
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)bRam105a71eb);
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(cpucom_get_tx_buf(self)));
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(reply_ctx));
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x104000a);
    ret = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    self->flag = ret;
    if (self->flag == '\0') {
      async_listener_slot_detach((AsyncListenerSlot *)self->lock_obj);
    }
  }
  return self->flag;
}

/* @k10d cpucom_ctrl_cmd_0x7a_set_flag @ 0x10461864
 * name: verified (ROM-verified: CPUCOM control command 0x7a, sets flag +0x51, RTOS evt 0x104000b)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Sends CPUCOM control command 0x7a to the companion chip. Sets flag +0x51,
 *   configures command register, sends command byte, retrieves virtual method result,
 *   and transmits status word 0x104000b. Stores reply code in flag +0x51.
 * @end */
uint8_t cpucom_ctrl_cmd_0x7a_set_flag(CpucomCtrlChannel *self, void *reply_ctx)

{
  bool bval3;
  void *tx_msg;
  uint32_t ret;
  
  bval3 = async_listener_slot_attach((AsyncListenerSlot *)self->lock_obj, reply_ctx);
  if (bval3) {
    tx_msg = self->tx_msg;
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), uRam105a71ec);
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)bRam105a71ed);
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(cpucom_get_tx_buf(self)));
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(reply_ctx));
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x104000b);
    ret = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    self->flag = ret;
    if (self->flag == '\0') {
      async_listener_slot_detach((AsyncListenerSlot *)self->lock_obj);
    }
  }
  return self->flag;
}

/* @k10d cpucom_ctrl_get_flag @ 0x10461910
 * name: verified (ROM-verified: get flag +0x51)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Returns the flag byte at offset +0x51 of the CPUCOM channel object.
 * @end */
uint8_t cpucom_ctrl_get_flag(CpucomCtrlChannel *self)

{
  return self->flag;
}

/* @k10d cpucom_ctrl_cmd_0x7b @ 0x10461916
 * name: verified (ROM-verified: CPUCOM control command 0x7b, RTOS evt 0x104000c)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Sends CPUCOM control command 0x7b to the companion chip. Configures command register,
 *   sends command byte, retrieves virtual method result, and transmits status word 0x104000c.
 * @end */
uint32_t cpucom_ctrl_cmd_0x7b(CpucomCtrlChannel *self, void *reply_ctx)

{
  bool bval2;
  void *tx_msg;
  uint32_t ret;
  
  bval2 = async_listener_slot_attach((AsyncListenerSlot *)self->lock_obj, reply_ctx);
  ret = 0;
  if (bval2) {
    tx_msg = self->tx_msg;
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), DAT_105a71ee/*ROM*/);
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)DAT_105a71ef/*ROM*/);
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(cpucom_get_tx_buf(self)));
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(reply_ctx));
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x104000c);
    ret = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    async_listener_slot_detach((AsyncListenerSlot *)self->lock_obj);
  }
  return ret;
}

/* @k10d cpucom_ctrl_cmd_0x7c @ 0x104619ba
 * name: verified (ROM-verified: CPUCOM control command 0x7c, 1B arg, RTOS evt 0x104000d)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Sends CPUCOM control command 0x7c to the companion chip with a 1-byte argument.
 *   Invokes virtual method slot 9 with boolean from enable, configures command register,
 *   sends command byte, retrieves virtual method result, and transmits status word 0x104000d.
 * @end */
uint32_t cpucom_ctrl_cmd_0x7c(CpucomCtrlChannel *self, void *reply_ctx, int enable)

{
  void *tx_msg;
  uint32_t ret;
  
  cpucom_msg_set_byte(self, 0, enable != 0, 0xff);
  tx_msg = self->tx_msg;
  cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), DAT_105a71f0/*ROM*/);
  cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)DAT_105a71f1/*ROM*/);
  cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(cpucom_get_tx_buf(self)));
  cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(reply_ctx));
  cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x104000d);
  ret = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
  return ret;
}

/* @k10d cpucom_ctrl_cmd_0x7d @ 0x10461a5e
 * name: verified (ROM-verified: CPUCOM control command 0x7d, 1B arg, RTOS evt 0x104000e)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Sends CPUCOM control command 0x7d to the companion chip with a 1-byte argument.
 *   Invokes virtual method slot 9 with boolean from enable, configures command register,
 *   sends command byte, retrieves virtual method result, and transmits status word 0x104000e.
 * @end */
uint32_t cpucom_ctrl_cmd_0x7d(CpucomCtrlChannel *self, void *reply_ctx, int enable)

{
  void *tx_msg;
  uint32_t ret;
  
  cpucom_msg_set_byte(self, 0, enable != 0, 0xff);
  tx_msg = self->tx_msg;
  cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), DAT_105a71f2/*ROM*/);
  cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)DAT_105a71f3/*ROM*/);
  cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(cpucom_get_tx_buf(self)));
  cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(reply_ctx));
  cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x104000e);
  ret = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
  return ret;
}

/* @k10d cpucom_ctrl_cmd_0x7e @ 0x10461b02
 * name: verified (ROM-verified: CPUCOM control command 0x7e, 1B arg, RTOS evt 0x104000f)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Sends CPUCOM control command 0x7e to the companion chip with a 1-byte argument.
 *   Invokes virtual method slot 9 with boolean from enable, configures command register,
 *   sends command byte, retrieves virtual method result, and transmits status word 0x104000f.
 *   Calls cpucom_ch_base_submit_msg twice (first discards, second returns).
 * @end */
int cpucom_ctrl_cmd_0x7e(CpucomCtrlChannel *self, void *reply_ctx, int enable)

{
  bool bval2;
  void *tx_msg;
  int ret;
  
  bval2 = async_listener_slot_attach((AsyncListenerSlot *)self->lock_obj, reply_ctx);
  ret = 0;
  if (bval2) {
    cpucom_msg_set_byte(self, 0, enable != 0, 0xff);
    tx_msg = self->tx_msg;
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), DAT_105a71f4/*ROM*/);
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)DAT_105a71f5/*ROM*/);
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(cpucom_get_tx_buf(self)));
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(reply_ctx));
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x104000f);
    cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    ret = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    if (ret == 0) {
      async_listener_slot_detach((AsyncListenerSlot *)self->lock_obj);
    }
  }
  return ret;
}

/* @k10d cpucom_listener_alloc_slot @ 0x10461bde
 * name: verified (ROM-verified: registers listener in void *listeners[9][4] at +0x54)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Registers a listener in the first free slot of the listeners[9][4] array at offset +0x54.
 *   ch_idx is the channel index (must be < 9), listener is the listener pointer to store.
 *   Returns 1 on success, 0 if no free slot or invalid channel.
 * @end */
uint32_t cpucom_listener_alloc_slot(CpucomCtrlChannel *self, int ch_idx, uint32_t listener)

{
  int slot;
  
  if (ch_idx < 9) {
    /* Find first free listener slot for this channel */
    for (slot = 0; slot < 4; slot++) {
      if (self->listeners[ch_idx][slot] == (int *)0x0) {
        self->listeners[ch_idx][slot] = (int *)listener;
        return 1;
      }
    }
  }
  return 0;
}

/* @k10d cpucom_signal_event_bit0 @ 0x10461c12
 * name: verified (ROM-verified: signals eventflag +0x34 bit 0x1)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Signals event flag bit 0x1 at offset +0x34 of the CPUCOM channel object.
 * @end */
uint32_t cpucom_signal_event_bit0(CpucomCtrlChannel *self)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->event_flg), 0x1);
  return 0;
}

/* @k10d cpucom_dispatch_cmd_byte @ 0x10461c2a
 * name: verified (ROM-verified: matches cmd byte against 9-entry ROM table 0x105a71f8, clears +0x50/+0x51, notifies listener, signals +0x34 bit 0x2)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Matches command byte cmd_byte against the 9-entry ROM table at 0x105a71f8
 *   (0x70,0x71,0x72,0x76,0x78,0x79,0x7a,0x7e,0x7f). Based on match index:
 *   - Index 4: clears busy flag +0x50
 *   - Index 5-8: notifies listener at +0x1c and clears flag +0x51
 *   Signals event flag bit 0x2 at +0x34. Returns match index (or 9 if no match).
 * @end */
char cpucom_dispatch_cmd_byte(CpucomCtrlChannel *self, char cmd_byte)

{
  char ch1;
  int val2;
  char ch3;
  uint32_t ev;
  
  ch1 = '\0';
  val2 = 0;
  do {
    ch3 = ch1;
    if (cmd_byte == *(char *)(val2 + 0x105a71f8/*ROM*/)) break;
    val2 = val2 + 2;
    ch1 = ch1 + '\x01';
    ch3 = '\t';
  } while (val2 < 0x12);
  switch(ch3) {
  default:
    goto LAB_10461cce;
  case '\x04':
    /* Index 4 (cmd 0x78): clear busy flag +0x50 */
    self->busy_flag = 0;
    ev = 0x01040011;
    break;
  case '\x05':
    /* Index 5 (cmd 0x79): notify listener, clear flag +0x51 */
    async_listener_slot_dispatch_and_release((AsyncListenerSlot *)(AsyncListenerSlot *)self->lock_obj, 0x01040012, 0);
    self->flag = 0;
    goto LAB_10461cce;
  case '\x06':
    /* Index 6 (cmd 0x7a): notify listener, clear flag +0x51 */
    async_listener_slot_dispatch_and_release((AsyncListenerSlot *)self->lock_obj, 0x01040013, 0);
    self->flag = 0;
    goto LAB_10461cce;
  case '\a':
    /* Index 7 (cmd 0x7e): notify listener */
    ev = 0x01040014;
    break;
  case '\b':
    /* Index 8 (cmd 0x7f): notify listener */
    ev = 0x01040015;
    break;
  }
  async_listener_slot_dispatch_and_release((AsyncListenerSlot *)self->lock_obj, ev, 0);
 LAB_10461cce:
  /* Signal event flag bit 0x2 at +0x34 */
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->event_flg), 0x2);
  return ch3;
}

/* @k10d cpucom_notify_listeners @ 0x10461ce4
 * name: verified (ROM-verified: notifies active listeners in listeners[ch][0..3] with event ID from 0x105a720c[ch])
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Notifies active listeners in the listeners[ch][0..3] array at offset +0x54.
 *   ch_idx is the channel index (must be < 9), arg is the argument to pass.
 *   For each non-null listener, checks if active (slot 2) and if so, invokes
 *   listener_on_event (slot 3) with event ID from ROM table 0x105a720c[ch].
 * @end */
void cpucom_notify_listeners(CpucomCtrlChannel *self, int ch_idx, uint32_t arg)

{
  int *listener;
  int slot;
  
  if (ch_idx < 9) {
    /* Notify all 4 listener slots for this channel */
    for (slot = 0; slot < 4; slot++) {
      listener = self->listeners[ch_idx][slot];
      if ((listener != (int *)0x0) && listener_is_active(listener)) {
        /* Listener active: invoke listener_on_event with event ID from 0x105a720c[ch] */
        listener_on_event(listener, *(uint32_t *)(ch_idx * 4 + 0x105a720c/*ROM*/), arg);
      }
    }
  }
  return;
}
