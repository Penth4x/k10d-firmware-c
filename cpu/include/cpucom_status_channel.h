/* ---------------------------------------------------------------------------
 * cpucom_status_channel.h — CpucomStatusChannel (vtable 0x105a6a14, Unit 131)
 *
 * Companion-to-Main CPUCOM status/telemetry channel (0x33c bytes). Registers
 * all 25 companion status packet letters ('@' and 'A'..'Z' via ROM table
 * 0x105a5e06), caches 23 status packet objects under mutex data_lock (+0xa4),
 * and notifies up to 4 registered listeners per status index (events 0xa0001+).
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_STATUS_CHANNEL_H
#define CPUCOM_STATUS_CHANNEL_H

#include "cpucom_channel.h"

#define CPUCOM_STATUS_PKT_COUNT 25

typedef struct CpucomStatusChannel {
  uint32_t  vtable;                             /* +0x00: &DAT_105a6a14 */
  union {                                       /* +0x04..+0x17 */
    uint32_t reply_vtable;                      /*        &DAT_105a6aa4 */
    uint8_t  reply_ctx[0x14];
  };
  void     *tx_msg;                             /* +0x18 */
  int       lock_obj[3];                        /* +0x1c..+0x27 */
  int       pending_req_id;                     /* +0x28: active request idx + 1 */
  uint32_t  _pad_2c[2];                         /* +0x2c..+0x33 */
  uint32_t  event_flg[5];                       /* +0x34..+0x47 */
  void     *pkt_c;                              /* +0x48: 'C' (0x43, 16B) */
  void     *pkt_d;                              /* +0x4c: 'D' (0x44, 12B) */
  void     *pkt_w;                              /* +0x50: 'W' (0x57,  2B) */
  void     *pkt_t;                              /* +0x54: 'T' (0x54, 32B) */
  void     *pkt_m;                              /* +0x58: 'M' (0x4d, 32B) */
  void     *pkt_o;                              /* +0x5c: 'O' (0x4f, 32B) */
  void     *pkt_q;                              /* +0x60: 'Q' (0x51, 32B) */
  void     *pkt_v;                              /* +0x64: 'V' (0x56,  4B) */
  void     *pkt_fh;                             /* +0x68: 'F'/'H' (0x46/0x48, 69B) */
  void     *pkt_j;                              /* +0x6c: 'J' (0x4a, 16B) */
  void     *pkt_b;                              /* +0x70: 'B' (0x42, 23B) */
  void     *pkt_k;                              /* +0x74: 'K' (0x4b, 16B) */
  void     *pkt_l;                              /* +0x78: 'L' (0x4c, 16B) */
  void     *pkt_r;                              /* +0x7c: 'R' (0x52,  4B) */
  void     *pkt_at;                             /* +0x80: '@' (0x40,  4B) */
  void     *pkt_gi;                             /* +0x84: 'G'/'I' (0x47/0x49, 27B) */
  void     *pkt_s;                              /* +0x88: 'S' (0x53,  1B) */
  void     *pkt_n;                              /* +0x8c: 'N' (0x4e,  8B) */
  void     *pkt_u;                              /* +0x90: 'U' (0x55,  1B) */
  void     *pkt_x;                              /* +0x94: 'X' (0x58,  5B) */
  void     *pkt_a;                              /* +0x98: 'A' (0x41,  9B) */
  void     *pkt_y;                              /* +0x9c: 'Y' (0x59,  4B) */
  void     *pkt_z;                              /* +0xa0: 'Z' (0x5a,  6B) */
  uint32_t  data_lock[2];                       /* +0xa4..+0xab: cls_105a2be0 mutex */
  uint8_t   cmd_state[51][5];                   /* +0xac..+0x1aa: 51x5B cmd tracking */
  uint8_t   _pad_1ab;                           /* +0x1ab */
  int      *listeners[CPUCOM_STATUS_PKT_COUNT][4]; /* +0x1ac..+0x33b */
} CpucomStatusChannel;

_Static_assert(sizeof(CpucomStatusChannel) == 0x33c, "CpucomStatusChannel sizeof");
_Static_assert(offsetof(CpucomStatusChannel, vtable) == 0x00, "vtable offset");
_Static_assert(offsetof(CpucomStatusChannel, tx_msg) == 0x18, "tx_msg offset");
_Static_assert(offsetof(CpucomStatusChannel, lock_obj) == 0x1c, "lock_obj offset");
_Static_assert(offsetof(CpucomStatusChannel, pending_req_id) == 0x28, "pending_req_id offset");
_Static_assert(offsetof(CpucomStatusChannel, event_flg) == 0x34, "event_flg offset");
_Static_assert(offsetof(CpucomStatusChannel, pkt_c) == 0x48, "pkt_c offset");
_Static_assert(offsetof(CpucomStatusChannel, pkt_v) == 0x64, "pkt_v offset");
_Static_assert(offsetof(CpucomStatusChannel, pkt_z) == 0xa0, "pkt_z offset");
_Static_assert(offsetof(CpucomStatusChannel, data_lock) == 0xa4, "data_lock offset");
_Static_assert(offsetof(CpucomStatusChannel, cmd_state) == 0xac, "cmd_state offset");
_Static_assert(offsetof(CpucomStatusChannel, listeners) == 0x1ac, "listeners offset");

/* Genuine virtual-call helper: unpack incoming RX buffer into cached packet (vtable[8]) */
static inline void cpucom_status_pkt_unpack(void *pkt, uint32_t rx_buf)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)pkt;
  vt[8].fn((uint8_t *)pkt + vt[8].adj, rx_buf);
}

/* Methods (in ROM address order) */
uint32_t             cpucom_status_copy_hook_noop(uint32_t dst_pkt, uint32_t src_pkt);
CpucomStatusChannel *cpucom_status_channel_new(CpucomStatusChannel *self);
void                 cpucom_status_channel_delete(CpucomStatusChannel *self, uint flags);
uint32_t             cpucom_status_channel_register_cmds(CpucomStatusChannel *self);
void                 cpucom_status_get_pkt_c(CpucomStatusChannel *self, void *dst_pkt);
void                 cpucom_status_get_pkt_d(CpucomStatusChannel *self, void *dst_pkt);
void                 cpucom_status_get_pkt_w(CpucomStatusChannel *self, void *dst_pkt);
void                 cpucom_status_get_pkt_t(CpucomStatusChannel *self, void *dst_pkt);
void                 cpucom_status_get_pkt_m(CpucomStatusChannel *self, void *dst_pkt);
void                 cpucom_status_get_pkt_o(CpucomStatusChannel *self, void *dst_pkt);
void                 cpucom_status_get_pkt_q(CpucomStatusChannel *self, void *dst_pkt);
void                 cpucom_status_get_pkt_v(CpucomStatusChannel *self, void *dst_pkt);
void                 cpucom_status_get_pkt_fh(CpucomStatusChannel *self, void *dst_pkt);
void                 cpucom_status_get_pkt_j(CpucomStatusChannel *self, void *dst_pkt);
void                 cpucom_status_get_pkt_b(CpucomStatusChannel *self, void *dst_pkt);
void                 cpucom_status_get_pkt_k(CpucomStatusChannel *self, void *dst_pkt);
void                 cpucom_status_get_pkt_l(CpucomStatusChannel *self, void *dst_pkt);
void                 cpucom_status_get_pkt_r(CpucomStatusChannel *self, void *dst_pkt);
void                 cpucom_status_get_pkt_at(CpucomStatusChannel *self, void *dst_pkt);
void                 cpucom_status_get_pkt_gi(CpucomStatusChannel *self, void *dst_pkt);
void                 cpucom_status_get_pkt_s(CpucomStatusChannel *self, void *dst_pkt);
void                 cpucom_status_get_pkt_n(CpucomStatusChannel *self, void *dst_pkt);
void                 cpucom_status_get_pkt_u(CpucomStatusChannel *self, void *dst_pkt);
void                 cpucom_status_get_pkt_x(CpucomStatusChannel *self, void *dst_pkt);
void                 cpucom_status_get_pkt_a(CpucomStatusChannel *self, void *dst_pkt);
void                 cpucom_status_get_pkt_y(CpucomStatusChannel *self, void *dst_pkt);
void                 cpucom_status_get_pkt_z(CpucomStatusChannel *self, void *dst_pkt);
uint32_t             cpucom_status_alloc_listener_slot(CpucomStatusChannel *self, int slot_group, uint32_t listener);
int                  cpucom_status_request_pkt(CpucomStatusChannel *self, void *req_buf, int cmd_idx);
char                 cpucom_status_dispatch_cmd_letter(CpucomStatusChannel *self, char cmd_letter);
void                 cpucom_status_notify_listeners(CpucomStatusChannel *self, int slot_group, uint32_t arg);
void                 cpucom_status_update_pkt_c(CpucomStatusChannel *self, uint32_t rx_buf);
void                 cpucom_status_update_pkt_d(CpucomStatusChannel *self, uint32_t rx_buf);
void                 cpucom_status_update_pkt_w(CpucomStatusChannel *self, uint32_t rx_buf);
void                 cpucom_status_update_pkt_t(CpucomStatusChannel *self, uint32_t rx_buf);
void                 cpucom_status_update_pkt_m(CpucomStatusChannel *self, uint32_t rx_buf);
void                 cpucom_status_update_pkt_o(CpucomStatusChannel *self, uint32_t rx_buf);
void                 cpucom_status_update_pkt_q(CpucomStatusChannel *self, uint32_t rx_buf);
void                 cpucom_status_update_pkt_v(CpucomStatusChannel *self, uint32_t rx_buf);
void                 cpucom_status_update_pkt_fh(CpucomStatusChannel *self, uint32_t rx_buf, int is_full);
void                 cpucom_status_update_pkt_j(CpucomStatusChannel *self, uint32_t rx_buf);
void                 cpucom_status_update_pkt_b(CpucomStatusChannel *self, uint32_t rx_buf);
void                 cpucom_status_update_pkt_k(CpucomStatusChannel *self, uint32_t rx_buf);
void                 cpucom_status_update_pkt_l(CpucomStatusChannel *self, uint32_t rx_buf);
void                 cpucom_status_update_pkt_r(CpucomStatusChannel *self, uint32_t rx_buf);
void                 cpucom_status_update_pkt_at(CpucomStatusChannel *self, uint32_t rx_buf);
void                 cpucom_status_update_pkt_gi(CpucomStatusChannel *self, uint32_t rx_buf, int is_full);
void                 cpucom_status_update_pkt_s(CpucomStatusChannel *self, uint32_t rx_buf);
void                 cpucom_status_update_pkt_n(CpucomStatusChannel *self, uint32_t rx_buf);
void                 cpucom_status_update_pkt_u(CpucomStatusChannel *self, uint32_t rx_buf);
void                 cpucom_status_update_pkt_x(CpucomStatusChannel *self, uint32_t rx_buf);
void                 cpucom_status_update_pkt_a(CpucomStatusChannel *self, uint32_t rx_buf);
void                 cpucom_status_update_pkt_y(CpucomStatusChannel *self, uint32_t rx_buf);
void                 cpucom_status_update_pkt_z(CpucomStatusChannel *self, uint32_t rx_buf);
int                  cpucom_status_send_request(CpucomStatusChannel *self, void *req_buf, int cmd_idx);

#endif /* CPUCOM_STATUS_CHANNEL_H */
