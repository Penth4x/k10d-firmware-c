/* ---------------------------------------------------------------------------
 * rtos_alarm.h — RtosAlarm class (vtable 0x105a2a8c, 0x8 bytes, 6 methods)
 *
 * REALOS / uITRON alarm handler C++ wrapper (acre_alm / sta_alm / stp_alm).
 * --------------------------------------------------------------------------- */
#ifndef K10D_RTOS_ALARM_H
#define K10D_RTOS_ALARM_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"

#ifndef K10D_RTOS_ALARM_TYPE_DEFINED
#define K10D_RTOS_ALARM_TYPE_DEFINED
typedef struct RtosAlarm {
  int32_t  alm_id;  /* +0x00: REALOS alarm handler ID (from acre_alm) */
  uint32_t vtable;  /* +0x04: vtable pointer (DAT_105a2a8c) */
} RtosAlarm;
_Static_assert(sizeof(RtosAlarm) == 0x8, "RtosAlarm size");
_Static_assert(offsetof(RtosAlarm, alm_id) == 0x0, "RtosAlarm.alm_id");
_Static_assert(offsetof(RtosAlarm, vtable) == 0x4, "RtosAlarm.vtable");
#endif

void rtos_alarm_new(RtosAlarm *self);
void rtos_alarm_delete(RtosAlarm *self, uint flags);
bool rtos_alarm_create(RtosAlarm *self);
bool rtos_alarm_start(RtosAlarm *self, int timeout);
bool rtos_alarm_stop(RtosAlarm *self);
void rtos_alarm_trampoline(RtosAlarm *self);

#endif /* K10D_RTOS_ALARM_H */
