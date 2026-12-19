/* CPUCOM channel typed structs & virtual-call helpers — zero pointer-math getters */
#ifndef CPUCOM_CHANNEL_H
#define CPUCOM_CHANNEL_H

#include <stdint.h>
#include "frv_intrinsics.h"

/* CpucomSvcChannel (cls_105a7320, Unit 138) — sizeof == 0x94 */
typedef struct CpucomSvcChannel {
  uint32_t vtable;                          /* +0x00 */
  union {                                   /* +0x04..+0x17 */
    uint32_t reply_vtable;
    uint8_t  reply_ctx[0x14];
  };
  void     *tx_msg;                         /* +0x18 */
  int       lock_obj[6];                    /* +0x1c..+0x33 */
  uint32_t  event_flg[7];                   /* +0x34..+0x4f */
  uint8_t   busy_flag;                      /* +0x50 */
  uint8_t   flag;                           /* +0x51 */
  uint8_t   _pad_52[2];                     /* +0x52..+0x53 */
  int      *listeners[4][4];                /* +0x54..+0x93 */
} CpucomSvcChannel;

typedef char _svc_ch_size_check[(sizeof(CpucomSvcChannel) == 0x94) ? 1 : -1];
typedef char _svc_ch_off_vtable_check[(offsetof(CpucomSvcChannel, vtable) == 0x00) ? 1 : -1];
typedef char _svc_ch_off_reply_vtable_check[(offsetof(CpucomSvcChannel, reply_vtable) == 0x04) ? 1 : -1];
typedef char _svc_ch_off_tx_msg_check[(offsetof(CpucomSvcChannel, tx_msg) == 0x18) ? 1 : -1];
typedef char _svc_ch_off_lock_obj_check[(offsetof(CpucomSvcChannel, lock_obj) == 0x1c) ? 1 : -1];
typedef char _svc_ch_off_event_flg_check[(offsetof(CpucomSvcChannel, event_flg) == 0x34) ? 1 : -1];
typedef char _svc_ch_off_busy_flag_check[(offsetof(CpucomSvcChannel, busy_flag) == 0x50) ? 1 : -1];
typedef char _svc_ch_off_flag_check[(offsetof(CpucomSvcChannel, flag) == 0x51) ? 1 : -1];
typedef char _svc_ch_off_listeners_check[(offsetof(CpucomSvcChannel, listeners) == 0x54) ? 1 : -1];

/* CpucomStatusCtx (cls_105a78c0, Unit 141) — inherits cls_105a7bf0 base (+0x04..+0x47) */
typedef struct CpucomStatusCtx {
  uint32_t vtable;                          /* +0x00 */
  uint8_t  reply_ctx[0x0c];                 /* +0x04..+0x0f (address +0x04 passed as reply_ctx) */
  uint8_t *buf_ptr;                         /* +0x10 */
  uint8_t  _pad_14[4];                      /* +0x14..+0x17 */
  void    *tx_msg;                          /* +0x18 */
  int      lock_obj[6];                     /* +0x1c..+0x33 */
  uint32_t event_flg[5];                    /* +0x34..+0x47 */
  uint8_t  shadow_buf[8];                   /* +0x48..+0x4f */
  int     *listeners[1][4];                 /* +0x50..+0x5f */
  uint8_t  dirty_flag;                      /* +0x60 */
  uint8_t  _pad_61[3];                      /* +0x61..+0x63 */
} CpucomStatusCtx;

typedef char _status_ctx_size_check[(sizeof(CpucomStatusCtx) == 0x64) ? 1 : -1];
typedef char _status_ctx_off_vtable_check[(offsetof(CpucomStatusCtx, vtable) == 0x00) ? 1 : -1];
typedef char _status_ctx_off_reply_ctx_check[(offsetof(CpucomStatusCtx, reply_ctx) == 0x04) ? 1 : -1];
typedef char _status_ctx_off_buf_ptr_check[(offsetof(CpucomStatusCtx, buf_ptr) == 0x10) ? 1 : -1];
typedef char _status_ctx_off_tx_msg_check[(offsetof(CpucomStatusCtx, tx_msg) == 0x18) ? 1 : -1];
typedef char _status_ctx_off_lock_obj_check[(offsetof(CpucomStatusCtx, lock_obj) == 0x1c) ? 1 : -1];
typedef char _status_ctx_off_event_flg_check[(offsetof(CpucomStatusCtx, event_flg) == 0x34) ? 1 : -1];
typedef char _status_ctx_off_shadow_buf_check[(offsetof(CpucomStatusCtx, shadow_buf) == 0x48) ? 1 : -1];
typedef char _status_ctx_off_listeners_check[(offsetof(CpucomStatusCtx, listeners) == 0x50) ? 1 : -1];
typedef char _status_ctx_off_dirty_flag_check[(offsetof(CpucomStatusCtx, dirty_flag) == 0x60) ? 1 : -1];

/* CpucomDispChannel (cls_105a7a9c, Unit 141) — sizeof == 0x58 */
typedef struct CpucomDispChannel {
  uint32_t vtable;                          /* +0x00 */
  uint32_t sub_vtable;                      /* +0x04 */
  uint8_t  _pad_08[0x40];                   /* +0x08..+0x47 */
  int     *listeners[4];                    /* +0x48..+0x57 */
} CpucomDispChannel;

typedef char _disp_ch_size_check[(sizeof(CpucomDispChannel) == 0x58) ? 1 : -1];
typedef char _disp_ch_off_vtable_check[(offsetof(CpucomDispChannel, vtable) == 0x00) ? 1 : -1];
typedef char _disp_ch_off_sub_vtable_check[(offsetof(CpucomDispChannel, sub_vtable) == 0x04) ? 1 : -1];
typedef char _disp_ch_off_listeners_check[(offsetof(CpucomDispChannel, listeners) == 0x48) ? 1 : -1];

/* CpucomPollTimeout (cls_105a7df8, Unit 143) — sizeof == 0x30 */
typedef struct CpucomPollTimeout {
  uint32_t vtable;                          /* +0x00 */
  uint8_t  _pad_04[0x08];                   /* +0x04..+0x0b */
  uint8_t  timer_obj[0x1c];                 /* +0x0c..+0x27 */
  uint8_t  expired;                         /* +0x28 */
  uint8_t  armed;                           /* +0x29 */
  uint8_t  _pad_2a[2];                      /* +0x2a..+0x2b */
  int     *listener;                        /* +0x2c */
} CpucomPollTimeout;

typedef char _poll_to_size_check[(sizeof(CpucomPollTimeout) == 0x30) ? 1 : -1];
typedef char _poll_to_off_vtable_check[(offsetof(CpucomPollTimeout, vtable) == 0x00) ? 1 : -1];
typedef char _poll_to_off_timer_obj_check[(offsetof(CpucomPollTimeout, timer_obj) == 0x0c) ? 1 : -1];
typedef char _poll_to_off_expired_check[(offsetof(CpucomPollTimeout, expired) == 0x28) ? 1 : -1];
typedef char _poll_to_off_armed_check[(offsetof(CpucomPollTimeout, armed) == 0x29) ? 1 : -1];
typedef char _poll_to_off_listener_check[(offsetof(CpucomPollTimeout, listener) == 0x2c) ? 1 : -1];

/* CpucomIrq15Task (cls_105a7ea0, Unit 143) — sizeof == 0x60 */
typedef struct CpucomIrq15Task {
  uint32_t vtable;                          /* +0x00 */
  uint32_t cb_vtable;                       /* +0x04 (cb_subobj at &self->cb_vtable) */
  uint32_t observer_vtable;                 /* +0x08 */
  uint8_t  task_obj[0x10];                  /* +0x0c..+0x1b */
  uint32_t task_vtable;                     /* +0x1c */
  union {                                   /* +0x20..+0x27 */
    uint32_t irq_listener_vtable;
    int      irq_listener[2];
  };
  uint32_t wake_flg[2];                     /* +0x28..+0x2f */
  void    *status_ctx;                      /* +0x30 */
  int     *irq_drv;                         /* +0x34 */
  void    *transport;                       /* +0x38 */
  uint8_t  idle_req[0x24];                  /* +0x3c..+0x5f */
} CpucomIrq15Task;

typedef char _irq15_size_check[(sizeof(CpucomIrq15Task) == 0x60) ? 1 : -1];
typedef char _irq15_off_vtable_check[(offsetof(CpucomIrq15Task, vtable) == 0x00) ? 1 : -1];
typedef char _irq15_off_cb_vtable_check[(offsetof(CpucomIrq15Task, cb_vtable) == 0x04) ? 1 : -1];
typedef char _irq15_off_observer_vtable_check[(offsetof(CpucomIrq15Task, observer_vtable) == 0x08) ? 1 : -1];
typedef char _irq15_off_task_obj_check[(offsetof(CpucomIrq15Task, task_obj) == 0x0c) ? 1 : -1];
typedef char _irq15_off_task_vtable_check[(offsetof(CpucomIrq15Task, task_vtable) == 0x1c) ? 1 : -1];
typedef char _irq15_off_irq_listener_check[(offsetof(CpucomIrq15Task, irq_listener) == 0x20) ? 1 : -1];
typedef char _irq15_off_wake_flg_check[(offsetof(CpucomIrq15Task, wake_flg) == 0x28) ? 1 : -1];
typedef char _irq15_off_status_ctx_check[(offsetof(CpucomIrq15Task, status_ctx) == 0x30) ? 1 : -1];
typedef char _irq15_off_irq_drv_check[(offsetof(CpucomIrq15Task, irq_drv) == 0x34) ? 1 : -1];
typedef char _irq15_off_transport_check[(offsetof(CpucomIrq15Task, transport) == 0x38) ? 1 : -1];
typedef char _irq15_off_idle_req_check[(offsetof(CpucomIrq15Task, idle_req) == 0x3c) ? 1 : -1];

/* Genuine virtual-call inline helpers (ZERO field-getter pointer math) */

static inline uint8_t cpucom_resp_get_byte(void *self, int idx, uint8_t default_val)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)self;
  return vt[7].fn((uint8_t *)self + vt[7].adj, idx, default_val);
}

static inline void cpucom_msg_set_byte(void *self, int idx, uint8_t val, uint8_t default_val)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)self;
  vt[9].fn((uint8_t *)self + vt[9].adj, idx, val, default_val);
}

static inline void cpucom_msg_set_bytes(void *self, void *buf, int len)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)self;
  vt[10].fn((uint8_t *)self + vt[10].adj, buf, len);
}

static inline void *cpucom_get_tx_buf(void *self)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)self;
  return (void *)vt[13].fn((uint8_t *)self + vt[13].adj);
}

static inline bool listener_is_active(int *listener)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)listener;
  return vt[2].fn((uint8_t *)listener + vt[2].adj) != 0;
}

static inline void listener_on_event(int *listener, uint32_t evt, uint32_t arg)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)listener;
  vt[3].fn((uint8_t *)listener + vt[3].adj, evt, arg);
}

static inline void listener_notify_slot2(int *listener)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)listener;
  vt[2].fn((uint8_t *)listener + vt[2].adj);
}

#endif /* CPUCOM_CHANNEL_H */
