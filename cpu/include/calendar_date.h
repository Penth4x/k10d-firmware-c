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
  uint8_t  fields[4];   /* +0x04..+0x07: weekday/hour/minute/second  */
} CalendarDate;

typedef char _calendar_date_size_check[(sizeof(CalendarDate) == 0x08) ? 1 : -1];
typedef char _calendar_date_off_year_check[(offsetof(CalendarDate, year) == 0x00) ? 1 : -1];
typedef char _calendar_date_off_month_check[(offsetof(CalendarDate, month) == 0x02) ? 1 : -1];
typedef char _calendar_date_off_day_check[(offsetof(CalendarDate, day) == 0x03) ? 1 : -1];

uint     calendar_date_days_in_month(CalendarDate *self);
uint8_t  calendar_days_in_month(CalendarDate *self, uint year, int month);
void     calendar_date_is_leap_year(CalendarDate *self);
uint32_t calendar_is_leap_year(CalendarDate *self, uint year);

#endif /* CALENDAR_DATE_H */
