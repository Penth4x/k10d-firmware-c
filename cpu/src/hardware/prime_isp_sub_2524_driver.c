/* Target #119 Phase B: PrimeIspSub2524Driver (cls_105a2524, 23 functions).
 * 0x10453754..0x104539e8.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_isp_sub_2524_driver.h"

/* @k10d prime_isp_sub2524_new @ 0x10453754
 * name: verified (PrimeIspSub2524Driver ctor: heap_alloc(0x10) when NULL; vtables 0x105a2524 / 0x105a2554)
 * unit: hardware
 * @end */
PrimeIspSub2524Driver *prime_isp_sub2524_new(PrimeIspSub2524Driver *self)
{
    if ((self != (PrimeIspSub2524Driver *)0) ||
        (self = (PrimeIspSub2524Driver *)heap_alloc((void *)sizeof(PrimeIspSub2524Driver)),
         self != (PrimeIspSub2524Driver *)0)) {
        irq_source_driver_base_new(&self->base);
        self->base.base.vtable     = 0x105a2524U/*ROM*/;
        self->base.irq_slot.vtable = 0x105a2554U/*ROM*/;
    }
    return self;
}

/* @k10d prime_isp_sub2524_delete @ 0x10453794
 * name: verified (PrimeIspSub2524Driver deleting dtor: resets vtables 0x105a2524 / 0x105a2554)
 * unit: hardware
 * @end */
void prime_isp_sub2524_delete(PrimeIspSub2524Driver *self, uint32_t flags)
{
    if (self != (PrimeIspSub2524Driver *)0) {
        self->base.base.vtable     = 0x105a2524U/*ROM*/;
        self->base.irq_slot.vtable = 0x105a2554U/*ROM*/;
        irq_source_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d prime_isp_sub2524_vslot2_ok @ 0x104537d6
 * name: verified (PrimeIspSub2524Driver vslot[2] stub returning 1)
 * unit: hardware
 * @end */
uint32_t prime_isp_sub2524_vslot2_ok(void)
{
    return 1U;
}

/* @k10d prime_isp_sub2524_vslot3_ok @ 0x104537da
 * name: verified (PrimeIspSub2524Driver vslot[3] stub returning 1)
 * unit: hardware
 * @end */
uint32_t prime_isp_sub2524_vslot3_ok(void)
{
    return 1U;
}

/* @k10d prime_isp_sub2524_vslot4_noop @ 0x104537de
 * name: verified (PrimeIspSub2524Driver vslot[4] bare-ret no-op)
 * unit: hardware
 * @end */
uint32_t prime_isp_sub2524_vslot4_noop(uint32_t self_raw)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return self_raw;
}

/* @k10d prime_isp_sub2524_dispatch_irq @ 0x104537e0
 * name: verified (PrimeIspSub2524Driver: dispatch IRQ to IrqSourceSlot at +0x8)
 * unit: hardware
 * @end */
void prime_isp_sub2524_dispatch_irq(PrimeIspSub2524Driver *self, uint32_t irq_arg)
{
    irq_source_slot_dispatch(&self->base.irq_slot, irq_arg);
}

/* @k10d prime_isp_sub2524_set_reset @ 0x104537f0
 * name: verified (PrimeIspSub2524Driver: write 0x8000 or 0 to DAT_400e0000)
 * unit: hardware
 * @end */
void prime_isp_sub2524_set_reset(PrimeIspSub2524Driver *self, int assert_rst)
{
    uint16_t val;
    (void)self;

    if (assert_rst == 0) {
        val = 0U;
    } else {
        val = 0x8000U;
    }
    DAT_400e0000 = val;
}

/* @k10d prime_isp_sub2524_set_mode_bits @ 0x1045381c
 * name: verified (PrimeIspSub2524Driver: write bits[15:14] of DAT_400e0002)
 * unit: hardware
 * @end */
void prime_isp_sub2524_set_mode_bits(PrimeIspSub2524Driver *self, int16_t mode)
{
    uint16_t reg;
    (void)self;

    reg = DAT_400e0002;
    DAT_400e0002 = (uint16_t)((reg & 0x0103U) | (uint16_t)(mode << 14));
}

/* @k10d prime_isp_sub2524_set_ctrl_bit8_inv @ 0x1045385e
 * name: verified (PrimeIspSub2524Driver: set bit 8 of DAT_400e0002 when clear_bit == 0)
 * unit: hardware
 * @end */
void prime_isp_sub2524_set_ctrl_bit8_inv(PrimeIspSub2524Driver *self, int clear_bit)
{
    uint16_t reg;
    (void)self;

    reg = DAT_400e0002;
    reg = (uint16_t)(reg & 0xc003U);
    if (clear_bit == 0) {
        reg = (uint16_t)(reg | 0x0100U);
    }
    DAT_400e0002 = reg;
}

/* @k10d prime_isp_sub2524_set_ctrl_bit1_inv @ 0x104538a2
 * name: verified (PrimeIspSub2524Driver: set bit 1 of DAT_400e0002 when clear_bit == 0)
 * unit: hardware
 * @end */
void prime_isp_sub2524_set_ctrl_bit1_inv(PrimeIspSub2524Driver *self, int clear_bit)
{
    uint16_t reg;
    (void)self;

    reg = DAT_400e0002;
    reg = (uint16_t)(reg & 0xc101U);
    if (clear_bit == 0) {
        reg = (uint16_t)(reg | 0x0002U);
    }
    DAT_400e0002 = reg;
}

/* @k10d prime_isp_sub2524_set_ctrl_bit0_inv @ 0x104538e2
 * name: verified (PrimeIspSub2524Driver: set bit 0 of DAT_400e0002 when clear_bit == 0)
 * unit: hardware
 * @end */
void prime_isp_sub2524_set_ctrl_bit0_inv(PrimeIspSub2524Driver *self, int clear_bit)
{
    uint16_t reg;
    (void)self;

    reg = DAT_400e0002;
    reg = (uint16_t)(reg & 0xc102U);
    if (clear_bit == 0) {
        reg = (uint16_t)(reg | 0x0001U);
    }
    DAT_400e0002 = reg;
}

/* @k10d prime_isp_sub2524_get_stat0_hi @ 0x10453922
 * name: verified (PrimeIspSub2524Driver: read bits[11:8] of DAT_400e0004)
 * unit: hardware
 * @end */
int prime_isp_sub2524_get_stat0_hi(PrimeIspSub2524Driver *self)
{
    uint16_t reg;
    (void)self;

    reg = DAT_400e0004;
    return (int)(reg & 0x0f00U) >> 8;
}

/* @k10d prime_isp_sub2524_get_stat0_lo @ 0x10453936
 * name: verified (PrimeIspSub2524Driver: read bits[3:0] of DAT_400e0004)
 * unit: hardware
 * @end */
uint16_t prime_isp_sub2524_get_stat0_lo(PrimeIspSub2524Driver *self)
{
    uint16_t reg;
    (void)self;

    reg = DAT_400e0004;
    return (uint16_t)(reg & 0x000fU);
}

/* @k10d prime_isp_sub2524_get_stat1_hi @ 0x10453946
 * name: verified (PrimeIspSub2524Driver: read bits[11:8] of DAT_400e0006)
 * unit: hardware
 * @end */
int prime_isp_sub2524_get_stat1_hi(PrimeIspSub2524Driver *self)
{
    uint16_t reg;
    (void)self;

    reg = DAT_400e0006;
    return (int)(reg & 0x0f00U) >> 8;
}

/* @k10d prime_isp_sub2524_get_stat1_lo @ 0x1045395a
 * name: verified (PrimeIspSub2524Driver: read bits[3:0] of DAT_400e0006)
 * unit: hardware
 * @end */
uint16_t prime_isp_sub2524_get_stat1_lo(PrimeIspSub2524Driver *self)
{
    uint16_t reg;
    (void)self;

    reg = DAT_400e0006;
    return (uint16_t)(reg & 0x000fU);
}

/* @k10d prime_isp_sub2524_get_stat2_hi @ 0x1045396a
 * name: verified (PrimeIspSub2524Driver: read bits[11:8] of DAT_400e0008)
 * unit: hardware
 * @end */
int prime_isp_sub2524_get_stat2_hi(PrimeIspSub2524Driver *self)
{
    uint16_t reg;
    (void)self;

    reg = DAT_400e0008;
    return (int)(reg & 0x0f00U) >> 8;
}

/* @k10d prime_isp_sub2524_get_stat2_lo @ 0x1045397e
 * name: verified (PrimeIspSub2524Driver: read bits[3:0] of DAT_400e0008)
 * unit: hardware
 * @end */
uint16_t prime_isp_sub2524_get_stat2_lo(PrimeIspSub2524Driver *self)
{
    uint16_t reg;
    (void)self;

    reg = DAT_400e0008;
    return (uint16_t)(reg & 0x000fU);
}

/* @k10d prime_isp_sub2524_get_stat3_hi @ 0x1045398e
 * name: verified (PrimeIspSub2524Driver: read bits[11:8] of DAT_400e000a)
 * unit: hardware
 * @end */
int prime_isp_sub2524_get_stat3_hi(PrimeIspSub2524Driver *self)
{
    uint16_t reg;
    (void)self;

    reg = DAT_400e000a;
    return (int)(reg & 0x0f00U) >> 8;
}

/* @k10d prime_isp_sub2524_get_stat3_lo @ 0x104539a2
 * name: verified (PrimeIspSub2524Driver: read bits[3:0] of DAT_400e000a)
 * unit: hardware
 * @end */
uint16_t prime_isp_sub2524_get_stat3_lo(PrimeIspSub2524Driver *self)
{
    uint16_t reg;
    (void)self;

    reg = DAT_400e000a;
    return (uint16_t)(reg & 0x000fU);
}

/* @k10d prime_isp_sub2524_get_val0 @ 0x104539b2
 * name: verified (PrimeIspSub2524Driver: read DAT_400e000c)
 * unit: hardware
 * @end */
uint16_t prime_isp_sub2524_get_val0(PrimeIspSub2524Driver *self)
{
    uint16_t reg;
    (void)self;

    reg = DAT_400e000c;
    return reg;
}

/* @k10d prime_isp_sub2524_get_val1 @ 0x104539c4
 * name: verified (PrimeIspSub2524Driver: read DAT_400e000e)
 * unit: hardware
 * @end */
uint16_t prime_isp_sub2524_get_val1(PrimeIspSub2524Driver *self)
{
    uint16_t reg;
    (void)self;

    reg = DAT_400e000e;
    return reg;
}

/* @k10d prime_isp_sub2524_get_val2 @ 0x104539d6
 * name: verified (PrimeIspSub2524Driver: read DAT_400e0010)
 * unit: hardware
 * @end */
uint16_t prime_isp_sub2524_get_val2(PrimeIspSub2524Driver *self)
{
    uint16_t reg;
    (void)self;

    reg = DAT_400e0010;
    return reg;
}

/* @k10d prime_isp_sub2524_get_val3 @ 0x104539e8
 * name: verified (PrimeIspSub2524Driver: read DAT_400e0012)
 * unit: hardware
 * @end */
uint16_t prime_isp_sub2524_get_val3(PrimeIspSub2524Driver *self)
{
    uint16_t reg;
    (void)self;

    reg = DAT_400e0012;
    return reg;
}
