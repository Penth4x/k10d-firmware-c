/* Target #114 Phase B: PrimeImgpADriver (cls_105a2a34, 22 functions).
 * 0x10458f6c..0x10459266.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_imgp_a_driver.h"

/* @k10d prime_imgp_a_new @ 0x10458f6c
 * name: verified (PrimeImgpADriver ctor: heap_alloc(0x10) when NULL; vtables 0x105a2a34 / 0x105a2a64)
 * unit: hardware
 * @end */
PrimeImgpADriver *prime_imgp_a_new(PrimeImgpADriver *self)
{
    if ((self != (PrimeImgpADriver *)0) ||
        (self = (PrimeImgpADriver *)heap_alloc((void *)sizeof(PrimeImgpADriver)),
         self != (PrimeImgpADriver *)0)) {
        irq_source_driver_base_new(&self->base);
        self->base.base.vtable     = 0x105a2a34U/*ROM*/;
        self->base.irq_slot.vtable = 0x105a2a64U/*ROM*/;
    }
    return self;
}

/* @k10d prime_imgp_a_delete @ 0x10458fac
 * name: verified (PrimeImgpADriver deleting dtor: resets vtables 0x105a2a34 / 0x105a2a64)
 * unit: hardware
 * @end */
void prime_imgp_a_delete(PrimeImgpADriver *self, uint32_t flags)
{
    if (self != (PrimeImgpADriver *)0) {
        self->base.base.vtable     = 0x105a2a34U/*ROM*/;
        self->base.irq_slot.vtable = 0x105a2a64U/*ROM*/;
        irq_source_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d prime_imgp_a_vslot2_ok @ 0x10458fee
 * name: verified (PrimeImgpADriver vslot[2] stub returning 1)
 * unit: hardware
 * @end */
uint32_t prime_imgp_a_vslot2_ok(void)
{
    return 1U;
}

/* @k10d prime_imgp_a_vslot3_ok @ 0x10458ff2
 * name: verified (PrimeImgpADriver vslot[3] stub returning 1)
 * unit: hardware
 * @end */
uint32_t prime_imgp_a_vslot3_ok(void)
{
    return 1U;
}

/* @k10d prime_imgp_a_vslot4_noop @ 0x10458ff6
 * name: verified (PrimeImgpADriver vslot[4] bare-ret no-op)
 * unit: hardware
 * @end */
uint32_t prime_imgp_a_vslot4_noop(uint32_t self_raw)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return self_raw;
}

/* @k10d prime_imgp_a_dispatch_irq @ 0x10458ff8
 * name: verified (PrimeImgpADriver: dispatch IRQ to IrqSourceSlot at +0x8)
 * unit: hardware
 * @end */
void prime_imgp_a_dispatch_irq(PrimeImgpADriver *self, uint32_t irq_arg)
{
    irq_source_slot_dispatch(&self->base.irq_slot, irq_arg);
}

/* @k10d prime_imgp_a_start @ 0x10459008
 * name: verified (PrimeImgpADriver: start (bit 14) / stop Engine A at 0x40060080)
 * unit: hardware
 * @end */
PrimeImgpADriver *prime_imgp_a_start(PrimeImgpADriver *self, int run)
{
    uint16_t ctrl;

    /* one read and ONE store, as stock: an intermediate store to the control register is an event */
    ctrl = _DAT_40060080 & 0x07ffU;
    if (run != 0) {
        ctrl = (uint16_t)(ctrl | 0x4000U);
    }
    _DAT_40060080 = ctrl;
    return self;
}

/* @k10d prime_imgp_a_set_op_mode @ 0x10459050
 * name: verified (PrimeImgpADriver: set bits[13:8] operation mode of 0x40060080)
 * unit: hardware
 * @end */
void prime_imgp_a_set_op_mode(PrimeImgpADriver *self, uint16_t mode_bits)
{
    (void)self;
    _DAT_40060080 = (uint16_t)((_DAT_40060080 & 0xc0ffU) | mode_bits);
}

/* @k10d prime_imgp_a_set_ctrl_low @ 0x10459082
 * name: verified (PrimeImgpADriver: set low byte mode field of 0x40060080)
 * unit: hardware
 * @end */
void prime_imgp_a_set_ctrl_low(PrimeImgpADriver *self, uint16_t val)
{
    (void)self;
    _DAT_40060080 = (uint16_t)((_DAT_40060080 & 0xc700U) | val);
}

/* @k10d prime_imgp_a_set_f82_hi @ 0x104590b0
 * name: verified (PrimeImgpADriver: set bits[12:8] of 0x40060082)
 * unit: hardware
 * @end */
void prime_imgp_a_set_f82_hi(PrimeImgpADriver *self, uint16_t val)
{
    (void)self;
    _DAT_40060082 = (uint16_t)((_DAT_40060082 & 0x001fU) | ((val & 0x001fU) << 8));
}

/* @k10d prime_imgp_a_set_f82_lo @ 0x104590ea
 * name: verified (PrimeImgpADriver: set bits[4:0] of 0x40060082)
 * unit: hardware
 * @end */
void prime_imgp_a_set_f82_lo(PrimeImgpADriver *self, uint16_t val)
{
    (void)self;
    _DAT_40060082 = (uint16_t)((_DAT_40060082 & 0x1f00U) | (val & 0x001fU));
}

/* @k10d prime_imgp_a_set_w84 @ 0x1045911e
 * name: verified (PrimeImgpADriver: write 32-bit param 0x40060084)
 * unit: hardware
 * @end */
void prime_imgp_a_set_w84(PrimeImgpADriver *self, uint32_t val)
{
    (void)self;
    _DAT_40060084 = val;
}

/* @k10d prime_imgp_a_set_w88 @ 0x10459132
 * name: verified (PrimeImgpADriver: write 32-bit param 0x40060088)
 * unit: hardware
 * @end */
void prime_imgp_a_set_w88(PrimeImgpADriver *self, uint32_t val)
{
    (void)self;
    _DAT_40060088 = val;
}

/* @k10d prime_imgp_a_set_stride0 @ 0x10459146
 * name: verified (PrimeImgpADriver: write 16-byte aligned stride0 0x4006008c)
 * unit: hardware
 * @end */
void prime_imgp_a_set_stride0(PrimeImgpADriver *self, uint16_t stride)
{
    (void)self;
    _DAT_4006008c = (uint16_t)(stride & 0x1ff0U);
}

/* @k10d prime_imgp_a_set_stride1 @ 0x10459168
 * name: verified (PrimeImgpADriver: write 16-byte aligned stride1 0x4006008e)
 * unit: hardware
 * @end */
void prime_imgp_a_set_stride1(PrimeImgpADriver *self, uint16_t stride)
{
    (void)self;
    _DAT_4006008e = (uint16_t)(stride & 0x1ff0U);
}

/* @k10d prime_imgp_a_set_size0 @ 0x1045918a
 * name: verified (PrimeImgpADriver: write 13-bit width 0x40060090)
 * unit: hardware
 * @end */
void prime_imgp_a_set_size0(PrimeImgpADriver *self, uint16_t width)
{
    (void)self;
    _DAT_40060090 = (uint16_t)(width & 0x1fffU);
}

/* @k10d prime_imgp_a_set_size1 @ 0x104591ac
 * name: verified (PrimeImgpADriver: write 12-bit height 0x40060092)
 * unit: hardware
 * @end */
void prime_imgp_a_set_size1(PrimeImgpADriver *self, uint16_t height)
{
    (void)self;
    _DAT_40060092 = (uint16_t)(height & 0x0fffU);
}

/* @k10d prime_imgp_a_set_addr0 @ 0x104591ce
 * name: verified (PrimeImgpADriver: write 30-bit rect addr0 0x40060094)
 * unit: hardware
 * @end */
void prime_imgp_a_set_addr0(PrimeImgpADriver *self, uint32_t addr)
{
    (void)self;
    _DAT_40060094 = addr & 0x3fffffffU;
}

/* @k10d prime_imgp_a_set_addr1 @ 0x104591f2
 * name: verified (PrimeImgpADriver: write 30-bit rect addr1 0x40060098)
 * unit: hardware
 * @end */
void prime_imgp_a_set_addr1(PrimeImgpADriver *self, uint32_t addr)
{
    (void)self;
    _DAT_40060098 = addr & 0x3fffffffU;
}

/* @k10d prime_imgp_a_set_opt @ 0x10459216
 * name: verified (PrimeImgpADriver: set or clear bit 15 of 0x4006009c in single store)
 * unit: hardware
 * @end */
void prime_imgp_a_set_opt(PrimeImgpADriver *self, int enable)
{
    uint16_t reg;
    (void)self;

    /* the register value: built here, stored once (as stock) */
    reg = _DAT_4006009c & 0x00ffU;
    if (enable != 0) {
        reg = (uint16_t)(reg | 0x8000U);
    }
    _DAT_4006009c = reg;
}

/* @k10d prime_imgp_a_get_opt @ 0x10459258
 * name: verified (PrimeImgpADriver: read low byte of 0x4006009c)
 * unit: hardware
 * @end */
uint8_t prime_imgp_a_get_opt(PrimeImgpADriver *self)
{
    (void)self;
    return (uint8_t)_DAT_4006009c;
}

/* @k10d prime_imgp_a_get_lut_base @ 0x10459266
 * name: verified (PrimeImgpADriver: return Engine A histogram/LUT MMIO base 0x40060400)
 * unit: hardware
 * @end */
uint32_t prime_imgp_a_get_lut_base(PrimeImgpADriver *self)
{
    (void)self;
    return 0x40060400U;
}
