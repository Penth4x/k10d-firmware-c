/* Target #122 Phase B: PrimeIspSub2820Driver (cls_105a2820, 20 functions).
 * 0x10457460..0x10457738.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_isp_sub_2820_driver.h"

/* @k10d prime_isp_sub2820_new @ 0x10457460
 * name: verified (PrimeIspSub2820Driver ctor: heap_alloc(0x14) when NULL; vtables 0x105a2820/0x105a2850; regs=0)
 * unit: hardware
 * @end */
PrimeIspSub2820Driver *prime_isp_sub2820_new(PrimeIspSub2820Driver *self)
{
    if ((self != (PrimeIspSub2820Driver *)0) ||
        (self = (PrimeIspSub2820Driver *)heap_alloc((void *)sizeof(PrimeIspSub2820Driver)),
         self != (PrimeIspSub2820Driver *)0)) {
        irq_source_driver_base_new(&self->base);
        self->base.base.vtable     = 0x105a2820U/*ROM*/;
        self->base.irq_slot.vtable = 0x105a2850U/*ROM*/;
        self->regs                 = 0U;
    }
    return self;
}

/* @k10d prime_isp_sub2820_delete @ 0x104574a6
 * name: verified (PrimeIspSub2820Driver deleting dtor: resets vtables 0x105a2820/0x105a2850)
 * unit: hardware
 * @end */
void prime_isp_sub2820_delete(PrimeIspSub2820Driver *self, uint32_t flags)
{
    if (self != (PrimeIspSub2820Driver *)0) {
        self->base.base.vtable     = 0x105a2820U/*ROM*/;
        self->base.irq_slot.vtable = 0x105a2850U/*ROM*/;
        irq_source_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d prime_isp_sub2820_vslot2_ok @ 0x104574e8
 * name: verified (PrimeIspSub2820Driver vslot[2] stub returning 1)
 * unit: hardware
 * @end */
uint32_t prime_isp_sub2820_vslot2_ok(void)
{
    return 1U;
}

/* @k10d prime_isp_sub2820_vslot3_ok @ 0x104574ec
 * name: verified (PrimeIspSub2820Driver vslot[3] stub returning 1)
 * unit: hardware
 * @end */
uint32_t prime_isp_sub2820_vslot3_ok(void)
{
    return 1U;
}

/* @k10d prime_isp_sub2820_vslot4_noop @ 0x104574f0
 * name: verified (PrimeIspSub2820Driver vslot[4] bare-ret no-op)
 * unit: hardware
 * @end */
uint32_t prime_isp_sub2820_vslot4_noop(uint32_t self_raw)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return self_raw;
}

/* @k10d prime_isp_sub2820_dispatch_irq @ 0x104574f2
 * name: verified (PrimeIspSub2820Driver: dispatch IRQ to IrqSourceSlot at +0x8)
 * unit: hardware
 * @end */
void prime_isp_sub2820_dispatch_irq(PrimeIspSub2820Driver *self, uint32_t irq_arg)
{
    irq_source_slot_dispatch(&self->base.irq_slot, irq_arg);
}

/* @k10d prime_isp_sub2820_set_run @ 0x10457502
 * name: verified (PrimeIspSub2820Driver: set/clear bit 14 of regs+0x1000)
 * unit: hardware
 * @end */
void prime_isp_sub2820_set_run(PrimeIspSub2820Driver *self, int enable)
{
    uint16_t reg;

    reg = *(volatile uint16_t *)(self->regs + 0x1000U) & 0x007fU;
    if (enable != 0) {
        reg = (uint16_t)(reg | 0x4000U);
    }
    *(volatile uint16_t *)(self->regs + 0x1000U) = reg;
}

/* @k10d prime_isp_sub2820_set_mode_bits @ 0x1045754a
 * name: verified (PrimeIspSub2820Driver: update mode bits of regs+0x1000)
 * unit: hardware
 * @end */
void prime_isp_sub2820_set_mode_bits(PrimeIspSub2820Driver *self, uint16_t mode_bits)
{
    *(volatile uint16_t *)(self->regs + 0x1000U) =
        (uint16_t)((*(volatile uint16_t *)(self->regs + 0x1000U) & 0xc001U) | mode_bits);
}

/* @k10d prime_isp_sub2820_set_ctrl_bit0 @ 0x1045757c
 * name: verified (PrimeIspSub2820Driver: set/clear bit 0 of regs+0x1000)
 * unit: hardware
 * @end */
void prime_isp_sub2820_set_ctrl_bit0(PrimeIspSub2820Driver *self, int enable)
{
    uint16_t reg;

    reg = *(volatile uint16_t *)(self->regs + 0x1000U) & 0xc07eU;
    if (enable != 0) {
        reg = (uint16_t)(reg | 0x0001U);
    }
    *(volatile uint16_t *)(self->regs + 0x1000U) = reg;
}

/* @k10d prime_isp_sub2820_set_plane_sel @ 0x104575c0
 * name: verified (PrimeIspSub2820Driver: pack 4x3-bit plane selectors into regs+0x1004)
 * unit: hardware
 * @end */
void prime_isp_sub2820_set_plane_sel(PrimeIspSub2820Driver *self, uint16_t p3, uint16_t p2, uint16_t p1, uint16_t p0)
{
    *(volatile uint16_t *)(self->regs + 0x1004U) =
        (uint16_t)(((p3 & 7U) << 12) | ((p2 & 7U) << 8) | ((p1 & 7U) << 4) | (p0 & 7U));
}

/* @k10d prime_isp_sub2820_set_addr0_lo @ 0x1045763a
 * name: verified (PrimeIspSub2820Driver: write 16-byte aligned 30-bit addr0_lo @ regs+0x1008)
 * unit: hardware
 * @end */
void prime_isp_sub2820_set_addr0_lo(PrimeIspSub2820Driver *self, uint32_t addr)
{
    *(volatile uint32_t *)(self->regs + 0x1008U) = addr & 0x3ffffff0U;
}

/* @k10d prime_isp_sub2820_set_addr1_lo @ 0x1045764e
 * name: verified (PrimeIspSub2820Driver: write 16-byte aligned 30-bit addr1_lo @ regs+0x1010)
 * unit: hardware
 * @end */
void prime_isp_sub2820_set_addr1_lo(PrimeIspSub2820Driver *self, uint32_t addr)
{
    *(volatile uint32_t *)(self->regs + 0x1010U) = addr & 0x3ffffff0U;
}

/* @k10d prime_isp_sub2820_set_addr2_lo @ 0x10457662
 * name: verified (PrimeIspSub2820Driver: write 16-byte aligned 30-bit addr2_lo @ regs+0x1018)
 * unit: hardware
 * @end */
void prime_isp_sub2820_set_addr2_lo(PrimeIspSub2820Driver *self, uint32_t addr)
{
    *(volatile uint32_t *)(self->regs + 0x1018U) = addr & 0x3ffffff0U;
}

/* @k10d prime_isp_sub2820_set_addr3_lo @ 0x10457676
 * name: verified (PrimeIspSub2820Driver: write 16-byte aligned 30-bit addr3_lo @ regs+0x1020)
 * unit: hardware
 * @end */
void prime_isp_sub2820_set_addr3_lo(PrimeIspSub2820Driver *self, uint32_t addr)
{
    *(volatile uint32_t *)(self->regs + 0x1020U) = addr & 0x3ffffff0U;
}

/* @k10d prime_isp_sub2820_set_addr0_hi @ 0x1045769e
 * name: verified (PrimeIspSub2820Driver: write 16-byte aligned 30-bit addr0_hi @ regs+0x100c)
 * unit: hardware
 * @end */
void prime_isp_sub2820_set_addr0_hi(PrimeIspSub2820Driver *self, uint32_t addr)
{
    *(volatile uint32_t *)(self->regs + 0x100cU) = addr & 0x3ffffff0U;
}

/* @k10d prime_isp_sub2820_set_addr1_hi @ 0x104576b2
 * name: verified (PrimeIspSub2820Driver: write 16-byte aligned 30-bit addr1_hi @ regs+0x1014)
 * unit: hardware
 * @end */
void prime_isp_sub2820_set_addr1_hi(PrimeIspSub2820Driver *self, uint32_t addr)
{
    *(volatile uint32_t *)(self->regs + 0x1014U) = addr & 0x3ffffff0U;
}

/* @k10d prime_isp_sub2820_set_addr2_hi @ 0x104576c6
 * name: verified (PrimeIspSub2820Driver: write 16-byte aligned 30-bit addr2_hi @ regs+0x101c)
 * unit: hardware
 * @end */
void prime_isp_sub2820_set_addr2_hi(PrimeIspSub2820Driver *self, uint32_t addr)
{
    *(volatile uint32_t *)(self->regs + 0x101cU) = addr & 0x3ffffff0U;
}

/* @k10d prime_isp_sub2820_set_addr3_hi @ 0x104576da
 * name: verified (PrimeIspSub2820Driver: write 16-byte aligned 30-bit addr3_hi @ regs+0x1024)
 * unit: hardware
 * @end */
void prime_isp_sub2820_set_addr3_hi(PrimeIspSub2820Driver *self, uint32_t addr)
{
    *(volatile uint32_t *)(self->regs + 0x1024U) = addr & 0x3ffffff0U;
}

/* @k10d prime_isp_sub2820_set_stride_dim0 @ 0x104576ee
 * name: verified (PrimeIspSub2820Driver: write stride @ regs+0x1030 and dim @ regs+0x1034)
 * unit: hardware
 * @end */
void prime_isp_sub2820_set_stride_dim0(PrimeIspSub2820Driver *self, uint16_t stride, uint16_t dim)
{
    *(volatile uint16_t *)(self->regs + 0x1030U) = (uint16_t)(stride & 0x7ff0U);
    *(volatile uint16_t *)(self->regs + 0x1034U) = (uint16_t)(dim & 0x0ff0U);
}

/* @k10d prime_isp_sub2820_set_stride_dim1 @ 0x10457738
 * name: verified (PrimeIspSub2820Driver: write stride @ regs+0x1032 and dim @ regs+0x1036)
 * unit: hardware
 * @end */
void prime_isp_sub2820_set_stride_dim1(PrimeIspSub2820Driver *self, uint16_t stride, uint16_t dim)
{
    *(volatile uint16_t *)(self->regs + 0x1032U) = (uint16_t)(stride & 0x1ff0U);
    *(volatile uint16_t *)(self->regs + 0x1036U) = (uint16_t)(dim & 0x0ff0U);
}
