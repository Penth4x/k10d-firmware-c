#include "test_runner.h"
#include "funcs.h"
#include "calendar_date.h"

static void test_leap_year_rules(void)
{
    CalendarDate d;
    ASSERT_EQ_U32(calendar_is_leap_year(&d, 1900), 0);
    ASSERT_EQ_U32(calendar_is_leap_year(&d, 2000), 1);
    ASSERT_EQ_U32(calendar_is_leap_year(&d, 2004), 1);
    ASSERT_EQ_U32(calendar_is_leap_year(&d, 2006), 0);
    ASSERT_EQ_U32(calendar_is_leap_year(&d, 2007), 0);
    ASSERT_EQ_U32(calendar_is_leap_year(&d, 2024), 1);
    ASSERT_EQ_U32(calendar_is_leap_year(&d, 2100), 0);
    ASSERT_EQ_U32(calendar_is_leap_year(&d, 2400), 1);
}

static void test_days_in_month_and_clamping(void)
{
    CalendarDate d;
    const uint8_t non_leap[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    for (int m = 1; m <= 12; m++) {
        ASSERT_EQ_U32(calendar_days_in_month(&d, 2006, m), non_leap[m - 1]);
    }
    /* Leap year Feb = 29; century non-leap 1900 Feb = 28; 2000 Feb = 29 */
    ASSERT_EQ_U32(calendar_days_in_month(&d, 2004, 2), 29);
    ASSERT_EQ_U32(calendar_days_in_month(&d, 1900, 2), 28);
    ASSERT_EQ_U32(calendar_days_in_month(&d, 2000, 2), 29);
    /* Out-of-range month > 12 clamps to index 12 (31) */
    ASSERT_EQ_U32(calendar_days_in_month(&d, 2006, 13), 31);
    ASSERT_EQ_U32(calendar_days_in_month(&d, 2006, 99), 31);

    calendar_date_new(&d, 2024, 2, 1, 4, 12, 30, 45);
    ASSERT_EQ_U32(calendar_date_days_in_month(&d), 29);
    calendar_date_set_year(&d, 2025);
    ASSERT_EQ_U32(calendar_date_days_in_month(&d), 28);
}

static void test_new_copy_and_setters(void)
{
    CalendarDate a, b;
    calendar_date_new(&a, 2006, 11, 22, 3, 14, 35, 59);
    ASSERT_EQ_U32(a.year, 2006);
    ASSERT_EQ_U32(a.month, 11);
    ASSERT_EQ_U32(a.day, 22);
    ASSERT_EQ_U32(a.weekday, 3);
    ASSERT_EQ_U32(a.hour, 14);
    ASSERT_EQ_U32(a.minute, 35);
    ASSERT_EQ_U32(a.second, 59);

    calendar_date_copy(&b, &a);
    ASSERT_MEM_EQ(&a, &b, sizeof(CalendarDate));
    /* Self-copy is a safe no-op */
    calendar_date_copy(&a, &a);
    ASSERT_MEM_EQ(&a, &b, sizeof(CalendarDate));

    /* Month clamping [1, 12] */
    calendar_date_set_month(&a, 0);
    ASSERT_EQ_U32(a.month, 1);
    calendar_date_set_month(&a, -5);
    ASSERT_EQ_U32(a.month, 1);
    calendar_date_set_month(&a, 15);
    ASSERT_EQ_U32(a.month, 12);
    calendar_date_set_month(&a, 2);
    ASSERT_EQ_U32(a.month, 2);

    /* Day clamping with check_month=0 (cap 31) vs check_month=1 (Feb 2006 -> 28) */
    calendar_date_set_day(&a, 0, 1);
    ASSERT_EQ_U32(a.day, 1);
    calendar_date_set_day(&a, 35, 0);
    ASSERT_EQ_U32(a.day, 31);
    calendar_date_set_day(&a, 31, 1);
    ASSERT_EQ_U32(a.day, 28);
    calendar_date_set_year(&a, 2008);
    calendar_date_set_day(&a, 31, 1);
    ASSERT_EQ_U32(a.day, 29);

    /* Explicit year/month day clamping */
    calendar_date_set_day_for_ym(&a, 31, 2006, 4);
    ASSERT_EQ_U32(a.day, 30);
    calendar_date_set_day_for_ym(&a, -3, 2006, 4);
    ASSERT_EQ_U32(a.day, 1);

    /* Hour/minute/second upper caps */
    calendar_date_set_hour(&a, 25);
    ASSERT_EQ_U32(a.hour, 23);
    calendar_date_set_minute(&a, 99);
    ASSERT_EQ_U32(a.minute, 59);
    calendar_date_set_second(&a, 60);
    ASSERT_EQ_U32(a.second, 59);
}

static void test_delete_flags(void)
{
    CalendarDate *heap_d = (CalendarDate *)heap_alloc((void *)sizeof(CalendarDate));
    ASSERT_TRUE(heap_d != NULL);
    calendar_date_new(heap_d, 2007, 1, 1, 1, 0, 0, 0);
    /* flags & 1 == 0 must NOT free */
    calendar_date_delete(heap_d, 2);
    ASSERT_EQ_I32(k10d_host_live_allocs(), 1);
    /* flags & 1 == 1 MUST free */
    calendar_date_delete(heap_d, 1);
    ASSERT_EQ_I32(k10d_host_live_allocs(), 0);
    /* NULL delete must be safe */
    calendar_date_delete(NULL, 1);
}

int main(void)
{
    RUN_TEST(test_leap_year_rules);
    RUN_TEST(test_days_in_month_and_clamping);
    RUN_TEST(test_new_copy_and_setters);
    RUN_TEST(test_delete_flags);
    TEST_SUITE_SUMMARY("CalendarDate");
}
