/* CPUCOM channel typed inline helpers — zero vtbl_entry soup in .c files */
#ifndef CPUCOM_CHANNEL_H
#define CPUCOM_CHANNEL_H

#include <stdint.h>
#include "frv_intrinsics.h"

/* Channel field getters (offsets from cls_105a7320 object) */
static inline void *cpucom_get_reply_ctx(int ch)
{
  return (void *)(ch + 4);
}

static inline void *cpucom_get_tx_msg(int ch)
{
  return *(void **)(ch + 0x18);
}

static inline int *cpucom_get_lock_obj(int ch)
{
  return (int *)(ch + 0x1c);
}

static inline uint32_t *cpucom_get_event_flg(int ch)
{
  return (uint32_t *)(ch + 0x34);
}

static inline uint8_t cpucom_get_busy_flag(int ch)
{
  return *(uint8_t *)(ch + 0x50);
}

static inline void cpucom_set_busy_flag(int ch, uint8_t val)
{
  *(uint8_t *)(ch + 0x50) = val;
}

static inline uint8_t cpucom_get_flag(int ch)
{
  return *(uint8_t *)(ch + 0x51);
}

static inline void cpucom_set_flag(int ch, uint8_t val)
{
  *(uint8_t *)(ch + 0x51) = val;
}

/* Vtable slot helpers (exact arities for check_vtable_call_arity.py) */
static inline uint8_t cpucom_resp_get_byte(int ch, int idx, uint8_t default_val)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)ch;
  return vt[7].fn((uint8_t *)ch + vt[7].adj, idx, default_val);
}

static inline void cpucom_msg_set_byte(int ch, int idx, uint8_t val, uint8_t default_val)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)ch;
  vt[9].fn((uint8_t *)ch + vt[9].adj, idx, val, default_val);
}

static inline void cpucom_msg_set_bytes(int ch, void *buf, int len)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)ch;
  vt[10].fn((uint8_t *)ch + vt[10].adj, buf, len);
}

static inline void *cpucom_get_tx_buf(int ch)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)ch;
  return (void *)vt[13].fn((uint8_t *)ch + vt[13].adj);
}

/* Listener helpers (listeners[ch][0..3] at +0x54, 4 slots per channel) */
static inline int *cpucom_get_listener(int ch, int channel, int slot)
{
  return *(int **)(ch + 0x54 + channel * 16 + slot * 4);
}

static inline void cpucom_set_listener(int ch, int channel, int slot, int *listener)
{
  *(int **)(ch + 0x54 + channel * 16 + slot * 4) = listener;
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

/* Unit 141 helpers — CPUCOM Cmd 0x01 status context (cls_105a78c0) + cls_105a7a9c display */
/* Status context fields: +0x10 buf ptr, +0x48 5B shadow buf, +0x50 listeners, +0x60 dirty flag */
static inline uint8_t *cpucom_status_get_buf_ptr(int ctx)
{
  return *(uint8_t **)(ctx + 0x10);
}

static inline void *cpucom_status_get_shadow_buf(int ctx)
{
  return (void *)(ctx + 0x48);
}

static inline uint8_t cpucom_status_get_dirty(int ctx)
{
  return *(uint8_t *)(ctx + 0x60);
}

static inline void cpucom_status_set_dirty(int ctx, uint8_t val)
{
  *(uint8_t *)(ctx + 0x60) = val;
}

/* Status context listeners at +0x50 (NOT Unit 138's +0x54!) */
static inline int *cpucom_status_get_listener(int ctx, int channel, int slot)
{
  return *(int **)(ctx + 0x50 + channel * 16 + slot * 4);
}

/* cls_105a7a9c display channel: 4 listener slots at +0x48 (single channel, param_2 < 1) */
static inline int *cpucom_disp_get_listener(int ch, int slot)
{
  return *(int **)(ch + 0x48 + slot * 4);
}

static inline void cpucom_disp_set_listener(int ch, int slot, int *listener)
{
  *(int **)(ch + 0x48 + slot * 4) = listener;
}

/* CpucomPollTimeout (cls_105a7df8) typed helpers */
static inline void *cpucom_timeout_get_timer_obj(int obj)
{
  return (void *)(obj + 0x0c);
}

static inline uint8_t cpucom_timeout_read_expired(int obj)
{
  return *(uint8_t *)(obj + 0x28);
}

static inline void cpucom_timeout_write_expired(int obj, uint8_t v)
{
  *(uint8_t *)(obj + 0x28) = v;
}

static inline uint8_t cpucom_timeout_read_armed(int obj)
{
  return *(uint8_t *)(obj + 0x29);
}

static inline void cpucom_timeout_write_armed(int obj, uint8_t v)
{
  *(uint8_t *)(obj + 0x29) = v;
}

static inline int *cpucom_timeout_get_listener(int obj)
{
  return *(int **)(obj + 0x2c);
}



/* CpucomIrq15Task (cls_105a7ea0) typed helpers */
static inline void *cpucom_irq15_get_cb_subobj(int obj)
{
  return (void *)(obj + 0x04);
}

static inline void *cpucom_irq15_get_task_obj(int obj)
{
  return (void *)(obj + 0x0c);
}

static inline int *cpucom_irq15_get_irq_listener(int obj)
{
  return (int *)(obj + 0x20);
}

static inline uint32_t *cpucom_irq15_get_wake_flg(int obj)
{
  return (uint32_t *)(obj + 0x28);
}

static inline void *cpucom_irq15_get_status_ctx(int obj)
{
  return *(void **)(obj + 0x30);
}

static inline int *cpucom_irq15_get_irq_drv(int obj)
{
  return *(int **)(obj + 0x34);
}

static inline void *cpucom_irq15_get_transport(int obj)
{
  return *(void **)(obj + 0x38);
}

static inline uint8_t *cpucom_irq15_get_idle_req(int obj)
{
  return (uint8_t *)(obj + 0x3c);
}

#endif /* CPUCOM_CHANNEL_H */
