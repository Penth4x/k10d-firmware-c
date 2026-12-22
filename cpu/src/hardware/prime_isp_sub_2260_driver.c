/* Target #180 Phase B: PrimeIspSub2260Driver (cls_105a2260, 0x10 bytes, 6 methods).
 * 0x10451706..0x10451792 — Service 200 (0xc8) Milbeaut M-4 PRIME ISP sub-block driver.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_isp_sub_2260_driver.h"

/* @k10d prime_isp_sub2260_new @ 0x10451706
 * name: verified (PrimeIspSub2260Driver ctor: heap_alloc(0x10) when NULL; vtables 0x105a2260 / 0x105a2290)
 * unit: hardware
 * @end */
PrimeIspSub2260Driver *prime_isp_sub2260_new(PrimeIspSub2260Driver *self)
{
    if ((self != (PrimeIspSub2260Driver *)0) ||
        (self = (PrimeIspSub2260Driver *)heap_alloc((void *)sizeof(PrimeIspSub2260Driver)),
         self != (PrimeIspSub2260Driver *)0)) {
        irq_source_driver_base_new(&self->base);
        self->base.base.vtable     = 0x105a2260U/*ROM*/;
        self->base.irq_slot.vtable = 0x105a2290U/*ROM*/;
    }
    return self;
}

/* @k10d prime_isp_sub2260_delete @ 0x10451746
 * name: verified (PrimeIspSub2260Driver deleting dtor: resets vtables, destroys base, heap_free under flags&1)
 * unit: hardware
 * @end */
void prime_isp_sub2260_delete(PrimeIspSub2260Driver *self, uint32_t flags)
{
    if (self != (PrimeIspSub2260Driver *)0) {
        self->base.base.vtable     = 0x105a2260U/*ROM*/;
        self->base.irq_slot.vtable = 0x105a2290U/*ROM*/;
        irq_source_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d prime_isp_sub2260_vslot2_ok @ 0x10451788
 * name: verified (PrimeIspSub2260Driver vslot[2] stub returning 1)
 * unit: hardware
 * @end */
uint32_t prime_isp_sub2260_vslot2_ok(void)
{
    return 1U;
}

/* @k10d prime_isp_sub2260_vslot3_ok @ 0x1045178c
 * name: verified (PrimeIspSub2260Driver vslot[3] stub returning 1)
 * unit: hardware
 * @end */
uint32_t prime_isp_sub2260_vslot3_ok(void)
{
    return 1U;
}

/* @k10d prime_isp_sub2260_vslot4_noop @ 0x10451790
 * name: verified (PrimeIspSub2260Driver vslot[4] bare-ret no-op)
 * unit: hardware
 * @end */
uint32_t prime_isp_sub2260_vslot4_noop(uint32_t self_raw)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return self_raw;
}

/* @k10d prime_isp_sub2260_on_irq @ 0x10451792
 * name: verified (PrimeIspSub2260Driver IRQ slot forwarder to irq_source_slot_dispatch)
 * unit: hardware
 * @end */
void prime_isp_sub2260_on_irq(PrimeIspSub2260Driver *self, uint32_t irq_mask)
{
    irq_source_slot_dispatch(&self->base.irq_slot, irq_mask);
}
