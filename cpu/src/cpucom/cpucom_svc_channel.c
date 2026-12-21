/* CpucomSvcChannel (cls_105a7320, 0x48 B, 12 methods) — Companion CPUCOM Service/Memory/EEPROM Channel (0x60..0x68). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "cpucom_msg.h"
#include "cpucom_channel_base.h"
#include "cpucom_svc_channel.h"
#include "service_ctrl.h"
#include "async_listener_slot.h"

/* @k10d cpucom_svc_channel_new @ 0x10461d96
 * name: verified (ROM-verified: CPUCOM SVC channel constructor, vtable 0x105a7320, 0x48 bytes)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Constructor of class cls_105a7320 (CPUCOM SVC channel).
 *   Heap-allocates the object when this is NULL, initializes with vtable pointers, returns it.
 * @end */
CpucomSvcChannel *cpucom_svc_channel_new(CpucomSvcChannel *self)

{
  if (self != NULL || (self = (CpucomSvcChannel *)heap_alloc((void *)0x48), self != NULL)) {
    /* Allocate CPUCOM transaction context (0x100 bytes each for tx/rx) */
    cpucom_ch_base_new((CpucomChannelBase *)(uintptr_t)((uint32_t *)(void *)self), 0x100, 0x100);
    /* Store vtable pointers: 0x105a7320 (vtable), 0x105a73b0 (secondary vtable) */
    self->vtable = 0x105a7320u;
    self->reply_vtable = 0x105a73b0u;
  }
  return self;
}

/* @k10d cpucom_svc_channel_delete @ 0x10461ddc
 * name: verified (ROM-verified: CPUCOM SVC channel destructor, vtable 0x105a7320)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Deleting destructor of class cls_105a7320 (CPUCOM SVC channel).
 *   Resets the vtable, destroys members/base, frees the object when flags&1.
 * @end */
void cpucom_svc_channel_delete(CpucomSvcChannel *self, uint flags)

{

  if (self != NULL) {
    /* Reset vtable pointers: 0x105a7320 (vtable), 0x105a73b0 (secondary vtable) */
    self->vtable = 0x105a7320u;
    self->reply_vtable = 0x105a73b0u;
    /* Destroy base class (cls_105a7bf0) */
    cpucom_ch_base_delete((CpucomChannelBase *)(uintptr_t)((cls_105a7bf0 *)(void *)self), 0);
    if ((flags & 1) != 0) {
      heap_free(self);
    }
  }
  return;
}

/* @k10d cpucom_svc_register_cmds @ 0x10461e1c
 * name: verified (ROM-verified: registers all 9 commands 0x60..0x68 from ROM table 0x105a730e)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Registers all 9 CPUCOM service commands (0x60..0x68) from the ROM table at 0x105a730e.
 *   The table contains [cmd, hdr_len] pairs for each command.
 * @end */
void cpucom_svc_register_cmds(CpucomSvcChannel *self)

{
  int i;
  
  cpucom_ch_base_init((CpucomChannelBase *)(uintptr_t)(self));
  /* Register all 9 CPUCOM service commands (0x60..0x68) from ROM table 0x105a730e */
  for (i = 0; i < 9; i++) {
    cpucom_ch_base_register_cmd((CpucomChannelBase *)(uintptr_t)(self), (uint)*(byte *)(i * 2 + 0x105a730e/*ROM*/));
  }
  return;
}

/* @k10d cpucom_svc_read_companion_chunk @ 0x10461e76
 * name: verified (ROM-verified: chunked 64B companion memory/ROM READ, RTOS evt 0x1050001)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Reads companion memory/ROM in 64-byte chunks via CPUCOM. Takes EepromTransferReq *
 *   with offset, size, and buffer. Uses RTOS event 0x1050001 for synchronization.
 * @end */
int cpucom_svc_read_companion_chunk(CpucomSvcChannel *self, void *reply_ctx, int *req_ptr)

{
  int chunk_idx = 0;
  int ok = 0;
  
  bool bval4 = async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)self->lock_obj, reply_ctx);
  if (bval4) {
    const EepromTransferReq *req = (const EepromTransferReq *)req_ptr;
    int offset = req->offset;
    uint16_t remaining = req->size;
    uint8_t *dst = (uint8_t *)req->buffer;
    int total_chunks = (remaining + 63) / 64;
    if (total_chunks != 0) {
      do {
        /* Build 6-byte CPUCOM header: offset (4B BE) + size (2B BE) */
        uint8_t hdr[6];
        uint16_t chunk_len = remaining;
        if (chunk_len > 64) {
          chunk_len = 64;
          remaining -= 64;
        }
        hdr[0] = (uint8_t)((uint)offset >> 24);
        hdr[1] = (uint8_t)((uint)offset >> 16);
        hdr[2] = (uint8_t)((uint)offset >> 8);
        hdr[3] = (uint8_t)offset;
        hdr[4] = (uint8_t)(chunk_len >> 8);
        hdr[5] = (uint8_t)chunk_len;
        
        cpucom_msg_set_bytes(self, hdr, 6);
        void *tx_msg = self->tx_msg;
        cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), DAT_105a72fc[0]/*ROM*/);
        cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)DAT_105a72fd[0]/*ROM*/);
        cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(cpucom_get_tx_buf(self)));
        cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(self->reply_ctx));
        cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x1050001);
        
        rtos_event_flag_clear((RtosEventFlag *)(void *)(self->event_flg), 3);
        ok = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
        if (ok == 0) break;
        rtos_event_flag_wait_and((RtosEventFlag *)(void *)(self->event_flg), 3, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
        
        /* Copy chunk_len bytes from response to destination buffer */
        if (chunk_len != 0) {
          uint j;
          for (j = 0; j < chunk_len; j++) {
            dst[chunk_idx + j] = cpucom_resp_get_byte(self, DAT_105a72fd[0]/*ROM*/ + j, 0xff);
          }
        }
        chunk_idx += 64;
        offset += 64;
      } while (chunk_idx < total_chunks * 64);
    }
    async_listener_slot_dispatch_and_release((AsyncListenerSlot *)(AsyncListenerSlot *)self->lock_obj, 0x01050001, ok != 0);
  }
  return ok;
}

/* @k10d cpucom_svc_write_companion_chunk @ 0x104620e6
 * name: verified (ROM-verified: chunked 64B companion memory WRITE, RTOS evt 0x1050002)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Writes companion memory in 64-byte chunks via CPUCOM. Takes EepromTransferReq *
 *   with offset, size, and buffer. Uses RTOS event 0x1050002 for synchronization.
 *   NOTE: keeps exact 16-bit ROM load width uRam105a72fe for check_access_widths_gate.py!
 * @end */
int cpucom_svc_write_companion_chunk(CpucomSvcChannel *self, void *reply_ctx, int *req_ptr)

{
  int chunk_idx = 0;
  int ok = 0;
  
  bool bval4 = async_listener_slot_attach((AsyncListenerSlot *)self->lock_obj, reply_ctx);
  if (bval4) {
    const EepromTransferReq *req = (const EepromTransferReq *)req_ptr;
    int offset = req->offset;
    uint16_t remaining = req->size;
    uint8_t *src = (uint8_t *)req->buffer;
    int total_chunks = (remaining + 63) / 64;
    if (total_chunks != 0) {
      do {
        /* Build 6-byte CPUCOM header: offset (4B BE) + size (2B BE) */
        uint8_t hdr[6];
        uint16_t chunk_len = remaining;
        if (chunk_len > 64) {
          chunk_len = 64;
          remaining -= 64;
        }
        hdr[0] = (uint8_t)((uint)offset >> 24);
        hdr[1] = (uint8_t)((uint)offset >> 16);
        hdr[2] = (uint8_t)((uint)offset >> 8);
        hdr[3] = (uint8_t)offset;
        hdr[4] = (uint8_t)(chunk_len >> 8);
        hdr[5] = (uint8_t)chunk_len;
        
        cpucom_msg_set_bytes(self, hdr, 6);
        if (chunk_len != 0) {
          uint j;
          for (j = 0; j < chunk_len; j++) {
            cpucom_msg_set_byte(self, 6 + j, src[chunk_idx + j], 0xff);
          }
        }
        
        /* Keep exact 16-bit ROM load width uRam105a72fe for check_access_widths_gate.py */
        void *tx_msg = self->tx_msg;
        cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), uRam105a72fe);
        cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), chunk_len + 6);
        cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(cpucom_get_tx_buf(self)));
        cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(self->reply_ctx));
        cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x1050002);
        
        rtos_event_flag_clear((RtosEventFlag *)(void *)(self->event_flg), 3);
        ok = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
        if (ok == 0) break;
        rtos_event_flag_wait_and((RtosEventFlag *)(void *)(self->event_flg), 3, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
        
        chunk_idx += 64;
        offset += 64;
      } while (chunk_idx < total_chunks * 64);
    }
    async_listener_slot_dispatch_and_release((AsyncListenerSlot *)self->lock_obj, 0x01050002, ok != 0);
  }
  return ok;
}

/* @k10d cpucom_svc_read_eeprom_chunk @ 0x10462342
 * name: verified (ROM-verified: chunked 64B EEPROM READ, dev=0 body 16-bit word-addressed 0x62, dev=1 lens byte-addressed 0x67, RTOS evt 0x1050003)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Reads EEPROM in 64-byte chunks via CPUCOM. Takes EepromTransferReq * with offset, size,
 *   and buffer. dev=0 reads body EEPROM (16-bit word-addressed, cmd 0x62), dev=1 reads lens
 *   EEPROM (byte-addressed, cmd 0x67). Uses RTOS event 0x1050003 for synchronization.
 * @end */
int cpucom_svc_read_eeprom_chunk(CpucomSvcChannel *self, void *reply_ctx, uint *req_ptr, int is_lens)

{
  int chunk_idx = 0;
  int ok = 0;
  
  bool bval7 = async_listener_slot_attach((AsyncListenerSlot *)self->lock_obj, reply_ctx);
  if (bval7) {
    const EepromTransferReq *req = (const EepromTransferReq *)req_ptr;
    int offset = req->offset;
    uint16_t remaining = req->size;
    uint8_t *dst = (uint8_t *)req->buffer;
    int total_chunks = (remaining + 63) / 64;
    if (total_chunks != 0) {
      do {
        /* dev=0: body EEPROM 16-bit word-addressed (shift by 1), dev=1: lens byte-addressed */
        bool is_body = is_lens == 0;
        int cmd_idx = is_body ? 2 : 7;
        int addr = (chunk_idx >> (uint)is_body) + (offset & 0xffff);
        uint16_t chunk_len = remaining;
        if (chunk_len > 63) {
          chunk_len = 64;
          remaining -= 64;
        }
        
        /* Build 4-byte CPUCOM header: addr (2B BE) + size (2B BE, word-shifted for body) */
        uint8_t hdr[4];
        hdr[0] = (uint8_t)((uint)addr >> 8);
        hdr[1] = (uint8_t)addr;
        hdr[2] = (uint8_t)(((int)chunk_len >> (uint)is_body) >> 8);
        hdr[3] = (uint8_t)((int)chunk_len >> (uint)is_body);
        
        cpucom_msg_set_bytes(self, hdr, 4);
        void *tx_msg = self->tx_msg;
        cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), DAT_105a72fc[cmd_idx * 2]);
        cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)(byte)DAT_105a72fd[cmd_idx * 2]);
        cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(cpucom_get_tx_buf(self)));
        cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(self->reply_ctx));
        cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x1050003);
        
        rtos_event_flag_clear((RtosEventFlag *)(void *)(self->event_flg), 3);
        ok = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
        if (ok == 0) break;
        rtos_event_flag_wait_and((RtosEventFlag *)(void *)(self->event_flg), 3, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
        
        /* Copy chunk_len bytes from response to destination buffer */
        if (chunk_len != 0) {
          uint j;
          for (j = 0; j < chunk_len; j++) {
            dst[chunk_idx + j] = cpucom_resp_get_byte(self, DAT_105a72fd[cmd_idx * 2] + j, 0xff);
          }
        }
        chunk_idx += 64;
      } while (chunk_idx < total_chunks * 64);
    }
    async_listener_slot_dispatch_and_release((AsyncListenerSlot *)self->lock_obj, 0x01050003, ok != 0);
  }
  return ok;
}

/* @k10d cpucom_svc_write_eeprom_chunk @ 0x10462642
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
int cpucom_svc_write_eeprom_chunk(CpucomSvcChannel *self, void *reply_ctx, uint *req_ptr, int is_lens)
{
  int ok = 0;
  if (async_listener_slot_attach((AsyncListenerSlot *)self->lock_obj, reply_ctx)) {
    const EepromTransferReq *req = (const EepromTransferReq *)req_ptr;
    uint offset = (uint)req->offset;
    uint remaining = (uint)req->size;
    const uint8_t *src = (const uint8_t *)req->buffer;
    int total_chunks = (int)remaining >> 6;
    int chunk_idx = 0;
    if (remaining != (uint)(total_chunks * 64)) {
      total_chunks++;
    }
    if (total_chunks != 0) {
      int src_off = 0;
      do {
        uint8_t hdr[4];
        bool is_body = (is_lens == 0);
        int addr = chunk_idx * (0x40 >> (uint)is_body) + (int)(offset & 0xffffu);
        uint chunk_len = remaining;
        uint byte_i;
        int tbl_idx;
        void *tx_msg;
        hdr[0] = (uint8_t)((uint)addr >> 8);
        hdr[1] = (uint8_t)addr;
        if (remaining >= 0x40u) {
          chunk_len = 0x40u;
          remaining = (remaining - 0x40u) & 0xffffu;
        }
        hdr[2] = (uint8_t)((uint)((int)chunk_len >> (uint)is_body) >> 8);
        hdr[3] = (uint8_t)((int)chunk_len >> (uint)is_body);
        cpucom_msg_set_bytes(self, hdr, 4);
        for (byte_i = 0; byte_i < chunk_len; byte_i++) {
          cpucom_msg_set_byte(self, (int)(4u + byte_i), src[src_off + (int)byte_i], 0xff);
        }
        tbl_idx = (is_lens != 0) ? 8 : 3;
        tx_msg = self->tx_msg;
        cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), DAT_105a72fc[tbl_idx * 2]);
        cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), chunk_len + 4u);
        cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(cpucom_get_tx_buf(self)));
        cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(self->reply_ctx));
        cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x1050004);
        rtos_event_flag_clear((RtosEventFlag *)(void *)(self->event_flg), 3);
        ok = (int)cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
        if (ok == 0) {
          break;
        }
        rtos_event_flag_wait_and((RtosEventFlag *)(void *)(self->event_flg), 3, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
        chunk_idx++;
        src_off += 0x40;
      } while (chunk_idx < total_chunks);
    }
    async_listener_slot_dispatch_and_release((AsyncListenerSlot *)self->lock_obj, 0x01050004, ok != 0);
  }
  return ok;
}

/* @k10d cpucom_svc_cmd_0x64 @ 0x104628be
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Sends a sequence of command and data bytes to the companion chip via the CPUCOM
 *   interface.
 * summary:
 *   The function first checks a condition using set_pointer_and_clear_flag. If true, it
 *   configures the CPUCOM message command using cpucom_msg_set_cmd and then issues a series
 *   of writes (cpucom_msg_set_data_len, cpucom_msg_set_data_ptr,
 *   cpucom_msg_set_reply_ctx, cpucom_msg_set_event_id) to the object at
 *   param_1+0x18. It updates a flag at param_1+0x34, calls cpucom_ch_base_submit_msg, and
 *   handles a timeout flag if the result is non-zero. Finally, it calls
 *   invoke_listener_slot_two to finalize the operation.
 * @end */
int cpucom_svc_cmd_0x64(CpucomSvcChannel *self, void *reply_ctx)
{
  int ok = 0;
  if (async_listener_slot_attach((AsyncListenerSlot *)self->lock_obj, reply_ctx)) {
    void *tx_msg = self->tx_msg;
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), DAT_105a7304/*ROM*/);
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)DAT_105a7305/*ROM*/);
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)0x0);
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(self->reply_ctx));
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x01050005);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(self->event_flg), 3);
    ok = (int)cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    if (ok != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)(self->event_flg), 3, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_dispatch_and_release((AsyncListenerSlot *)self->lock_obj, 0x01050005, ok != 0);
  }
  return ok;
}

/* @k10d cpucom_svc_cmd_0x65 @ 0x10462982
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, sends a series of command bytes to the companion chip via CPUCOM, and
 *   releases the lock.
 * summary:
 *   The function first calls set_pointer_and_clear_flag to acquire a resource (likely a
 *   mutex or semaphore) associated with param_1+0x1c. If successful, it invokes
 *   cpucom_msg_set_cmd and a sequence of FUN_104655xx functions to transmit specific
 *   command values (DAT_105a7306, DAT_105a7307, 0x0, param_1+4, 0x1050006) to the companion
 *   chip. It then calls cpucom_ch_base_submit_msg to process the result or wait for a
 *   response, and finally releases the resource via invoke_listener_slot_two. The specific
 *   camera subsystem (e.g., lens, flash, sensor) is not identifiable from the generic
 *   command values and unknown callees.
 * @end */
int cpucom_svc_cmd_0x65(CpucomSvcChannel *self, void *reply_ctx)
{
  int ok = 0;
  if (async_listener_slot_attach((AsyncListenerSlot *)self->lock_obj, reply_ctx)) {
    void *tx_msg = self->tx_msg;
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), DAT_105a7306/*ROM*/);
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)DAT_105a7307/*ROM*/);
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)0x0);
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(self->reply_ctx));
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x01050006);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(self->event_flg), 3);
    ok = (int)cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    if (ok != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)(self->event_flg), 3, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_dispatch_and_release((AsyncListenerSlot *)self->lock_obj, 0x01050006, ok != 0);
  }
  return ok;
}

/* @k10d cpucom_svc_cmd_0x66 @ 0x10462a46
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
int cpucom_svc_cmd_0x66(CpucomSvcChannel *self, void *reply_ctx)
{
  int ok = 0;
  if (async_listener_slot_attach((AsyncListenerSlot *)self->lock_obj, reply_ctx)) {
    void *tx_msg = self->tx_msg;
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), DAT_105a7308/*ROM*/);
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)DAT_105a7309/*ROM*/);
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)0x0);
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(self->reply_ctx));
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x01050007);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(self->event_flg), 3);
    ok = (int)cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    if (ok != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)(self->event_flg), 3, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
    async_listener_slot_dispatch_and_release((AsyncListenerSlot *)self->lock_obj, 0x01050007, ok != 0);
  }
  return ok;
}

/* @k10d cpucom_svc_signal_event_bit0 @ 0x10462b0a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
uint32_t cpucom_svc_signal_event_bit0(CpucomSvcChannel *self)
{
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->event_flg), 0x1);
  return 0;
}

/* @k10d cpucom_svc_signal_event_bit1 @ 0x10462b22
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
uint32_t cpucom_svc_signal_event_bit1(CpucomSvcChannel *self)
{
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->event_flg), 0x2);
  return 0;
}
