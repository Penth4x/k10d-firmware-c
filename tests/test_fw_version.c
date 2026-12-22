#include "test_runner.h"
#include "fw_version.h"

static void test_ctor_dtor(void)
{
    FwVersion stack_v;
    memset(&stack_v, 0xAA, sizeof(stack_v));
    FwVersion *ret = zero_init_eight_byte_buffer(&stack_v);
    ASSERT_TRUE(ret == &stack_v);
    for (int i = 0; i < 8; i++) {
        ASSERT_EQ_U32(stack_v.bytes[i], 0);
    }

    FwVersion *heap_v = zero_init_eight_byte_buffer(NULL);
    ASSERT_TRUE(heap_v != NULL);
    for (int i = 0; i < 8; i++) {
        ASSERT_EQ_U32(heap_v->bytes[i], 0);
    }
    free_heap_block_if_flagged_10467726(heap_v, 2);
    ASSERT_EQ_I32(k10d_host_live_allocs(), 1);
    free_heap_block_if_flagged_10467726(heap_v, 3);
    ASSERT_EQ_I32(k10d_host_live_allocs(), 0);
    free_heap_block_if_flagged_10467726(NULL, 1);
}

static void test_getters_and_be_packing(void)
{
    FwVersion v;
    const uint8_t sample[8] = {0x01, 0x30, 0x02, 0x05, 0xAB, 0xCD, 0xF3, 0x7E};
    memcpy(v.bytes, sample, 8);

    ASSERT_EQ_U32(fwver_get_major(&v), 0x01);
    ASSERT_EQ_U32(fwver_get_minor(&v), 0x30);
    ASSERT_EQ_U32(fwver_get_rev(&v), 0x02);
    ASSERT_EQ_U32(fwver_get_build(&v), 0x05);
    ASSERT_EQ_U32(combine_two_byte_values(&v), 0x0130);
    ASSERT_EQ_U32(combine_two_lookup_results(&v), 0x0205);
    ASSERT_EQ_U32(call_two_helpers_then_third(&v), 0x01300205U);
    ASSERT_EQ_U32(read_two_bytes_and_combine(&v), 0xABCD);
    /* byte 6 = 0xF3 = 1111_0011: top 3 bits = 7, variant bit 0x10 = 0x10, flags = 0xF3 */
    ASSERT_EQ_U32(extract_byte_from_helper_result(&v), 7);
    ASSERT_EQ_U32(fwver_get_variant(&v), 0x10);
    ASSERT_EQ_U32(fwver_get_flags(&v), 0xF3);
    ASSERT_EQ_U32(fwver_get_check(&v), 0x7E);
}

static void test_copy_bytes_unaligned_all_lengths(void)
{
    const uint8_t src[8] = {0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88};
    for (int len = 0; len <= 8; len++) {
        FwVersion v;
        memset(v.bytes, 0xEE, sizeof(v.bytes));
        int rc = copy_bytes_unaligned(&v, src, 0, len);
        ASSERT_EQ_I32(rc, len);
        for (int i = 0; i < len; i++) {
            ASSERT_EQ_U32(v.bytes[i], src[i]);
        }
        for (int i = len; i < 8; i++) {
            ASSERT_EQ_U32(v.bytes[i], 0xEE);
        }
    }
}

int main(void)
{
    RUN_TEST(test_ctor_dtor);
    RUN_TEST(test_getters_and_be_packing);
    RUN_TEST(test_copy_bytes_unaligned_all_lengths);
    TEST_SUITE_SUMMARY("FwVersion");
}
