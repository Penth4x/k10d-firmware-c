/* Target #120 Phase B: PrimeIspSub20ccDriver (cls_105a20cc, 13 functions).
 * 0x10450eba..0x104516cc.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_isp_sub_20cc_driver.h"

/* @k10d prime_isp_sub20cc_new @ 0x10450eba
 * name: verified (PrimeIspSub20ccDriver ctor: heap_alloc(0x10) when NULL; vtables 0x105a20cc / 0x105a20fc)
 * unit: hardware
 * @end */
PrimeIspSub20ccDriver *prime_isp_sub20cc_new(PrimeIspSub20ccDriver *self)
{
    if ((self != (PrimeIspSub20ccDriver *)0) ||
        (self = (PrimeIspSub20ccDriver *)heap_alloc((void *)sizeof(PrimeIspSub20ccDriver)),
         self != (PrimeIspSub20ccDriver *)0)) {
        irq_source_driver_base_new(&self->base);
        self->base.base.vtable     = 0x105a20ccU/*ROM*/;
        self->base.irq_slot.vtable = 0x105a20fcU/*ROM*/;
    }
    return self;
}

/* @k10d prime_isp_sub20cc_delete @ 0x10450efa
 * name: verified (PrimeIspSub20ccDriver deleting dtor: resets vtables 0x105a20cc / 0x105a20fc)
 * unit: hardware
 * @end */
void prime_isp_sub20cc_delete(PrimeIspSub20ccDriver *self, uint32_t flags)
{
    if (self != (PrimeIspSub20ccDriver *)0) {
        self->base.base.vtable     = 0x105a20ccU/*ROM*/;
        self->base.irq_slot.vtable = 0x105a20fcU/*ROM*/;
        irq_source_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d prime_isp_sub20cc_vslot2_ok @ 0x10450f3c
 * name: verified (PrimeIspSub20ccDriver vslot[2] stub returning 1)
 * unit: hardware
 * @end */
uint32_t prime_isp_sub20cc_vslot2_ok(void)
{
    return 1U;
}

/* @k10d prime_isp_sub20cc_vslot3_start @ 0x10450f40
 * name: verified (PrimeIspSub20ccDriver vslot[3]: release master reset if asserted, return 1)
 * unit: hardware
 * @end */
uint32_t prime_isp_sub20cc_vslot3_start(PrimeIspSub20ccDriver *self)
{
    if (prime_isp_sub20cc_is_master_rst()) {
        prime_isp_sub20cc_set_master_rst(self, 0);
    }
    return 1U;
}

/* @k10d prime_isp_sub20cc_vslot4_noop @ 0x10450f5a
 * name: verified (PrimeIspSub20ccDriver vslot[4] bare-ret no-op)
 * unit: hardware
 * @end */
uint32_t prime_isp_sub20cc_vslot4_noop(uint32_t self_raw)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return self_raw;
}

/* @k10d prime_isp_sub20cc_dispatch_irq @ 0x10450f5c
 * name: verified (PrimeIspSub20ccDriver: dispatch IRQ to IrqSourceSlot at +0x8)
 * unit: hardware
 * @end */
void prime_isp_sub20cc_dispatch_irq(PrimeIspSub20ccDriver *self, uint32_t irq_arg)
{
    irq_source_slot_dispatch(&self->base.irq_slot, irq_arg);
}

/* @k10d prime_isp_sub20cc_set_master_rst @ 0x10450f6c
 * name: verified (PrimeIspSub20ccDriver: write 0x8000 or 0 to _DAT_40060000)
 * unit: hardware
 * @end */
void prime_isp_sub20cc_set_master_rst(PrimeIspSub20ccDriver *self, int assert_rst)
{
    (void)self;
    if (assert_rst == 0) {
        _DAT_40060000/*KEYPAD*/ = 0U;
    } else {
        _DAT_40060000/*KEYPAD*/ = 0x8000U;
    }
}

/* @k10d prime_isp_sub20cc_is_master_rst @ 0x10450f82
 * name: verified (PrimeIspSub20ccDriver: read bit 15 of _DAT_40060000)
 * unit: hardware
 * @end */
bool prime_isp_sub20cc_is_master_rst(void)
{
    return (_DAT_40060000/*KEYPAD*/ & 0x8000U) != 0U;
}

/* @k10d prime_isp_sub20cc_set_ctrl_bit6 @ 0x10450f98
 * name: verified (PrimeIspSub20ccDriver: write 0x40 or 0 to uRam40060004)
 * unit: hardware
 * @end */
void prime_isp_sub20cc_set_ctrl_bit6(PrimeIspSub20ccDriver *self, int enable)
{
    (void)self;
    uRam40060004 = 0x40U;
    if (enable == 0) {
        uRam40060004 = 0U;
    }
}

/* @k10d prime_isp_sub20cc_get_ctrl_bit6 @ 0x10450faa
 * name: verified (PrimeIspSub20ccDriver: read bit 6 of 0x40060004)
 * unit: hardware
 * @end */
bool prime_isp_sub20cc_get_ctrl_bit6(PrimeIspSub20ccDriver *self)
{
    uint16_t reg;
    (void)self;

    reg = *(volatile uint16_t *)0x40060004;
    return (reg & 0x40U) != 0U;
}

/* @k10d prime_isp_sub20cc_set_arb_slot @ 0x10450fbe
 * name: verified (PrimeIspSub20ccDriver: update 4-bit arbiter slot 0..0x22 in 0x40060012..0x4006002a)
 * unit: hardware
 * @end */
void prime_isp_sub20cc_set_arb_slot(PrimeIspSub20ccDriver *self, uint32_t slot, uint32_t val)
{
    uint16_t v16 = (uint16_t)val;
    uint32_t v32 = val & 0xffffU;
    (void)self;

    switch (slot) {
    case 0x00U: _DAT_40060012/*KEYPAD*/ = (uint16_t)((_DAT_40060012/*KEYPAD*/ & 0x00ffU) | (uint16_t)(v32 << 12)); break;
    case 0x01U: _DAT_40060012/*KEYPAD*/ = (uint16_t)((_DAT_40060012/*KEYPAD*/ & 0xf00fU) | (uint16_t)(v32 << 4));  break;
    case 0x02U: _DAT_40060012/*KEYPAD*/ = (uint16_t)((_DAT_40060012/*KEYPAD*/ & 0xf0f0U) | v16);                   break;
    case 0x03U: _DAT_40060014/*KEYPAD*/ = (uint16_t)((_DAT_40060014/*KEYPAD*/ & 0x0fffU) | (uint16_t)(v32 << 12)); break;
    case 0x04U: _DAT_40060014/*KEYPAD*/ = (uint16_t)((_DAT_40060014/*KEYPAD*/ & 0xf0ffU) | (uint16_t)(v32 << 8));  break;
    case 0x05U: _DAT_40060014/*KEYPAD*/ = (uint16_t)((_DAT_40060014/*KEYPAD*/ & 0xff0fU) | (uint16_t)(v32 << 4));  break;
    case 0x06U: _DAT_40060014/*KEYPAD*/ = (uint16_t)((_DAT_40060014/*KEYPAD*/ & 0xfff0U) | v16);                   break;
    case 0x07U: _DAT_40060016/*KEYPAD*/ = (uint16_t)((_DAT_40060016/*KEYPAD*/ & 0x00ffU) | (uint16_t)(v32 << 8));  break;
    case 0x08U: _DAT_40060016/*KEYPAD*/ = (uint16_t)((_DAT_40060016/*KEYPAD*/ & 0x0f0fU) | (uint16_t)(v32 << 4));  break;
    case 0x09U: _DAT_40060016/*KEYPAD*/ = (uint16_t)((_DAT_40060016/*KEYPAD*/ & 0x0ff0U) | v16);                   break;
    case 0x0aU: _DAT_40060018/*KEYPAD*/ = (uint16_t)((_DAT_40060018/*KEYPAD*/ & 0x0f00U) | (uint16_t)(v32 << 12)); break;
    case 0x0bU: _DAT_40060018/*KEYPAD*/ = (uint16_t)((_DAT_40060018/*KEYPAD*/ & 0xf000U) | (uint16_t)(v32 << 8));  break;
    case 0x0cU: _DAT_4006001a/*KEYPAD*/ = (uint16_t)((_DAT_4006001a/*KEYPAD*/ & 0x0fffU) | (uint16_t)(v32 << 12)); break;
    case 0x0dU: _DAT_4006001a/*KEYPAD*/ = (uint16_t)((_DAT_4006001a/*KEYPAD*/ & 0xf0ffU) | (uint16_t)(v32 << 8));  break;
    case 0x0eU: _DAT_4006001a/*KEYPAD*/ = (uint16_t)((_DAT_4006001a/*KEYPAD*/ & 0xff0fU) | (uint16_t)(v32 << 4));  break;
    case 0x0fU: _DAT_4006001a/*KEYPAD*/ = (uint16_t)((_DAT_4006001a/*KEYPAD*/ & 0xfff0U) | v16);                   break;
    case 0x10U: _DAT_4006001c/*KEYPAD*/ = (uint16_t)((_DAT_4006001c/*KEYPAD*/ & 0x0ff0U) | (uint16_t)(v32 << 12)); break;
    case 0x11U: _DAT_4006001c/*KEYPAD*/ = (uint16_t)((_DAT_4006001c/*KEYPAD*/ & 0xf0f0U) | (uint16_t)(v32 << 8));  break;
    case 0x12U: _DAT_4006001c/*KEYPAD*/ = (uint16_t)((_DAT_4006001c/*KEYPAD*/ & 0xff00U) | (uint16_t)(v32 << 4));  break;
    case 0x13U: _DAT_4006001e/*KEYPAD*/ = (uint16_t)((_DAT_4006001e/*KEYPAD*/ & 0x0ff0U) | (uint16_t)(v32 << 12)); break;
    case 0x14U: _DAT_4006001e/*KEYPAD*/ = (uint16_t)((_DAT_4006001e/*KEYPAD*/ & 0xf0f0U) | (uint16_t)(v32 << 8));  break;
    case 0x15U: _DAT_4006001e/*KEYPAD*/ = (uint16_t)((_DAT_4006001e/*KEYPAD*/ & 0x0ff0U) | (uint16_t)(v32 << 4));  break;
    case 0x16U: _DAT_40060022/*KEYPAD*/ = (uint16_t)((_DAT_40060022/*KEYPAD*/ & 0x0f00U) | (uint16_t)(v32 << 12)); break;
    case 0x17U: _DAT_40060022/*KEYPAD*/ = (uint16_t)((_DAT_40060022/*KEYPAD*/ & 0xf000U) | (uint16_t)(v32 << 8));  break;
    case 0x18U: _DAT_40060024/*KEYPAD*/ = (uint16_t)((_DAT_40060024/*KEYPAD*/ & 0x00ffU) | (uint16_t)(v32 << 12)); break;
    case 0x19U: _DAT_40060024/*KEYPAD*/ = (uint16_t)((_DAT_40060024/*KEYPAD*/ & 0xf00fU) | (uint16_t)(v32 << 4));  break;
    case 0x1aU: _DAT_40060024/*KEYPAD*/ = (uint16_t)((_DAT_40060024/*KEYPAD*/ & 0xf0f0U) | v16);                   break;
    case 0x1bU: _DAT_40060026/*KEYPAD*/ = (uint16_t)((_DAT_40060026/*KEYPAD*/ & 0x0f00U) | (uint16_t)(v32 << 12)); break;
    case 0x1cU: _DAT_40060026/*KEYPAD*/ = (uint16_t)((_DAT_40060026/*KEYPAD*/ & 0xf000U) | (uint16_t)(v32 << 8));  break;
    case 0x1dU: _DAT_40060028/*KEYPAD*/ = (uint16_t)((_DAT_40060028/*KEYPAD*/ & 0x0fffU) | (uint16_t)(v32 << 12)); break;
    case 0x1eU: _DAT_40060028/*KEYPAD*/ = (uint16_t)((_DAT_40060028/*KEYPAD*/ & 0xf0ffU) | (uint16_t)(v32 << 8));  break;
    case 0x1fU: _DAT_40060028/*KEYPAD*/ = (uint16_t)((_DAT_40060028/*KEYPAD*/ & 0xff0fU) | (uint16_t)(v32 << 4));  break;
    case 0x20U: _DAT_40060028/*KEYPAD*/ = (uint16_t)((_DAT_40060028/*KEYPAD*/ & 0xfff0U) | v16);                   break;
    case 0x21U: _DAT_4006002a/*KEYPAD*/ = (uint16_t)((_DAT_4006002a/*KEYPAD*/ & 0x0f00U) | (uint16_t)(v32 << 12)); break;
    case 0x22U: _DAT_4006002a/*KEYPAD*/ = (uint16_t)((_DAT_4006002a/*KEYPAD*/ & 0xf000U) | (uint16_t)(v32 << 8));  break;
    default:
        break;
    }
}

/* @k10d prime_isp_sub20cc_get_arb_2a_hi @ 0x104516b8
 * name: verified (PrimeIspSub20ccDriver: read bits[11:8] of DAT_4006002a)
 * unit: hardware
 * @end */
int prime_isp_sub20cc_get_arb_2a_hi(void)
{
    uint16_t reg = DAT_4006002a/*KEYPAD*/;
    return (int)(reg & 0x0f00U) >> 8;
}

/* @k10d prime_isp_sub20cc_set_arb_mask @ 0x104516cc
 * name: verified (PrimeIspSub20ccDriver: write low 12 bits of uRam4006002c)
 * unit: hardware
 * @end */
void prime_isp_sub20cc_set_arb_mask(PrimeIspSub20ccDriver *self, uint16_t mask)
{
    (void)self;
    uRam4006002c = (uint16_t)(mask & 0x0fffU);
}
