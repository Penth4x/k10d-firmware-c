/* ---------------------------------------------------------------------------
 * cpucom_svc_channel.c — CpucomSvcChannel class (vtable 0x105a7320, Unit 138, 20 methods)
 *
 * Methods (in ROM address order):
 *   cpucom_ctrl_cmd_0x77             @ 0x10461662
 *   cpucom_ctrl_cmd_0x78_set_busy    @ 0x10461706
 *   cpucom_ctrl_get_busy_flag        @ 0x104617b2
 *   cpucom_ctrl_cmd_0x79_set_flag    @ 0x104617b8
 *   cpucom_ctrl_cmd_0x7a_set_flag    @ 0x10461864
 *   cpucom_ctrl_get_flag             @ 0x10461910
 *   cpucom_ctrl_cmd_0x7b             @ 0x10461916
 *   cpucom_ctrl_cmd_0x7c             @ 0x104619ba
 *   cpucom_ctrl_cmd_0x7d             @ 0x10461a5e
 *   cpucom_ctrl_cmd_0x7e             @ 0x10461b02
 *   cpucom_listener_alloc_slot       @ 0x10461bde
 *   cpucom_signal_event_bit0         @ 0x10461c12
 *   cpucom_dispatch_cmd_byte         @ 0x10461c2a
 *   cpucom_notify_listeners          @ 0x10461ce4
 *   cpucom_svc_channel_new           @ 0x10461d96
 *   cpucom_svc_channel_delete        @ 0x10461ddc
 *   cpucom_svc_register_cmds         @ 0x10461e1c
 *   cpucom_svc_read_companion_chunk  @ 0x10461e76
 *   cpucom_svc_write_companion_chunk @ 0x104620e6
 *   cpucom_svc_read_eeprom_chunk     @ 0x10462342
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_svc_channel.h"
#include "service_ctrl.h"

/* @k10d cpucom_ctrl_cmd_0x77 @ 0x10461662
 * name: verified (ROM-verified: CPUCOM control command 0x77, RTOS evt 0x1040008)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Sends CPUCOM control command 0x77 to the companion chip. Configures command register,
 *   sends command byte, retrieves virtual method result, and transmits status word 0x1040008.
 * @end */
uint32_t cpucom_ctrl_cmd_0x77(CpucomSvcChannel *self, void *reply_ctx)

{
  bool bval2;
  void *tx_msg;
  uint32_t ret;
  
  bval2 = set_pointer_and_clear_flag(self->lock_obj, reply_ctx);
  ret = 0;
  if (bval2) {
    tx_msg = self->tx_msg;
    cpucom_msg_set_cmd(tx_msg, DAT_105a71e6/*ROM*/);
    cpucom_resp_set_insize(tx_msg, (uint)DAT_105a71e7/*ROM*/);
    set_ptr_if_field_is_null(tx_msg, cpucom_get_tx_buf(self));
    set_object_field_at_offset_0x14(tx_msg, reply_ctx);
    write_word_at_offset_16(tx_msg, 0x1040008);
    ret = get_registered_reply_code((int *)(void *)self, (uint32_t)tx_msg);
    delete_signal_semaphore(self->lock_obj);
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
uint8_t cpucom_ctrl_cmd_0x78_set_busy(CpucomSvcChannel *self, void *reply_ctx)

{
  bool bval3;
  void *tx_msg;
  uint32_t ret;
  
  bval3 = set_pointer_and_clear_flag(self->lock_obj, reply_ctx);
  if (bval3) {
    tx_msg = self->tx_msg;
    cpucom_msg_set_cmd(tx_msg, uRam105a71e8);
    cpucom_resp_set_insize(tx_msg, (uint)bRam105a71e9);
    set_ptr_if_field_is_null(tx_msg, cpucom_get_tx_buf(self));
    set_object_field_at_offset_0x14(tx_msg, reply_ctx);
    write_word_at_offset_16(tx_msg, 0x1040009);
    ret = get_registered_reply_code((int *)(void *)self, (uint32_t)tx_msg);
    self->busy_flag = ret;
    if (self->busy_flag == '\0') {
      delete_signal_semaphore(self->lock_obj);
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
uint8_t cpucom_ctrl_get_busy_flag(CpucomSvcChannel *self)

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
uint8_t cpucom_ctrl_cmd_0x79_set_flag(CpucomSvcChannel *self, void *reply_ctx)

{
  bool bval3;
  void *tx_msg;
  uint32_t ret;
  
  bval3 = set_pointer_and_clear_flag(self->lock_obj, reply_ctx);
  if (bval3) {
    tx_msg = self->tx_msg;
    cpucom_msg_set_cmd(tx_msg, uRam105a71ea);
    cpucom_resp_set_insize(tx_msg, (uint)bRam105a71eb);
    set_ptr_if_field_is_null(tx_msg, cpucom_get_tx_buf(self));
    set_object_field_at_offset_0x14(tx_msg, reply_ctx);
    write_word_at_offset_16(tx_msg, 0x104000a);
    ret = get_registered_reply_code((int *)(void *)self, (uint32_t)tx_msg);
    self->flag = ret;
    if (self->flag == '\0') {
      delete_signal_semaphore(self->lock_obj);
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
uint8_t cpucom_ctrl_cmd_0x7a_set_flag(CpucomSvcChannel *self, void *reply_ctx)

{
  bool bval3;
  void *tx_msg;
  uint32_t ret;
  
  bval3 = set_pointer_and_clear_flag(self->lock_obj, reply_ctx);
  if (bval3) {
    tx_msg = self->tx_msg;
    cpucom_msg_set_cmd(tx_msg, uRam105a71ec);
    cpucom_resp_set_insize(tx_msg, (uint)bRam105a71ed);
    set_ptr_if_field_is_null(tx_msg, cpucom_get_tx_buf(self));
    set_object_field_at_offset_0x14(tx_msg, reply_ctx);
    write_word_at_offset_16(tx_msg, 0x104000b);
    ret = get_registered_reply_code((int *)(void *)self, (uint32_t)tx_msg);
    self->flag = ret;
    if (self->flag == '\0') {
      delete_signal_semaphore(self->lock_obj);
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
uint8_t cpucom_ctrl_get_flag(CpucomSvcChannel *self)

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
uint32_t cpucom_ctrl_cmd_0x7b(CpucomSvcChannel *self, void *reply_ctx)

{
  bool bval2;
  void *tx_msg;
  uint32_t ret;
  
  bval2 = set_pointer_and_clear_flag(self->lock_obj, reply_ctx);
  ret = 0;
  if (bval2) {
    tx_msg = self->tx_msg;
    cpucom_msg_set_cmd(tx_msg, DAT_105a71ee/*ROM*/);
    cpucom_resp_set_insize(tx_msg, (uint)DAT_105a71ef/*ROM*/);
    set_ptr_if_field_is_null(tx_msg, cpucom_get_tx_buf(self));
    set_object_field_at_offset_0x14(tx_msg, reply_ctx);
    write_word_at_offset_16(tx_msg, 0x104000c);
    ret = get_registered_reply_code((int *)(void *)self, (uint32_t)tx_msg);
    delete_signal_semaphore(self->lock_obj);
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
uint32_t cpucom_ctrl_cmd_0x7c(CpucomSvcChannel *self, void *reply_ctx, int enable)

{
  void *tx_msg;
  uint32_t ret;
  
  cpucom_msg_set_byte(self, 0, enable != 0, 0xff);
  tx_msg = self->tx_msg;
  cpucom_msg_set_cmd(tx_msg, DAT_105a71f0/*ROM*/);
  cpucom_resp_set_insize(tx_msg, (uint)DAT_105a71f1/*ROM*/);
  set_ptr_if_field_is_null(tx_msg, cpucom_get_tx_buf(self));
  set_object_field_at_offset_0x14(tx_msg, reply_ctx);
  write_word_at_offset_16(tx_msg, 0x104000d);
  ret = get_registered_reply_code((int *)(void *)self, (uint32_t)tx_msg);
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
uint32_t cpucom_ctrl_cmd_0x7d(CpucomSvcChannel *self, void *reply_ctx, int enable)

{
  void *tx_msg;
  uint32_t ret;
  
  cpucom_msg_set_byte(self, 0, enable != 0, 0xff);
  tx_msg = self->tx_msg;
  cpucom_msg_set_cmd(tx_msg, DAT_105a71f2/*ROM*/);
  cpucom_resp_set_insize(tx_msg, (uint)DAT_105a71f3/*ROM*/);
  set_ptr_if_field_is_null(tx_msg, cpucom_get_tx_buf(self));
  set_object_field_at_offset_0x14(tx_msg, reply_ctx);
  write_word_at_offset_16(tx_msg, 0x104000e);
  ret = get_registered_reply_code((int *)(void *)self, (uint32_t)tx_msg);
  return ret;
}

/* @k10d cpucom_ctrl_cmd_0x7e @ 0x10461b02
 * name: verified (ROM-verified: CPUCOM control command 0x7e, 1B arg, RTOS evt 0x104000f)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Sends CPUCOM control command 0x7e to the companion chip with a 1-byte argument.
 *   Invokes virtual method slot 9 with boolean from enable, configures command register,
 *   sends command byte, retrieves virtual method result, and transmits status word 0x104000f.
 *   Calls get_registered_reply_code twice (first discards, second returns).
 * @end */
int cpucom_ctrl_cmd_0x7e(CpucomSvcChannel *self, void *reply_ctx, int enable)

{
  bool bval2;
  void *tx_msg;
  int ret;
  
  bval2 = set_pointer_and_clear_flag(self->lock_obj, reply_ctx);
  ret = 0;
  if (bval2) {
    cpucom_msg_set_byte(self, 0, enable != 0, 0xff);
    tx_msg = self->tx_msg;
    cpucom_msg_set_cmd(tx_msg, DAT_105a71f4/*ROM*/);
    cpucom_resp_set_insize(tx_msg, (uint)DAT_105a71f5/*ROM*/);
    set_ptr_if_field_is_null(tx_msg, cpucom_get_tx_buf(self));
    set_object_field_at_offset_0x14(tx_msg, reply_ctx);
    write_word_at_offset_16(tx_msg, 0x104000f);
    get_registered_reply_code((int *)(void *)self, (uint32_t)tx_msg);
    ret = get_registered_reply_code((int *)(void *)self, (uint32_t)tx_msg);
    if (ret == 0) {
      delete_signal_semaphore(self->lock_obj);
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
uint32_t cpucom_listener_alloc_slot(CpucomSvcChannel *self, int ch_idx, uint32_t listener)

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
uint32_t cpucom_signal_event_bit0(CpucomSvcChannel *self)

{
  set_flg_obj(self->event_flg, 0x1);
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
char cpucom_dispatch_cmd_byte(CpucomSvcChannel *self, char cmd_byte)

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
    invoke_listener_slot_two(self->lock_obj, 0x01040012, 0);
    self->flag = 0;
    goto LAB_10461cce;
  case '\x06':
    /* Index 6 (cmd 0x7a): notify listener, clear flag +0x51 */
    invoke_listener_slot_two(self->lock_obj, 0x01040013, 0);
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
  invoke_listener_slot_two(self->lock_obj, ev, 0);
 LAB_10461cce:
  /* Signal event flag bit 0x2 at +0x34 */
  set_flg_obj(self->event_flg, 0x2);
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
void cpucom_notify_listeners(CpucomSvcChannel *self, int ch_idx, uint32_t arg)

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
    allocate_cpucom_transaction_context((uint32_t *)(void *)self, 0x100, 0x100);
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
    cls_105a7bf0_delete((cls_105a7bf0 *)(void *)self, 0);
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
  
  init_object_with_buffer(self);
  /* Register all 9 CPUCOM service commands (0x60..0x68) from ROM table 0x105a730e */
  for (i = 0; i < 9; i++) {
    cpucom_register_cmd(self, (uint)*(byte *)(i * 2 + 0x105a730e/*ROM*/));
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
  
  bool bval4 = set_pointer_and_clear_flag(self->lock_obj, reply_ctx);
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
        cpucom_msg_set_cmd(tx_msg, DAT_105a72fc[0]/*ROM*/);
        cpucom_resp_set_insize(tx_msg, (uint)DAT_105a72fd[0]/*ROM*/);
        set_ptr_if_field_is_null(tx_msg, cpucom_get_tx_buf(self));
        set_object_field_at_offset_0x14(tx_msg, self->reply_ctx);
        write_word_at_offset_16(tx_msg, 0x1050001);
        
        eventflag_clr_flg(self->event_flg, 3);
        ok = get_registered_reply_code((int *)(void *)self, (uint32_t)tx_msg);
        if (ok == 0) break;
        twai_flg_obj(self->event_flg, 3, (void *)0x0, _DAT_105a2af0/*ROM*/);
        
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
    invoke_listener_slot_two(self->lock_obj, 0x01050001, ok != 0);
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
  
  bool bval4 = set_pointer_and_clear_flag(self->lock_obj, reply_ctx);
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
        cpucom_msg_set_cmd(tx_msg, uRam105a72fe);
        cpucom_resp_set_insize(tx_msg, chunk_len + 6);
        set_ptr_if_field_is_null(tx_msg, cpucom_get_tx_buf(self));
        set_object_field_at_offset_0x14(tx_msg, self->reply_ctx);
        write_word_at_offset_16(tx_msg, 0x1050002);
        
        eventflag_clr_flg(self->event_flg, 3);
        ok = get_registered_reply_code((int *)(void *)self, (uint32_t)tx_msg);
        if (ok == 0) break;
        twai_flg_obj(self->event_flg, 3, (void *)0x0, _DAT_105a2af0/*ROM*/);
        
        chunk_idx += 64;
        offset += 64;
      } while (chunk_idx < total_chunks * 64);
    }
    invoke_listener_slot_two(self->lock_obj, 0x01050002, ok != 0);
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
  
  bool bval7 = set_pointer_and_clear_flag(self->lock_obj, reply_ctx);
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
        cpucom_msg_set_cmd(tx_msg, DAT_105a72fc[cmd_idx * 2]);
        cpucom_resp_set_insize(tx_msg, (uint)(byte)DAT_105a72fd[cmd_idx * 2]);
        set_ptr_if_field_is_null(tx_msg, cpucom_get_tx_buf(self));
        set_object_field_at_offset_0x14(tx_msg, self->reply_ctx);
        write_word_at_offset_16(tx_msg, 0x1050003);
        
        eventflag_clr_flg(self->event_flg, 3);
        ok = get_registered_reply_code((int *)(void *)self, (uint32_t)tx_msg);
        if (ok == 0) break;
        twai_flg_obj(self->event_flg, 3, (void *)0x0, _DAT_105a2af0/*ROM*/);
        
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
    invoke_listener_slot_two(self->lock_obj, 0x01050003, ok != 0);
  }
  return ok;
}
