/* CalendarDate (0x08 bytes, 4 methods in Unit 130) — Gregorian date helpers. */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "calendar_date.h"

/* @k10d calendar_date_days_in_month @ 0x1045c840
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads two bytes from a pointer and passes them to a helper function, returning the
 *   helper's byte result.
 * summary:
 *   The function dereferences param_1 to get a 16-bit value and the next byte, then calls
 *   calendar_days_in_month with the pointer and these two values. It returns the byte
 *   result from the callee. The specific role of the helper is unknown.
 * @end */
uint calendar_date_days_in_month(CalendarDate *self)
{
  return (uint)calendar_days_in_month(self, (uint)self->year, (int)self->month);
}

/* @k10d calendar_days_in_month @ 0x1045c84e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a byte from a lookup table indexed by a clamped parameter, with a special case
 *   for index 2.
 * summary:
 *   The function clamps param_3 to a maximum of 0xc and uses it as an index into the table
 *   at DAT_105a5c1c. If param_3 is exactly 2, it calls calendar_is_leap_year with param_1
 *   and param_2; if that call returns non-zero, the function returns 0x1d instead of the
 *   table value. Otherwise, it returns the byte from the table at the clamped index.
 * @end */
uint8_t calendar_days_in_month(CalendarDate *self, uint year, int month)
{
  int idx = (month < 13) ? month : 12;
  uint8_t days = DAT_105a5c1c[idx];
  if ((month == 2) && (calendar_is_leap_year(self, year) != 0)) {
    days = 29;
  }
  return days;
}

/* @k10d calendar_date_is_leap_year @ 0x1045c876
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes a pointer and its first 16-bit value to a helper function.
 * summary:
 *   The function takes a ushort pointer, dereferences the first element, and passes both
 *   the pointer and that value as arguments to calendar_is_leap_year. It performs no other
 *   operations or side effects.
 * @end */
void calendar_date_is_leap_year(CalendarDate *self)
{
  calendar_is_leap_year(self, (uint)self->year);
}

/* @k10d calendar_is_leap_year @ 0x1045c880
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns 1 if param_2 is a multiple of 400 or a multiple of 4 but not of 100.
 * summary:
 *   The function performs two arithmetic checks on the unsigned integer param_2. It first
 *   tests if param_2 is evenly divisible by 400. If not, it tests if param_2 is aligned to
 *   a 4-byte boundary (multiple of 4) but is not a multiple of 100. It returns 1 if either
 *   condition is true, otherwise 0. No memory access or side effects are observed.
 * @end */
uint32_t calendar_is_leap_year(CalendarDate *self, uint year)
{
  (void)self;
  if ((year == (year / 400u) * 400u) ||
      ((year == (year & 0xfffffffcu)) && (year != (year / 100u) * 100u))) {
    return 1;
  }
  return 0;
}

/* @k10d alloc_and_init_small_struct_1045c524 @ 0x1045c524
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
void calendar_date_new(void *date, uint32_t year, uint32_t month, uint32_t day,
                       uint8_t weekday, uint8_t hour, uint8_t minute, uint8_t second)
{
  CalendarDate *self;

  /* If date is null, allocate an 8-byte record; skip init if alloc fails. */
  if ((date != (void *)0x0) ||
     (date = heap_alloc((void *)8), date != (void *)0x0)) {
    self = (CalendarDate *)date;
    self->year    = (uint16_t)year;
    self->month   = (uint8_t)month;
    self->day     = (uint8_t)day;
    self->weekday = weekday;
    self->hour    = hour;
    self->minute  = minute;
    self->second  = second;
  }
}

/* @k10d free_heap_if_flag_set_1045c56c @ 0x1045c56c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
void calendar_date_delete(void *date, uint flags)
{
  if ((date != 0) && ((flags & 1) != 0)) {
    heap_free(date);
  }
}

/* @k10d copy_eight_bytes_1045c584 @ 0x1045c584
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
void calendar_date_copy(void *dst, const void *src)
{
  CalendarDate *d = (CalendarDate *)dst;
  const CalendarDate *s = (const CalendarDate *)src;

  if (src != dst) {
    d->year    = s->year;
    d->month   = s->month;
    d->day     = s->day;
    d->weekday = s->weekday;
    d->hour    = s->hour;
    d->minute  = s->minute;
    d->second  = s->second;
  }
}

/* @k10d store_second_word @ 0x1045c5b2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Writes the second argument into the memory location pointed to by the first argument.
 * summary:
 *   This function performs a simple 16-bit store operation. It takes a pointer (param_1)
 *   and a value (param_2) and writes the value to the address specified by the pointer. It
 *   has no callees and no other side effects.
 * @end */
void calendar_date_set_year(void *date, uint16_t year)
{
  CalendarDate *self = (CalendarDate *)date;
  self->year = year;
}

/* @k10d set_clamped_byte_field @ 0x1045c5b6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Clamps param_2 to the range [1, 12] and stores it as a byte at offset 2 of param_1.
 * summary:
 *   The function enforces a minimum value of 1 and a maximum value of 0xc (12) on the
 *   integer argument param_2. It then writes the resulting value into the third byte
 *   (offset 2) of the memory block pointed to by param_1. No other side effects or callees
 *   are present.
 * @end */
void calendar_date_set_month(void *date, int month)
{
  CalendarDate *self = (CalendarDate *)date;
  if (month < 1) {
    month = 1;
  }
  else if (0xc < month) {
    month = 0xc;
  }
  self->month = (uint8_t)month;
}

/* @k10d clamp_and_store_byte_at_offset3 @ 0x1045c5ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
void calendar_date_set_day(void *date, uint day, int check_month)
{
  CalendarDate *self = (CalendarDate *)date;
  uint max_day;

  if ((int)day < 1) {
    self->day = 1;
  }
  else {
    if (check_month == 0) {
      max_day = 0x1f;
    }
    else {
      max_day = calendar_date_days_in_month(self) & 0xff;
    }
    if ((int)day <= (int)max_day) {
      max_day = day;
    }
    self->day = (uint8_t)max_day;
  }
}

/* @k10d clamp_and_store_byte_at_offset_3 @ 0x1045c5fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
void calendar_date_set_day_for_ym(void *date, int day, uint year, int month)
{
  CalendarDate *self = (CalendarDate *)date;
  byte max_day;

  if (day < 1) {
    self->day = 1;
  }
  else {
    max_day = calendar_days_in_month(self, year, month);
    if (day <= (int)(uint)max_day) {
      max_day = (byte)day;
    }
    self->day = max_day;
  }
}

/* @k10d store_capped_byte_at_offset @ 0x1045c62a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
void calendar_date_set_hour(void *date, int hour)
{
  CalendarDate *self = (CalendarDate *)date;
  if (0x17 < hour) {
    hour = 0x17;
  }
  self->hour = (uint8_t)hour;
}

/* @k10d store_clamped_byte_at_offset_6 @ 0x1045c638
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
void calendar_date_set_minute(void *date, int minute)
{
  CalendarDate *self = (CalendarDate *)date;
  if (0x3b < minute) {
    minute = 0x3b;
  }
  self->minute = (uint8_t)minute;
}

/* @k10d store_clamped_byte_at_offset_7 @ 0x1045c646
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
void calendar_date_set_second(void *date, int second)
{
  CalendarDate *self = (CalendarDate *)date;
  if (0x3b < second) {
    second = 0x3b;
  }
  self->second = (uint8_t)second;
}
