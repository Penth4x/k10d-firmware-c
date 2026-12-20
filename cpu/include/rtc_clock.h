/* ---------------------------------------------------------------------------
 * rtc_clock.h — RtcClock class (vtable 0x105a8fd0, 0x0c bytes, 34 methods)
 *
 * Real-time clock, world-time city/DST offset, Gregorian calendar <-> epoch
 * seconds, and RTOS 48-bit millisecond system time driver (Units 153-155).
 * --------------------------------------------------------------------------- */
#ifndef RTC_CLOCK_H
#define RTC_CLOCK_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

typedef struct RtcClock {
  uint32_t vtable;   /* +0x00: 0x105a8fd0 (cls_1059e4e0) */
  void    *rtc_hw;   /* +0x04: table entry 0xb1 (hardware RTC) */
  void    *settings; /* +0x08: camera settings working copy */
} RtcClock;

_Static_assert(offsetof(RtcClock, vtable)   == 0x00, "RtcClock.vtable");
_Static_assert(offsetof(RtcClock, rtc_hw)   == 0x04, "RtcClock.rtc_hw");
_Static_assert(offsetof(RtcClock, settings) == 0x08, "RtcClock.settings");
_Static_assert(sizeof(RtcClock)             == 0x0c, "RtcClock size");

RtcClock *rtc_clock_new(RtcClock *self);
void rtc_clock_delete(RtcClock *self, uint flags);
uint32_t rtc_clock_init(RtcClock *self);
uint32_t rtc_clock_stub_true(void);
uint32_t rtc_clock_stub_noop(uint32_t arg1);
int rtc_clock_hw_write_time(RtcClock *self,uint16_t *arg2);
void rtc_clock_hw_read_time(RtcClock *self,void *arg2);
void rtc_clock_reset_sys_time(RtcClock *self);
void rtc_clock_set_epoch_default(RtcClock *self);
void rtc_clock_set_local_time(RtcClock *self,void *arg2);
void rtc_clock_set_unix_sec(RtcClock *self,uint32_t arg2);
void rtc_clock_set_sys_ms(RtcClock *self,ushort *arg2);
void rtc_clock_get_local_time(RtcClock *self,void *arg2);
void rtc_clock_get_home_and_dest(RtcClock *self,uint16_t *arg2,uint16_t *arg3);
void rtc_clock_get_home_time(RtcClock *self,uint16_t *arg2,uint32_t arg3,uint8_t arg4);
uint32_t rtc_clock_get_unix_sec(RtcClock *self,void *arg2);
void rtc_clock_get_sys_ms_fwd(RtcClock *self, uint16_t *out_ms);
uint32_t rtc_clock_get_home_city(RtcClock *self);
uint32_t rtc_clock_get_dest_city(RtcClock *self);
bool rtc_clock_is_home_dst(RtcClock *self);
bool rtc_clock_is_dest_dst(RtcClock *self);
bool rtc_clock_is_dest_active(RtcClock *self);
uint32_t rtc_clock_get_active_city(RtcClock *self);
uint rtc_clock_is_active_dst(RtcClock *self);
uint32_t rtc_clock_elapsed_ms(RtcClock *self,void *arg2);
int rtc_clock_diff_ms(RtcClock *self,short *arg2,short *arg3);
void rtc_clock_sec_to_date(RtcClock *self,uint16_t *arg2,int arg3,uint32_t arg4, uint8_t arg5);
void rtc_clock_date_to_sec(RtcClock *self,int *arg2,uint16_t *arg3,uint32_t arg4, uint8_t arg5);
void rtc_clock_sec_to_ms48(RtcClock *self,uint16_t *arg2,uint arg3);
uint32_t rtc_clock_ms48_to_sec(RtcClock *self,int *arg2,ushort *arg3);
int rtc_clock_city_tz_offset_sec(RtcClock *self,int arg2,int arg3);
bool rtc_clock_rtos_set_tim(RtcClock *self,ushort *arg2);
bool rtc_clock_rtos_get_tim(RtcClock *self,uint16_t *arg2);
uint32_t rtc_clock_static_init(uint32_t arg1);

#endif /* RTC_CLOCK_H */
