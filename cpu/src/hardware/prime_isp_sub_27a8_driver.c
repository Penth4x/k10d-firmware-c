/* Target #121 Phase B: PrimeIspSub27a8Driver (cls_105a27a8, 18 functions).
 * 0x10456ef6..0x1045744e.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_isp_sub_27a8_driver.h"

/* @k10d prime_isp_sub27a8_new @ 0x10456ef6
 * name: verified (PrimeIspSub27a8Driver ctor: heap_alloc(0x10) when NULL; vtables 0x105a27a8 / 0x105a27d8)
 * unit: hardware
 * @end */
PrimeIspSub27a8Driver *prime_isp_sub27a8_new(PrimeIspSub27a8Driver *self)
{
    if ((self != (PrimeIspSub27a8Driver *)0) ||
        (self = (PrimeIspSub27a8Driver *)heap_alloc((void *)sizeof(PrimeIspSub27a8Driver)),
         self != (PrimeIspSub27a8Driver *)0)) {
        irq_source_driver_base_new(&self->base);
        self->base.base.vtable     = 0x105a27a8U/*ROM*/;
        self->base.irq_slot.vtable = 0x105a27d8U/*ROM*/;
    }
    return self;
}

/* @k10d prime_isp_sub27a8_delete @ 0x10456f36
 * name: verified (PrimeIspSub27a8Driver deleting dtor: resets vtables 0x105a27a8 / 0x105a27d8)
 * unit: hardware
 * @end */
void prime_isp_sub27a8_delete(PrimeIspSub27a8Driver *self, uint32_t flags)
{
    if (self != (PrimeIspSub27a8Driver *)0) {
        self->base.base.vtable     = 0x105a27a8U/*ROM*/;
        self->base.irq_slot.vtable = 0x105a27d8U/*ROM*/;
        irq_source_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d prime_isp_sub27a8_vslot2_ok @ 0x10456f78
 * name: verified (PrimeIspSub27a8Driver vslot[2] stub returning 1)
 * unit: hardware
 * @end */
uint32_t prime_isp_sub27a8_vslot2_ok(void)
{
    return 1U;
}

/* @k10d prime_isp_sub27a8_vslot3_ok @ 0x10456f7c
 * name: verified (PrimeIspSub27a8Driver vslot[3] stub returning 1)
 * unit: hardware
 * @end */
uint32_t prime_isp_sub27a8_vslot3_ok(void)
{
    return 1U;
}

/* @k10d prime_isp_sub27a8_vslot4_noop @ 0x10456f80
 * name: verified (PrimeIspSub27a8Driver vslot[4] bare-ret no-op)
 * unit: hardware
 * @end */
uint32_t prime_isp_sub27a8_vslot4_noop(uint32_t self_raw)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return self_raw;
}

/* @k10d prime_isp_sub27a8_dispatch_irq @ 0x10456f82
 * name: verified (PrimeIspSub27a8Driver: dispatch IRQ to IrqSourceSlot at +0x8)
 * unit: hardware
 * @end */
void prime_isp_sub27a8_dispatch_irq(PrimeIspSub27a8Driver *self, uint32_t irq_arg)
{
    irq_source_slot_dispatch(&self->base.irq_slot, irq_arg);
}

/* @k10d prime_isp_sub27a8_set_reset @ 0x10456f92
 * name: verified (PrimeIspSub27a8Driver: write 0x8000 or 0 to DAT_40090000)
 * unit: hardware
 * @end */
void prime_isp_sub27a8_set_reset(PrimeIspSub27a8Driver *self, int assert_rst)
{
    uint16_t val;
    (void)self;

    if (assert_rst == 0) {
        val = 0U;
    } else {
        val = 0x8000U;
    }
    DAT_40090000/*RTC*/ = val;
}

/* @k10d prime_isp_sub27a8_set_mode_bits @ 0x10456fbe
 * name: verified (PrimeIspSub27a8Driver: write bits[15:14] of DAT_40090002)
 * unit: hardware
 * @end */
void prime_isp_sub27a8_set_mode_bits(PrimeIspSub27a8Driver *self, int16_t mode)
{
    uint16_t reg;
    (void)self;

    reg = DAT_40090002/*RTC*/;
    DAT_40090002/*RTC*/ = (uint16_t)((reg & 0x0001U) | (uint16_t)(mode << 14));
}

/* @k10d prime_isp_sub27a8_set_direction @ 0x1045700a
 * name: verified (PrimeIspSub27a8Driver: set bit 0 of DAT_40090002 when decode == 0)
 * unit: hardware
 * @end */
void prime_isp_sub27a8_set_direction(PrimeIspSub27a8Driver *self, int decode)
{
    uint16_t reg;
    (void)self;

    reg = DAT_40090002/*RTC*/;
    reg = (uint16_t)(reg & 0xc000U);
    if (decode == 0) {
        reg = (uint16_t)(reg | 0x0001U);
    }
    DAT_40090002/*RTC*/ = reg;
}

/* @k10d prime_isp_sub27a8_get_status @ 0x1045704a
 * name: verified (PrimeIspSub27a8Driver: decode status bits[2:0] of _DAT_40090006 -> 0..3)
 * unit: hardware
 * @end */
uint32_t prime_isp_sub27a8_get_status(PrimeIspSub27a8Driver *self)
{
    uint16_t st;
    uint32_t ret = 3U;
    (void)self;

    st = _DAT_40090006/*RTC*/ & 7U;
    if (st == 0U) {
        ret = 0U;
    } else if (st == 1U) {
        ret = 1U;
    } else if (st == 2U) {
        ret = 2U;
    } else if (st == 3U) {
        ret = 3U;
    }
    return ret;
}

/* @k10d prime_isp_sub27a8_set_width @ 0x10457084
 * name: verified (PrimeIspSub27a8Driver: write 32-byte aligned width to DAT_40090008)
 * unit: hardware
 * @end */
void prime_isp_sub27a8_set_width(PrimeIspSub27a8Driver *self, uint16_t width)
{
    (void)self;
    DAT_40090008/*RTC*/ = (uint16_t)(width & 0x1fe0U);
}

/* @k10d prime_isp_sub27a8_set_height @ 0x104570a6
 * name: verified (PrimeIspSub27a8Driver: write even height to DAT_4009000a)
 * unit: hardware
 * @end */
void prime_isp_sub27a8_set_height(PrimeIspSub27a8Driver *self, uint16_t height)
{
    (void)self;
    DAT_4009000a/*RTC*/ = (uint16_t)(height & 0x0ffeU);
}

/* @k10d prime_isp_sub27a8_set_src_addr @ 0x104570c8
 * name: verified (PrimeIspSub27a8Driver: write 16-byte aligned 30-bit src addr to DAT_4009000c)
 * unit: hardware
 * @end */
void prime_isp_sub27a8_set_src_addr(PrimeIspSub27a8Driver *self, uint32_t addr)
{
    (void)self;
    DAT_4009000c/*RTC*/ = addr & 0x3ffffff0U;
}

/* @k10d prime_isp_sub27a8_set_dst_addr @ 0x104570ec
 * name: verified (PrimeIspSub27a8Driver: write 16-byte aligned 30-bit dst addr to DAT_40090010)
 * unit: hardware
 * @end */
void prime_isp_sub27a8_set_dst_addr(PrimeIspSub27a8Driver *self, uint32_t addr)
{
    (void)self;
    DAT_40090010/*RTC*/ = addr & 0x3ffffff0U;
}

/* @k10d prime_isp_sub27a8_set_table_cfg @ 0x10457110
 * name: verified (PrimeIspSub27a8Driver: write 10-bit table config to DAT_40090014)
 * unit: hardware
 * @end */
void prime_isp_sub27a8_set_table_cfg(PrimeIspSub27a8Driver *self, uint16_t cfg)
{
    (void)self;
    DAT_40090014/*RTC*/ = (uint16_t)(cfg & 0x03ffU);
}

/* @k10d prime_isp_sub27a8_set_huff_table @ 0x10457132
 * name: verified (PrimeIspSub27a8Driver: program 13 packed Huffman/DPCM pairs at DAT_40090016..2e)
 * unit: hardware
 * @end */
void prime_isp_sub27a8_set_huff_table(PrimeIspSub27a8Driver *self, const int16_t *entries)
{
    (void)self;
    DAT_40090016/*RTC*/ = (uint16_t)((entries[0]  << 4) | (entries[1]  & 0xfU));
    DAT_40090018/*RTC*/ = (uint16_t)((entries[2]  << 4) | (entries[3]  & 0xfU));
    DAT_4009001a/*RTC*/ = (uint16_t)((entries[4]  << 4) | (entries[5]  & 0xfU));
    DAT_4009001c/*RTC*/ = (uint16_t)((entries[6]  << 4) | (entries[7]  & 0xfU));
    DAT_4009001e/*RTC*/ = (uint16_t)((entries[8]  << 4) | (entries[9]  & 0xfU));
    DAT_40090020/*RTC*/ = (uint16_t)((entries[10] << 4) | (entries[11] & 0xfU));
    DAT_40090022/*RTC*/ = (uint16_t)((entries[12] << 4) | (entries[13] & 0xfU));
    DAT_40090024/*RTC*/ = (uint16_t)((entries[14] << 4) | (entries[15] & 0xfU));
    DAT_40090026/*RTC*/ = (uint16_t)((entries[16] << 4) | (entries[17] & 0xfU));
    DAT_40090028/*RTC*/ = (uint16_t)((entries[18] << 4) | (entries[19] & 0xfU));
    DAT_4009002a/*RTC*/ = (uint16_t)((entries[20] << 4) | (entries[21] & 0xfU));
    DAT_4009002c/*RTC*/ = (uint16_t)((entries[22] << 4) | (entries[23] & 0xfU));
    DAT_4009002e/*RTC*/ = (uint16_t)((entries[24] << 4) | (entries[25] & 0xfU));
}

/* @k10d prime_isp_sub27a8_set_max_bytes @ 0x1045742a
 * name: verified (PrimeIspSub27a8Driver: write 64-byte aligned 26-bit max size to DAT_40090030)
 * unit: hardware
 * @end */
void prime_isp_sub27a8_set_max_bytes(PrimeIspSub27a8Driver *self, uint32_t max_bytes)
{
    (void)self;
    DAT_40090030/*RTC*/ = max_bytes & 0x03ffffc0U;
}

/* @k10d prime_isp_sub27a8_get_out_bytes @ 0x1045744e
 * name: verified (PrimeIspSub27a8Driver: read 26-bit output byte count from DAT_40090034)
 * unit: hardware
 * @end */
uint32_t prime_isp_sub27a8_get_out_bytes(PrimeIspSub27a8Driver *self)
{
    uint32_t val;
    (void)self;

    val = DAT_40090034/*RTC*/;
    return val & 0x03ffffffU;
}
