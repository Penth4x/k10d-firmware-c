#include <stdlib.h>
#include <stdint.h>

static int g_live_allocs = 0;

void *heap_alloc(void *size)
{
    size_t n = (size_t)(uintptr_t)size;
    void *p = calloc(1, n ? n : 1);
    if (p) {
        g_live_allocs++;
    }
    return p;
}

void heap_free(void *ptr)
{
    if (ptr) {
        g_live_allocs--;
        free(ptr);
    }
}

int k10d_host_live_allocs(void)
{
    return g_live_allocs;
}

void k10d_host_reset_allocs(void)
{
    g_live_allocs = 0;
}

/* Exact stock K10D FWDC162B.BIN ROM table @ 0x105a5c1c (13 bytes: index 0..12).
 * Verified directly from FWDC162B.BIN offset 0x5a5c1c. */
uint8_t DAT_105a5c1c[16] = {
    31, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31, 0, 0, 0
};

/* Exact stock K10D FWDC162B.BIN byte tables used by ev_display_mapping.c */
uint8_t DAT_105a4676[28] = {
    0xff, 0x18, 0x1b, 0x1c, 0x1d, 0x20, 0x23, 0x24,
    0x25, 0x28, 0x2b, 0x2c, 0x2d, 0x30, 0x33, 0x34,
    0x35, 0x38, 0x3b, 0x3c, 0x3d, 0x40, 0x43, 0x44,
    0x45, 0x48, 0x00, 0x80
};

uint8_t DAT_105a4896[32] = {
    0x34, 0x40, 0x4c, 0x60, 0x74, 0x80, 0x98, 0xb4,
    0xc0, 0xe0, 0x41, 0x45, 0x51, 0x59, 0x69, 0x71,
    0x7d, 0x89, 0xa1, 0xc1, 0xd9, 0xf1, 0x4a, 0x52,
    0x66, 0x7a, 0x8e, 0xa2, 0xb6, 0xca, 0xde, 0xf2
};

/* Placeholder storage + stubs for fixed-point table helpers in ev_display_mapping.c */
uint8_t  DAT_105a3980[1024] = {0};
uint8_t  DAT_105a4692[1024] = {0};
uint8_t  DAT_105a46f2[64]   = {0};
uint8_t  DAT_105a46fa[64]   = {0};
uint8_t  DAT_105a4702[64]   = {0};
uint8_t  DAT_105a470a[64]   = {0};
uint16_t uRam105a47f4 = 0, uRam105a47fa = 0, uRam105a47fe = 0;
uint16_t uRam105a4804 = 0, uRam105a480a = 0, uRam105a480e = 0;

unsigned long long add_two_64_bit_integers(unsigned a, unsigned b, unsigned c, unsigned d) { (void)a; (void)b; (void)c; (void)d; return 0; }
unsigned  compare_signed_fixed_point(unsigned a, unsigned b) { return (a > b) ? 1u : 0u; }
unsigned  compare_version_fields(unsigned a, unsigned b) { return (a > b) ? 1u : 0u; }
unsigned  compute_float_division(unsigned a, unsigned b) { return b ? a / b : 0; }
uint64_t  convert_signed_byte_to_unsigned(unsigned v) { return (uint64_t)v; }
unsigned  encode_float32_to_fixed_point(unsigned a, unsigned b) { (void)b; return a; }
unsigned  multiply_fixed_point_values_10544412(unsigned a, unsigned b) { return a * b; }
long long multiply_fixed_point_values_105445a2(unsigned a, unsigned b, unsigned c, unsigned d) { (void)a; (void)b; (void)c; (void)d; return 0; }
int       normalize_fixed_point_value_105448ac(unsigned a, unsigned b) { (void)b; return (int)a; }
uint64_t  build_lens_update_packet_10544cd0(unsigned a, void *b) { (void)a; (void)b; return 0; }
__attribute__((weak)) unsigned rt_negate_signed_integer(unsigned v) { return (unsigned)(-(int)v); }

/* Exact stock K10D FWDC162B.BIN Shift-JIS char-width table @ 0x10621ff0 (256 bytes: 1 or 2). */
uint8_t DAT_10621ff0[256] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 2, 2, 2, 2, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1
};
uint8_t   DAT_106220f1[64] = {0};
int16_t   DAT_1062223c = 0;
uint32_t  DAT_1062235c = 0;
static unsigned g_fmt_counter = 0;
uintptr_t _DAT_80014a6c = (uintptr_t)&g_fmt_counter;
uint32_t  _DAT_80014a70 = 0;
int       k10d_rt_errno = 0;

uint64_t  compute_lens_fw_crc32(unsigned a) { return (uint64_t)a; }
int       compute_log2_index(unsigned a) { return (int)a; }
int       copy_lens_fw_field(int a, char *b) { (void)a; (void)b; return 0; }
void      copy_three_char_field(int a, int b) { (void)a; (void)b; }
int       format_value_into_buffer(uint8_t *a, void *b, void *c, int d) { (void)a; (void)b; (void)c; (void)d; return 0; }
void     *memcpy_bytes(void *dst, const void *src, unsigned len) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    for (unsigned i = 0; i < len; i++) d[i] = s[i];
    return dst;
}
long long multiply_two_floats(unsigned a, unsigned b, unsigned c, unsigned d) { (void)a; (void)b; (void)c; (void)d; return 0; }
int       transfer_data_via_virtual_method(int a, int b, unsigned c, int d, int *e) { (void)a; (void)b; (void)c; (void)d; if (e) *e = 0; return 0; }
unsigned  unsigned_divide(unsigned dividend, unsigned divisor) { return divisor ? dividend / divisor : 0; }
