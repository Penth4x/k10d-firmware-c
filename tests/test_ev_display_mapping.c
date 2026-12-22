#include "test_runner.h"
#include "ev_display_mapping.h"

static void test_ev_compensation_sign_and_tenths(void)
{
    /* Pentax 1/3 & 1/2 EV codes -> signed tenths-of-EV offsets */
    ASSERT_EQ_I32((int32_t)ev_map_code_to_value(0, 0x00), 0);
    ASSERT_EQ_I32((int32_t)ev_map_code_to_value(0, 0x03), -3);
    ASSERT_EQ_I32((int32_t)ev_map_code_to_value(0, 0x04), -5);
    ASSERT_EQ_I32((int32_t)ev_map_code_to_value(0, 0x05), -7);
    ASSERT_EQ_I32((int32_t)ev_map_code_to_value(0, 0x08), -10);
    ASSERT_EQ_I32((int32_t)ev_map_code_to_value(0, 0x10), -20);
    ASSERT_EQ_I32((int32_t)ev_map_code_to_value(0, 0xfd), +3);
    ASSERT_EQ_I32((int32_t)ev_map_code_to_value(0, 0xfc), +5);
    ASSERT_EQ_I32((int32_t)ev_map_code_to_value(0, 0xfb), +7);
    ASSERT_EQ_I32((int32_t)ev_map_code_to_value(0, 0xf8), +10);
    ASSERT_EQ_I32((int32_t)ev_map_code_to_value(0, 0xf0), +20);
    /* Unknown code returns 0 */
    ASSERT_EQ_I32((int32_t)ev_map_code_to_value(0, 0x77), 0);
}

static void test_ev_index_to_offset_enabled_flag(void)
{
    /* Disabled always returns 0 */
    ASSERT_EQ_U32(ev_map_index_to_offset_1045a954(0, 0, 0x08), 0);
    ASSERT_EQ_U32(ev_map_index_to_offset_1045a954(0, 0, 0xf8), 0);
    /* Enabled maps symmetric +/- EV steps to tenths */
    ASSERT_EQ_U32(ev_map_index_to_offset_1045a954(0, 1, 0x03), 3);
    ASSERT_EQ_U32(ev_map_index_to_offset_1045a954(0, 1, 0x04), 5);
    ASSERT_EQ_U32(ev_map_index_to_offset_1045a954(0, 1, 0x08), 10);
    ASSERT_EQ_U32(ev_map_index_to_offset_1045a954(0, 1, 0x10), 20);
}

static void test_ev_rodata_byte_tables(void)
{
    /* Exact FWDC162B.BIN ROM table @ 0x105a4676 (APEX Av step codes) */
    ASSERT_EQ_U32(ev_read_byte_from_rodata_table(0, 0), 0xff);
    ASSERT_EQ_U32(ev_read_byte_from_rodata_table(0, 1), 0x18);
    ASSERT_EQ_U32(ev_read_byte_from_rodata_table(0, 5), 0x20);
    ASSERT_EQ_U32(ev_read_byte_from_rodata_table(0, 9), 0x28);
    /* Exact FWDC162B.BIN ROM table @ 0x105a4896 */
    ASSERT_EQ_U32(ev_read_byte_from_table_1045b3a0(0, 0), 0x34);
    ASSERT_EQ_U32(ev_read_byte_from_table_1045b3a0(0, 1), 0x40);
    ASSERT_EQ_U32(ev_read_byte_from_table_1045b3a0(0, 5), 0x80);
    ASSERT_EQ_U32(ev_return_3_stub_1045b05a(), 3);
}

static void test_ev_mode_index_code_roundtrip(void)
{
    /* Verify bidirectional mode index <-> mode code mapping */
    ASSERT_EQ_U32(ev_map_mode_index_to_code_1045b3aa(0, 1, 0), 1);
    ASSERT_EQ_U32(ev_map_mode_code_to_index_1045b3e8(0, 1, 0), 1);

    ASSERT_EQ_U32(ev_map_mode_index_to_code_1045b3aa(0, 2, 0), 8);
    ASSERT_EQ_U32(ev_map_mode_code_to_index_1045b3e8(0, 8, 0), 2);

    ASSERT_EQ_U32(ev_map_mode_index_to_code_1045b3aa(0, 3, 0), 9);
    ASSERT_EQ_U32(ev_map_mode_code_to_index_1045b3e8(0, 9, 0), 3);

    ASSERT_EQ_U32(ev_map_mode_index_to_code_1045b3aa(0, 5, 0), 2);
    ASSERT_EQ_U32(ev_map_mode_code_to_index_1045b3e8(0, 2, 0), 5);

    ASSERT_EQ_U32(ev_map_mode_index_to_code_1045b3aa(0, 6, 0), 3);
    ASSERT_EQ_U32(ev_map_mode_code_to_index_1045b3e8(0, 3, 0), 6);

    /* Mode 8 splits on subindex 0 -> 5, 1 -> 6, both map back to 8 */
    ASSERT_EQ_U32(ev_map_mode_index_to_code_1045b3aa(0, 8, 0), 5);
    ASSERT_EQ_U32(ev_map_mode_index_to_code_1045b3aa(0, 8, 1), 6);
    ASSERT_EQ_U32(ev_map_mode_index_to_code_1045b3aa(0, 8, 2), 0);
    ASSERT_EQ_U32(ev_map_mode_code_to_index_1045b3e8(0, 5, 0), 8);
    ASSERT_EQ_U32(ev_map_mode_code_to_index_1045b3e8(0, 6, 0), 8);

    /* Mode code 10 dispatches between index 4 and index 7 by sub-mode */
    ASSERT_EQ_U32(ev_map_mode_code_to_index_1045b3e8(0, 10, 0), 4);
    ASSERT_EQ_U32(ev_map_mode_code_to_index_1045b3e8(0, 10, 4), 7);
    ASSERT_EQ_U32(ev_map_mode_code_to_index_1045b3e8(0, 10, 99), 0);

    /* 1/3-step EV clamping in ev_FUN_1045b18e */
    ASSERT_EQ_U32(ev_FUN_1045b18e(0, 0), 0);
    ASSERT_EQ_U32(ev_FUN_1045b18e(0, 3), 3);
    ASSERT_EQ_U32(ev_FUN_1045b18e(0, 4), 3);
    ASSERT_EQ_U32(ev_FUN_1045b18e(0, 5), 5);
    ASSERT_EQ_U32(ev_FUN_1045b18e(0, 8), 8);
    ASSERT_EQ_U32(ev_FUN_1045b18e(0, 12), 11);
    ASSERT_EQ_U32(ev_FUN_1045b18e(0, 99), 16);
}

int main(void)
{
    RUN_TEST(test_ev_compensation_sign_and_tenths);
    RUN_TEST(test_ev_index_to_offset_enabled_flag);
    RUN_TEST(test_ev_rodata_byte_tables);
    RUN_TEST(test_ev_mode_index_code_roundtrip);
    TEST_SUITE_SUMMARY("EvDisplayMapping");
}
