/* ---------------------------------------------------------------------------
 * cpucom_msg.h — CpucomMsg (0x18 B, 12 methods)
 *
 * Companion CPUCOM TX/RX message descriptor (Unit 142).
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_MSG_H
#define CPUCOM_MSG_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomMsg {
  uint8_t   cmd;         /* +0x00: CPUCOM command byte */
  uint8_t   _pad_01[3];  /* +0x01..+0x03 */
  void     *data_ptr;    /* +0x04: TX/RX payload buffer pointer */
  uint32_t  data_len;    /* +0x08: payload byte length */
  int       owned_size;  /* +0x0c: >0 if data_ptr heap_alloc_2-owned */
  uint32_t  event_id;    /* +0x10: RTOS completion event ID */
  void     *reply_ctx;   /* +0x14: reply callback/listener context */
} CpucomMsg;

typedef char _cpucom_msg_size_check[(sizeof(CpucomMsg) == 0x18) ? 1 : -1];
typedef char _cpucom_msg_off_data_check[(offsetof(CpucomMsg, data_ptr) == 0x04) ? 1 : -1];
typedef char _cpucom_msg_off_len_check[(offsetof(CpucomMsg, data_len) == 0x08) ? 1 : -1];
typedef char _cpucom_msg_off_owned_check[(offsetof(CpucomMsg, owned_size) == 0x0c) ? 1 : -1];
typedef char _cpucom_msg_off_evt_check[(offsetof(CpucomMsg, event_id) == 0x10) ? 1 : -1];
typedef char _cpucom_msg_off_reply_check[(offsetof(CpucomMsg, reply_ctx) == 0x14) ? 1 : -1];

CpucomMsg *cpucom_msg_new(CpucomMsg *self, int data_size);
void       cpucom_msg_delete(CpucomMsg *self, uint flags);
void       cpucom_msg_set_cmd(CpucomMsg *self, uint8_t cmd_byte);
uint8_t    cpucom_msg_get_cmd(CpucomMsg *self);
bool       cpucom_msg_set_data_ptr(CpucomMsg *self, void *data_ptr);
void      *cpucom_msg_get_data_ptr(CpucomMsg *self);
void       cpucom_msg_set_data_len(CpucomMsg *self, uint32_t data_len);
uint32_t   cpucom_msg_get_data_len(CpucomMsg *self);
void       cpucom_msg_set_reply_ctx(CpucomMsg *self, void *reply_ctx);
void      *cpucom_msg_get_reply_ctx(CpucomMsg *self);
void       cpucom_msg_set_event_id(CpucomMsg *self, uint32_t event_id);
uint32_t   cpucom_msg_get_event_id(CpucomMsg *self);

#endif /* CPUCOM_MSG_H */
