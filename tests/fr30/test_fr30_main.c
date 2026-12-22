#include <stdint.h>
#include <stddef.h>
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_buf_util.h"
#include "runtime_lib_ops.h"
#include "calendar_date.h"
#include "fw_version.h"
#include "gui_point.h"
#include "gui_size.h"
#include "gui_bounds.h"

extern uint rt_compute_byte_checksum(byte *param_1);

/* Debug UART TX register in qemu-system-frn (target/frn/op_helper.c:1789) */
static void uart_putc(char c)
{
    *(volatile uint8_t *)0x61 = (uint8_t)c;
}

static void uart_puts(const char *s)
{
    while (*s) uart_putc(*s++);
}

static void uart_put_hex(uint32_t v)
{
    static const char hex[] = "0123456789abcdef";
    int i;
    uart_puts("0x");
    for (i = 28; i >= 0; i -= 4) {
        uart_putc(hex[(v >> i) & 0xf]);
    }
}

static void uart_put_dec(uint32_t v)
{
    char buf[12];
    int n = 0;
    if (v == 0) { uart_putc('0'); return; }
    while (v) { buf[n++] = (char)('0' + (v % 10)); v /= 10; }
    while (n--) uart_putc(buf[n]);
}

/* Simple bump allocator in SDRAM for freestanding FR30 unit tests */
static uint8_t g_heap[65536];
static uint32_t g_heap_pos = 0;
static int g_live_allocs = 0;

void *heap_alloc(void *size)
{
    uint32_t n = ((uint32_t)(uintptr_t)size + 7u) & ~7u;
    uint32_t i;
    void *p;
    if (g_heap_pos + n > sizeof(g_heap)) return (void *)0;
    p = &g_heap[g_heap_pos];
    g_heap_pos += n;
    for (i = 0; i < n; i++) ((uint8_t *)p)[i] = 0;
    g_live_allocs++;
    return p;
}

uint32_t heap_free(void *ptr)
{
    if (ptr) g_live_allocs--;
    return 0;
}

/* Exact stock K10D ROM tables */
uint8_t DAT_105a5c1c[16] = {
    31, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31, 0, 0, 0
};
uint8_t DAT_10621ff0[256] = {
    1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
    1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
    1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
    1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
    1,2,2,2,2,1,1,2,2,2,2,2,2,2,2,2, 2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
    1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
    1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1, 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
    2,2,2,2,2,2,2,2,2,2,2,1,1,1,1,1, 2,2,2,2,2,2,2,2,2,2,2,2,2,1,1,1
};
uint8_t    DAT_106220f1[64];
undefined2 DAT_1062223c;
undefined4 DAT_1062235c;
uint32_t   DAT_105b7324;
uint32_t   g_fmt_cnt;
uint       _DAT_80014a6c;
uint32_t   _DAT_80014a70;
int        errno;

/* Minimal stubs for unused symbols in runtime_lib_ops.c & usb_buf_util.c */
uint64_t  compute_lens_fw_crc32(uint a) { return a; }
int       compute_log2_index(uint a) { return (int)a; }
int       copy_lens_fw_field(int a, char *b) { (void)a; (void)b; return 0; }
void      copy_three_char_field(int a, int b) { (void)a; (void)b; }
int       format_value_into_buffer(uint8_t *a, void *b, void *c, int d) { (void)a; (void)b; (void)c; (void)d; return 0; }
void     *memcpy(void *dst, const void *src, size_t len) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    size_t i;
    for (i = 0; i < len; i++) d[i] = s[i];
    return dst;
}
ulonglong add_two_64_bit_integers(uint a, uint b, uint c, uint d) { (void)a; (void)b; (void)c; (void)d; return 0; }
longlong  multiply_fixed_point_values_105445a2(uint a, uint b, uint c, uint d) { (void)a; (void)b; (void)c; (void)d; return 0; }
longlong  multiply_two_floats(uint a, uint b, uint c, uint d) { (void)a; (void)b; (void)c; (void)d; return 0; }
int       transfer_data_via_virtual_method(int a, int b, uint c, int d, int *e) { (void)a; (void)b; (void)c; (void)d; if (e) *e = 0; return 0; }
uint      unsigned_divide(uint a, uint b) { return b ? a / b : 0; }

/* Test assertions */
static int g_pass = 0;
static int g_fail = 0;

static void check_eq(const char *name, uint32_t got, uint32_t want)
{
    if (got == want) {
        g_pass++;
    } else {
        g_fail++;
        uart_puts("FAIL ");
        uart_puts(name);
        uart_puts(": got=");
        uart_put_hex(got);
        uart_puts(" want=");
        uart_put_hex(want);
        uart_putc('\n');
    }
}

int main(void)
{
    _DAT_80014a6c = (uint32_t)(uintptr_t)&g_fmt_cnt;
    uart_puts("=== FR30 BARE-METAL UNIT TESTS ===\n");

    /* 1. UsbBufUtil — real 32-bit BE & LE reads (regression test for Ghidra & 0xf bug!) */
    uint8_t be_buf[4] = {0x12, 0x34, 0x56, 0x78};
    uint8_t le_buf[4] = {0x78, 0x56, 0x34, 0x12};
    check_eq("usb_buf_read_be(1)", usb_buf_read_be((int)(uintptr_t)be_buf, 1), 0x12u);
    check_eq("usb_buf_read_be(2)", usb_buf_read_be((int)(uintptr_t)be_buf, 2), 0x1234u);
    check_eq("usb_buf_read_be(3)", usb_buf_read_be((int)(uintptr_t)be_buf, 3), 0x123456u);
    check_eq("usb_buf_read_be(4)", usb_buf_read_be((int)(uintptr_t)be_buf, 4), 0x12345678u);
    check_eq("usb_buf_read_be(9->4)", usb_buf_read_be((int)(uintptr_t)be_buf, 9), 0x12345678u);

    check_eq("usb_buf_read_le(1)", usb_buf_read_le(le_buf, 1), 0x78u);
    check_eq("usb_buf_read_le(2)", usb_buf_read_le(le_buf, 2), 0x5678u);
    check_eq("usb_buf_read_le(3)", usb_buf_read_le(le_buf, 3), 0x345678u);
    check_eq("usb_buf_read_le(4)", usb_buf_read_le(le_buf, 4), 0x12345678u);
    check_eq("usb_buf_read_le(9->4)", usb_buf_read_le(le_buf, 9), 0x12345678u);

    check_eq("usb_buf_to_bcd8(0)",  usb_buf_to_bcd8(0),  0x00u);
    check_eq("usb_buf_to_bcd8(42)", usb_buf_to_bcd8(42), 0x42u);
    check_eq("usb_buf_to_bcd8(99)", usb_buf_to_bcd8(99), 0x99u);

    /* 2. RuntimeLibOps — rt_log2_of_power_of_two across ALL 32 bits (0..31)! */
    {
        uint32_t bit;
        for (bit = 0; bit < 32; bit++) {
            check_eq("rt_log2_pow2", rt_log2_of_power_of_two(1u << bit), bit);
        }
    }
    check_eq("rt_log2_pow2(0)", rt_log2_of_power_of_two(0), 0xffffffffu);
    check_eq("rt_log2_pow2(3)", rt_log2_of_power_of_two(3), 0xffffffffu);
    check_eq("rt_log2_pow2(0x10001)", rt_log2_of_power_of_two(0x10001u), 0xffffffffu);

    /* FAT32 LFN checksum (reference loop for "IMGP0001JPG" = 0xf8) */
    {
        byte s[12] = "IMGP0001JPG";
        uint8_t ref = 0;
        int i;
        for (i = 0; i < 11; i++) {
            ref = (uint8_t)((((ref & 1u) ? 0x80u : 0u) + (ref >> 1) + (uint8_t)s[i]) & 0xffu);
        }
        check_eq("fat32_lfn_chk", rt_compute_byte_checksum(s), ref);
    }

    /* 3. CalendarDate on real BE FR30 */
    CalendarDate cd;
    calendar_date_new(&cd, 2024, 2, 1, 4, 12, 30, 45);
    check_eq("cal_leap_2024", calendar_date_days_in_month(&cd), 29u);
    calendar_date_set_year(&cd, 1900);
    check_eq("cal_nonleap_1900", calendar_date_days_in_month(&cd), 28u);

    /* 4. FwVersion BE packing on real BE FR30 */
    FwVersion fv;
    const uint8_t fbytes[8] = {0x01, 0x30, 0x02, 0x05, 0xAB, 0xCD, 0xF3, 0x7E};
    copy_bytes_unaligned(&fv, fbytes, 0, 8);
    check_eq("fwver_u32", call_two_helpers_then_third(&fv), 0x01300205u);

    /* 5. GuiBounds inclusive extent on real BE FR30 */
    GuiBounds r;
    GuiSize sz;
    gui_bounds_new_ltrb(&r, 10, 20, 319, 239);
    gui_bounds_get_size(&sz, &r);
    check_eq("bounds_w", sz.width, 310u);
    check_eq("bounds_h", sz.height, 220u);
    check_eq("zero_leaks", (uint32_t)g_live_allocs, 0u);

    uart_puts("FR30_SUMMARY: pass=");
    uart_put_dec((uint32_t)g_pass);
    uart_puts(" fail=");
    uart_put_dec((uint32_t)g_fail);
    uart_putc('\n');
    if (g_fail == 0) {
        uart_puts("=== FR30_TESTS_ALL_PASSED ===\n");
    } else {
        uart_puts("=== FR30_TESTS_FAILED ===\n");
    }
    return 0;
}
