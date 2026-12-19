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
