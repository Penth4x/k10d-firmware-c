#include "test_runner.h"
#include "runtime_lib_ops.h"

/* Direct declarations for the two runtime_lib_ops.c functions at the bottom of the file */
extern uint rt_compute_byte_checksum(byte *param_1);

static void test_abs_div_mod_log2(void)
{
    ASSERT_EQ_I32(rt_abs_int(0), 0);
    ASSERT_EQ_I32(rt_abs_int(42), 42);
    ASSERT_EQ_I32(rt_abs_int(-42), 42);
    ASSERT_EQ_I32(rt_abs_int(-100000), 100000);

    ASSERT_EQ_I32(rt_integer_divide(100, 7), 14);
    ASSERT_EQ_I32(rt_integer_divide(-100, 7), -14);
    ASSERT_EQ_I32(rt_compute_modulo_10546d1c(100, 7), 2);
    ASSERT_EQ_I32(rt_compute_modulo_10546d1c(-100, 7), -2);

    ASSERT_EQ_U32(rt_log2_of_power_of_two(1), 0);
    ASSERT_EQ_U32(rt_log2_of_power_of_two(2), 1);
    ASSERT_EQ_U32(rt_log2_of_power_of_two(512), 9);
    ASSERT_EQ_U32(rt_log2_of_power_of_two(4096), 12);
    ASSERT_EQ_U32(rt_log2_of_power_of_two(65536), 16);
}

static void test_validate_ascii_and_katakana(void)
{
    /* Printable ASCII [0x20..0x7e] -> 0 */
    ASSERT_EQ_U32(rt_validate_ascii_char(' '), 0);
    ASSERT_EQ_U32(rt_validate_ascii_char('A'), 0);
    ASSERT_EQ_U32(rt_validate_ascii_char('~'), 0);
    /* Control chars and DEL -> 0xffffffff */
    ASSERT_EQ_U32(rt_validate_ascii_char(0x00), 0xffffffffu);
    ASSERT_EQ_U32(rt_validate_ascii_char(0x1f), 0xffffffffu);
    ASSERT_EQ_U32(rt_validate_ascii_char(0x7f), 0xffffffffu);
    /* Half-width katakana [0xa1..0xdf] -> 0; SJIS lead bytes -> 0xffffffff */
    ASSERT_EQ_U32(rt_validate_ascii_char(0xa0), 0xffffffffu);
    ASSERT_EQ_U32(rt_validate_ascii_char(0xa1), 0);
    ASSERT_EQ_U32(rt_validate_ascii_char(0xdf), 0);
    ASSERT_EQ_U32(rt_validate_ascii_char(0xe0), 0xffffffffu);
}

static void test_fat32_lfn_checksum(void)
{
    /* Standard Microsoft FAT32 LFN checksum over 11-byte 8.3 short name:
     * sum = ((sum & 1) ? 0x80 : 0) + (sum >> 1) + name[i] (mod 256) */
    const char *names[] = {
        "IMGP0001JPG",
        "DCIM       ",
        "100PENTX   ",
        "FWDC162BBIN",
    };
    for (size_t k = 0; k < sizeof(names) / sizeof(names[0]); k++) {
        uint8_t ref = 0;
        for (int i = 0; i < 11; i++) {
            ref = (uint8_t)((((ref & 1u) ? 0x80u : 0u) + (ref >> 1) + (uint8_t)names[k][i]) & 0xffu);
        }
        ASSERT_EQ_U32(rt_compute_byte_checksum((byte *)names[k]), ref);
    }
}

static void test_sjis_and_ascii_uppercase_normalizer(void)
{
    uint8_t out[64];

    /* Pure ASCII lowercase -> uppercase (counts transformed chars) */
    uint8_t in1[] = "imgp0042.pef";
    int n1 = rt_decode_length_prefixed_byte_stream(in1, out);
    ASSERT_EQ_I32(n1, 7); /* i,m,g,p,p,e,f = 7 lowercase letters */
    ASSERT_MEM_EQ(out, "IMGP0042.PEF", 13);

    /* Already uppercase -> 0 transformations */
    uint8_t in2[] = "PENTAX_K10D";
    int n2 = rt_decode_length_prefixed_byte_stream(in2, out);
    ASSERT_EQ_I32(n2, 0);
    ASSERT_MEM_EQ(out, "PENTAX_K10D", 12);

    /* Shift-JIS full-width lowercase 'a' (0x82, 0x81) -> full-width 'A' (0x82, 0x60) */
    uint8_t in3[] = {0x82, 0x81, 'z', 0x00};
    uint8_t exp3[] = {0x82, 0x60, 'Z', 0x00};
    int n3 = rt_decode_length_prefixed_byte_stream(in3, out);
    ASSERT_EQ_I32(n3, 2);
    ASSERT_MEM_EQ(out, exp3, 4);
}

int main(void)
{
    RUN_TEST(test_abs_div_mod_log2);
    RUN_TEST(test_validate_ascii_and_katakana);
    RUN_TEST(test_fat32_lfn_checksum);
    RUN_TEST(test_sjis_and_ascii_uppercase_normalizer);
    TEST_SUITE_SUMMARY("RuntimeLibOps");
}
