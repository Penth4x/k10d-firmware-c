/* ---------------------------------------------------------------------------
 * cpucom_poll_timeout.h — CpucomPollTimeout class (vtable 0x105a7df8, 0x30 bytes, 9 methods)
 *
 * Timer wrapper for companion CPUCOM line-clear / poll timeouts (Unit 143).
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_POLL_TIMEOUT_H
#define CPUCOM_POLL_TIMEOUT_H

#include "cpucom_channel.h"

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

void    cpucom_timeout_on_expire(CpucomPollTimeout *self);
void    cpucom_timeout_start(CpucomPollTimeout *self, int duration);
void    cpucom_timeout_stop(CpucomPollTimeout *self);
uint8_t cpucom_timeout_is_expired(CpucomPollTimeout *self);
void    cpucom_timeout_mark_expired(CpucomPollTimeout *self);
void    cpucom_timeout_clear_expired(CpucomPollTimeout *self);
uint8_t cpucom_timeout_is_armed(CpucomPollTimeout *self);
void    cpucom_timeout_set_armed(CpucomPollTimeout *self, uint8_t value);
void    cpucom_timeout_notify_listener(CpucomPollTimeout *self, uint32_t event, uint32_t arg3);

#endif /* CPUCOM_POLL_TIMEOUT_H */
