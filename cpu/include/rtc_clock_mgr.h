/* ---------------------------------------------------------------------------
 * rtc_clock_mgr.h — RtcClockMgr singleton (vtable 0x105a9000, 0x08 bytes, 6 methods)
 *
 * Singleton at 0x8004876c (guard _DAT_80048774, atexit 0x8000fec8) owning
 * the RtcClock instance (Units 155+156).
 * --------------------------------------------------------------------------- */
#ifndef RTC_CLOCK_MGR_H
#define RTC_CLOCK_MGR_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "rtc_clock.h"

typedef struct RtcClockMgr {
  uint32_t  vtable; /* +0x00: &DAT_105a9000 */
  RtcClock *clock;  /* +0x04: owned 0x0c-byte RtcClock */
} RtcClockMgr;

_Static_assert(offsetof(RtcClockMgr, vtable) == 0x00, "RtcClockMgr.vtable");
_Static_assert(offsetof(RtcClockMgr, clock)  == 0x04, "RtcClockMgr.clock");
_Static_assert(sizeof(RtcClockMgr)           == 0x08, "RtcClockMgr size");

RtcClockMgr *rtc_clock_mgr_get_instance(void);
void         rtc_clock_mgr_init(RtcClockMgr *self);
uint32_t     rtc_clock_mgr_start(RtcClockMgr *self);
void         rtc_clock_mgr_shutdown(RtcClockMgr *self);
RtcClockMgr *rtc_clock_mgr_new(RtcClockMgr *self);
void         rtc_clock_mgr_delete(RtcClockMgr *self, uint flags);

#endif /* RTC_CLOCK_MGR_H */
