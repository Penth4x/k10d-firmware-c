/* Target #117 Phase B: PrimeImgpBDriver (cls_105a2928, 14 functions).
 * 0x10458150..0x10458314.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_imgp_b_driver.h"

/* @k10d prime_imgp_b_new @ 0x10458150
 * name: verified (PrimeImgpBDriver ctor: heap_alloc(0x10) when NULL; vtables 0x105a2928 / 0x105a2958)
 * unit: hardware
 * @end */
PrimeImgpBDriver *prime_imgp_b_new(PrimeImgpBDriver *self)
{
    if ((self != (PrimeImgpBDriver *)0) ||
        (self = (PrimeImgpBDriver *)heap_alloc((void *)sizeof(PrimeImgpBDriver)),
         self != (PrimeImgpBDriver *)0)) {
        irq_source_driver_base_new(&self->base);
        self->base.base.vtable     = 0x105a2928U/*ROM*/;
        self->base.irq_slot.vtable = 0x105a2958U/*ROM*/;
    }
    return self;
}

/* @k10d prime_imgp_b_delete @ 0x10458190
 * name: verified (PrimeImgpBDriver deleting dtor: resets vtables 0x105a2928 / 0x105a2958)
 * unit: hardware
 * @end */
void prime_imgp_b_delete(PrimeImgpBDriver *self, uint32_t flags)
{
    if (self != (PrimeImgpBDriver *)0) {
        self->base.base.vtable     = 0x105a2928U/*ROM*/;
        self->base.irq_slot.vtable = 0x105a2958U/*ROM*/;
        irq_source_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d prime_imgp_b_vslot2_ok @ 0x104581d2
 * name: verified (PrimeImgpBDriver vslot[2] stub returning 1)
 * unit: hardware
 * @end */
uint32_t prime_imgp_b_vslot2_ok(void)
{
    return 1U;
}

/* @k10d prime_imgp_b_vslot3_ok @ 0x104581d6
 * name: verified (PrimeImgpBDriver vslot[3] stub returning 1)
 * unit: hardware
 * @end */
uint32_t prime_imgp_b_vslot3_ok(void)
{
    return 1U;
}

/* @k10d prime_imgp_b_vslot4_noop @ 0x104581da
 * name: verified (PrimeImgpBDriver vslot[4] bare-ret no-op)
 * unit: hardware
 * @end */
uint32_t prime_imgp_b_vslot4_noop(uint32_t self_raw)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return self_raw;
}

/* @k10d prime_imgp_b_dispatch_irq @ 0x104581dc
 * name: verified (PrimeImgpBDriver: dispatch IRQ to IrqSourceSlot at +0x8)
 * unit: hardware
 * @end */
void prime_imgp_b_dispatch_irq(PrimeImgpBDriver *self, uint32_t irq_arg)
{
    irq_source_slot_dispatch(&self->base.irq_slot, irq_arg);
}

/* @k10d prime_imgp_b_start @ 0x104581ec
 * name: verified (PrimeImgpBDriver: start (bit 14) / stop Engine B at 0x40060100 in single store)
 * unit: hardware
 * @end */
void prime_imgp_b_start(PrimeImgpBDriver *self, int run)
{
    uint16_t ctrl;
    (void)self;

    /* the register value: built here, stored once (as stock) */
    ctrl = _DAT_40060100 & 0x001fU;
    if (run != 0) {
        ctrl = (uint16_t)(ctrl | 0x4000U);
    }
    _DAT_40060100 = ctrl;
}

/* @k10d prime_imgp_b_set_mode @ 0x10458234
 * name: verified (PrimeImgpBDriver: set operation mode bits of 0x40060100)
 * unit: hardware
 * @end */
void prime_imgp_b_set_mode(PrimeImgpBDriver *self, uint16_t mode)
{
    (void)self;
    _DAT_40060100 = (uint16_t)((_DAT_40060100 & 0xc000U) | mode);
}

/* @k10d prime_imgp_b_set_addr0 @ 0x10458266
 * name: verified (PrimeImgpBDriver: write 16-byte aligned 30-bit addr0 0x40060104)
 * unit: hardware
 * @end */
void prime_imgp_b_set_addr0(PrimeImgpBDriver *self, uint32_t addr)
{
    (void)self;
    _DAT_40060104 = addr & 0x3ffffff0U;
}

/* @k10d prime_imgp_b_set_addr1 @ 0x1045828a
 * name: verified (PrimeImgpBDriver: write 16-byte aligned 30-bit addr1 0x40060108)
 * unit: hardware
 * @end */
void prime_imgp_b_set_addr1(PrimeImgpBDriver *self, uint32_t addr)
{
    (void)self;
    _DAT_40060108 = addr & 0x3ffffff0U;
}

/* @k10d prime_imgp_b_set_stride0 @ 0x104582ae
 * name: verified (PrimeImgpBDriver: write 16-byte aligned stride0 0x4006010c)
 * unit: hardware
 * @end */
void prime_imgp_b_set_stride0(PrimeImgpBDriver *self, uint16_t stride)
{
    (void)self;
    _DAT_4006010c = (uint16_t)(stride & 0x1ff0U);
}

/* @k10d prime_imgp_b_set_stride1 @ 0x104582d0
 * name: verified (PrimeImgpBDriver: write 16-byte aligned stride1 0x4006010e)
 * unit: hardware
 * @end */
void prime_imgp_b_set_stride1(PrimeImgpBDriver *self, uint16_t stride)
{
    (void)self;
    _DAT_4006010e = (uint16_t)(stride & 0x1ff0U);
}

/* @k10d prime_imgp_b_set_width @ 0x104582f2
 * name: verified (PrimeImgpBDriver: write 16-byte aligned width 0x40060110)
 * unit: hardware
 * @end */
void prime_imgp_b_set_width(PrimeImgpBDriver *self, uint16_t width)
{
    (void)self;
    _DAT_40060110 = (uint16_t)(width & 0x1ff0U);
}

/* @k10d prime_imgp_b_set_height @ 0x10458314
 * name: verified (PrimeImgpBDriver: write 16-byte aligned height 0x40060112)
 * unit: hardware
 * @end */
void prime_imgp_b_set_height(PrimeImgpBDriver *self, uint16_t height)
{
    (void)self;
    _DAT_40060112 = (uint16_t)(height & 0x1ff0U);
}
