/* ---------------------------------------------------------------------------
 * calendar_date.h — CalendarDate (0x08 bytes, 4 methods in Unit 130)
 *
 * Gregorian date helpers (days-in-month lookup with leap-year Feb-29 rule).
 * ROM days-per-month table lives at DAT_105a5c1c (13 bytes: index 0..12).
 * --------------------------------------------------------------------------- */
#ifndef CALENDAR_DATE_H
#define CALENDAR_DATE_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CalendarDate {
  uint16_t year;        /* +0x00: Gregorian year (e.g. 2006)         */
  uint8_t  month;       /* +0x02: month 1..12                        */
  uint8_t  day;         /* +0x03: day of month 1..31                 */
  uint8_t  weekday;     /* +0x04: weekday (0=Sun..6=Sat)             */
  uint8_t  hour;        /* +0x05: hour 0..23                         */
  uint8_t  minute;      /* +0x06: minute 0..59                       */
  uint8_t  second;      /* +0x07: second 0..59                       */
} CalendarDate;

typedef char _calendar_date_size_check[(sizeof(CalendarDate) == 0x08) ? 1 : -1];
typedef char _calendar_date_off_year_check[(offsetof(CalendarDate, year) == 0x00) ? 1 : -1];
typedef char _calendar_date_off_month_check[(offsetof(CalendarDate, month) == 0x02) ? 1 : -1];
typedef char _calendar_date_off_day_check[(offsetof(CalendarDate, day) == 0x03) ? 1 : -1];
typedef char _calendar_date_off_weekday_check[(offsetof(CalendarDate, weekday) == 0x04) ? 1 : -1];
typedef char _calendar_date_off_hour_check[(offsetof(CalendarDate, hour) == 0x05) ? 1 : -1];
typedef char _calendar_date_off_minute_check[(offsetof(CalendarDate, minute) == 0x06) ? 1 : -1];
typedef char _calendar_date_off_second_check[(offsetof(CalendarDate, second) == 0x07) ? 1 : -1];

uint     calendar_date_days_in_month(CalendarDate *self);
uint8_t  calendar_days_in_month(CalendarDate *self, uint year, int month);
void     calendar_date_is_leap_year(CalendarDate *self);
uint32_t calendar_is_leap_year(CalendarDate *self, uint year);

/* CalendarDate extension (10 functions, consolidated from 129_settings_pair_manager) */
void    calendar_date_new(void *date, uint32_t year, uint32_t month, uint32_t day,
                          uint8_t weekday, uint8_t hour, uint8_t minute, uint8_t second);
void    calendar_date_delete(void *date, uint flags);
void    calendar_date_copy(void *dst, const void *src);
void    calendar_date_set_year(void *date, uint16_t year);
void    calendar_date_set_month(void *date, int month);
void    calendar_date_set_day(void *date, uint day, int check_month);
void    calendar_date_set_day_for_ym(void *date, int day, uint year, int month);
void    calendar_date_set_hour(void *date, int hour);
void    calendar_date_set_minute(void *date, int minute);
void    calendar_date_set_second(void *date, int second);

#endif /* CALENDAR_DATE_H */
