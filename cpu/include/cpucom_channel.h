/* ---------------------------------------------------------------------------
 * cpucom_channel.h — Shared CPUCOM virtual-call inline helpers
 *
 * Included by the 5 per-class CPUCOM headers:
 *   cpucom_svc_channel.h, cpucom_status_ctx.h, cpucom_disp_channel.h,
 *   cpucom_poll_timeout.h, cpucom_irq15_task.h
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_CHANNEL_H
#define CPUCOM_CHANNEL_H

#include <stdint.h>
#include <stddef.h>
#include "frv_intrinsics.h"
#include "cpucom_channel_base.h"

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
