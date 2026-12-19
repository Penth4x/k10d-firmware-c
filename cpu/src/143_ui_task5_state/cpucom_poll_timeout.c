/* ---------------------------------------------------------------------------
 * cpucom_poll_timeout.c — CpucomPollTimeout class (vtable 0x105a7df8, 0x30 bytes, 9 methods)
 *
 * Methods (in ROM address order):
 *   cpucom_timeout_on_expire       @ 0x10466f6e
 *   cpucom_timeout_start           @ 0x10466f8c
 *   cpucom_timeout_stop            @ 0x10466fb4
 *   cpucom_timeout_is_expired      @ 0x10466fd8
 *   cpucom_timeout_mark_expired    @ 0x10466fde
 *   cpucom_timeout_clear_expired   @ 0x10466fe6
 *   cpucom_timeout_is_armed        @ 0x10466fee
 *   cpucom_timeout_set_armed       @ 0x10466ff4
 *   cpucom_timeout_notify_listener @ 0x10466ffa
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_poll_timeout.h"

/* @k10d cpucom_timeout_on_expire @ 0x10466f6e
 * name: verified (on timer expiry: mark expired + notify listener with event 0x40002)
 * unit: 143_ui_task5_state
 * @end */
void cpucom_timeout_on_expire(CpucomPollTimeout *self)
{
  self->expired = 1;
  cpucom_timeout_notify_listener(self, 0x40002, 0);
}

/* @k10d cpucom_timeout_start @ 0x10466f8c
 * name: verified (clear expired, optionally arm + allocate timer)
 * unit: 143_ui_task5_state
 * @end */
void cpucom_timeout_start(CpucomPollTimeout *self, int duration)
{
  cpucom_timeout_clear_expired(self);
  if (duration != -1) {
    self->armed = 1;
    check_heap_alloc_success((int *)self->timer_obj, duration);
  }
}

/* @k10d cpucom_timeout_stop @ 0x10466fb4
 * name: verified (if armed, release timer + disarm)
 * unit: 143_ui_task5_state
 * @end */
void cpucom_timeout_stop(CpucomPollTimeout *self)
{
  if (self->armed != '\0') {
    check_kernel_object_id_valid((int *)self->timer_obj);
    self->armed = 0;
  }
}

/* @k10d cpucom_timeout_is_expired @ 0x10466fd8
 * name: verified (read expired flag at +0x28)
 * unit: 143_ui_task5_state
 * @end */
uint8_t cpucom_timeout_is_expired(CpucomPollTimeout *self)
{
  return self->expired;
}

/* @k10d cpucom_timeout_mark_expired @ 0x10466fde
 * name: verified (set expired flag at +0x28 = 1)
 * unit: 143_ui_task5_state
 * @end */
void cpucom_timeout_mark_expired(CpucomPollTimeout *self)
{
  self->expired = 1;
}

/* @k10d cpucom_timeout_clear_expired @ 0x10466fe6
 * name: verified (clear expired flag at +0x28 = 0)
 * unit: 143_ui_task5_state
 * @end */
void cpucom_timeout_clear_expired(CpucomPollTimeout *self)
{
  self->expired = 0;
}

/* @k10d cpucom_timeout_is_armed @ 0x10466fee
 * name: verified (read armed flag at +0x29)
 * unit: 143_ui_task5_state
 * @end */
uint8_t cpucom_timeout_is_armed(CpucomPollTimeout *self)
{
  return self->armed;
}

/* @k10d cpucom_timeout_set_armed @ 0x10466ff4
 * name: verified (set armed flag at +0x29)
 * unit: 143_ui_task5_state
 * @end */
void cpucom_timeout_set_armed(CpucomPollTimeout *self, uint8_t value)
{
  self->armed = value;
}

/* @k10d cpucom_timeout_notify_listener @ 0x10466ffa
 * name: verified (notify listener via vtable slot 3 on +0x2c with exact 3-arg arity)
 * unit: 143_ui_task5_state
 * @end */
void cpucom_timeout_notify_listener(CpucomPollTimeout *self, uint32_t event, uint32_t arg3)
{
  int *listener = self->listener;

  if (listener != NULL) {
    listener_on_event(listener, event, arg3);
  }
}
