/* Target #135 Phase B: PrimeMemCtrl4005 (cls_105a1bec + cls_105a1c3c + 0x40050000 regs, 29 functions).
 * 0x1044c064..0x1044ce88.
 */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "prime_mem_ctrl_4005.h"

/* @k10d prime_mem_ctrl_4005_driver_new @ 0x1044c064
 * name: verified (PrimeMemCtrl4005Driver ctor: heap_alloc(0x10) when NULL; vtables 0x105a1bec / 0x105a1c14)
 * unit: hardware
 * @end */
PrimeMemCtrl4005Driver *prime_mem_ctrl_4005_driver_new(PrimeMemCtrl4005Driver *self)
{
    if ((self != (PrimeMemCtrl4005Driver *)0) ||
        (self = (PrimeMemCtrl4005Driver *)heap_alloc((void *)sizeof(PrimeMemCtrl4005Driver)),
         self != (PrimeMemCtrl4005Driver *)0)) {
        irq_source_driver_base_new(&self->base);
        self->base.base.vtable     = 0x105a1becU/*ROM*/;
        self->base.irq_slot.vtable = 0x105a1c14U/*ROM*/;
    }
    return self;
}

/* @k10d prime_mem_ctrl_4005_driver_delete @ 0x1044c0a4
 * name: verified (PrimeMemCtrl4005Driver deleting dtor: resets vtables 0x105a1bec / 0x105a1c14)
 * unit: hardware
 * @end */
void prime_mem_ctrl_4005_driver_delete(PrimeMemCtrl4005Driver *self, uint32_t flags)
{
    if (self != (PrimeMemCtrl4005Driver *)0) {
        self->base.base.vtable     = 0x105a1becU/*ROM*/;
        self->base.irq_slot.vtable = 0x105a1c14U/*ROM*/;
        irq_source_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d prime_mem_ctrl_4005_driver_vslot2_ok @ 0x1044c0e6
 * name: verified (PrimeMemCtrl4005Driver vslot[2] stub returning 1)
 * unit: hardware
 * @end */
uint32_t prime_mem_ctrl_4005_driver_vslot2_ok(void)
{
    return 1U;
}

/* @k10d prime_mem_ctrl_4005_driver_vslot3_ok @ 0x1044c0ea
 * name: verified (PrimeMemCtrl4005Driver vslot[3] stub returning 1)
 * unit: hardware
 * @end */
uint32_t prime_mem_ctrl_4005_driver_vslot3_ok(void)
{
    return 1U;
}

/* @k10d prime_mem_ctrl_4005_driver_vslot4_noop @ 0x1044c0ee
 * name: verified (PrimeMemCtrl4005Driver vslot[4] bare-ret no-op)
 * unit: hardware
 * @end */
uint32_t prime_mem_ctrl_4005_driver_vslot4_noop(uint32_t self_raw)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return self_raw;
}

/* @k10d prime_mem_ctrl_4005_mgr_get_instance @ 0x1044c0f0
 * name: verified (PrimeMemCtrl4005Manager singleton accessor @ 0x8002efec, guard iRam8002eff4)
 * unit: hardware
 * @end */
PrimeMemCtrl4005Manager *prime_mem_ctrl_4005_mgr_get_instance(void)
{
    if (iRam8002eff4 == 0) {
        iRam8002eff4 = 1;
        prime_mem_ctrl_4005_mgr_new((PrimeMemCtrl4005Manager *)0x8002efec/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x8000fe0c/*SDRAM*/);
    }
    return (PrimeMemCtrl4005Manager *)0x8002efec/*SDRAM*/;
}

/* @k10d prime_mem_ctrl_4005_mgr_init @ 0x1044c122
 * name: verified (PrimeMemCtrl4005Manager vslot[2]: alloc driver, register service 0x88, call vslot[2](0))
 * unit: hardware
 * @end */
void prime_mem_ctrl_4005_mgr_init(PrimeMemCtrl4005Manager *self)
{
    PrimeMemCtrl4005Driver *drv;
    vtbl_entry *vt;

    drv = (PrimeMemCtrl4005Driver *)heap_alloc((void *)sizeof(PrimeMemCtrl4005Driver));
    self->driver = drv;
    /* stock 0x1044c122 continues with NULL here; we return early to avoid UB / clang-tidy NullDereference */
    if (drv == (PrimeMemCtrl4005Driver *)0) {
        return;
    }
    prime_mem_ctrl_4005_driver_new(drv);
    irq_source_driver_base_register_service(&drv->base, 0x88);
    vt = (vtbl_entry *)(uintptr_t)self->driver->base.base.vtable;
    vt[2].fn((char *)self->driver + vt[2].adj, 0);
}

/* @k10d prime_mem_ctrl_4005_mgr_start @ 0x1044c174
 * name: verified (PrimeMemCtrl4005Manager vslot[3]: call driver vslot[3](0), return 1)
 * unit: hardware
 * @end */
uint32_t prime_mem_ctrl_4005_mgr_start(PrimeMemCtrl4005Manager *self)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)self->driver->base.base.vtable;
    vt[3].fn((char *)self->driver + vt[3].adj, 0);
    return 1U;
}

/* @k10d prime_mem_ctrl_4005_mgr_stop @ 0x1044c192
 * name: verified (PrimeMemCtrl4005Manager vslot[4]: call driver vslot[4](), delete(3), clear pointer)
 * unit: hardware
 * @end */
void prime_mem_ctrl_4005_mgr_stop(PrimeMemCtrl4005Manager *self)
{
    PrimeMemCtrl4005Driver *drv;

    drv = self->driver;
    if (drv != (PrimeMemCtrl4005Driver *)0) {
        vtbl_entry *vt = (vtbl_entry *)(uintptr_t)drv->base.base.vtable;
        vt[4].fn((char *)drv + vt[4].adj);
    }
    drv = self->driver;
    if (drv != (PrimeMemCtrl4005Driver *)0) {
        vtbl_entry *vt = (vtbl_entry *)(uintptr_t)drv->base.base.vtable;
        vt[1].fn((char *)drv + vt[1].adj, 3);
    }
    self->driver = (PrimeMemCtrl4005Driver *)0;
}

/* @k10d prime_mem_ctrl_4005_mgr_vslot5_noop @ 0x1044c1d8
 * name: verified (PrimeMemCtrl4005Manager vslot[5] bare-ret no-op)
 * unit: hardware
 * @end */
uint32_t prime_mem_ctrl_4005_mgr_vslot5_noop(uint32_t self_raw)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return self_raw;
}

/* @k10d prime_mem_ctrl_4005_mgr_new @ 0x1044c1da
 * name: verified (PrimeMemCtrl4005Manager ctor: heap_alloc(0x8) when NULL; vtable 0x105a1c3c; driver=NULL)
 * unit: hardware
 * @end */
PrimeMemCtrl4005Manager *prime_mem_ctrl_4005_mgr_new(PrimeMemCtrl4005Manager *self)
{
    if ((self != (PrimeMemCtrl4005Manager *)0) ||
        (self = (PrimeMemCtrl4005Manager *)heap_alloc((void *)sizeof(PrimeMemCtrl4005Manager)),
         self != (PrimeMemCtrl4005Manager *)0)) {
        object_base_new(&self->base);
        self->base.vtable = 0x105a1c3cU/*ROM*/;
        self->driver      = (PrimeMemCtrl4005Driver *)0;
    }
    return self;
}

/* @k10d prime_mem_ctrl_4005_mgr_delete @ 0x1044c214
 * name: verified (PrimeMemCtrl4005Manager deleting dtor: resets vtable 0x105a1c3c, deletes owned driver)
 * unit: hardware
 * @end */
void prime_mem_ctrl_4005_mgr_delete(PrimeMemCtrl4005Manager *self, uint32_t flags)
{
    PrimeMemCtrl4005Driver *drv;

    if (self != (PrimeMemCtrl4005Manager *)0) {
        self->base.vtable = 0x105a1c3cU/*ROM*/;
        drv = self->driver;
        if (drv != (PrimeMemCtrl4005Driver *)0) {
            vtbl_entry *vt = (vtbl_entry *)(uintptr_t)drv->base.base.vtable;
            vt[1].fn((char *)drv + vt[1].adj, 3);
        }
        object_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d prime_mem_ctrl_4005_regs_new @ 0x1044c264
 * name: verified (PrimeMemCtrl4005Regs empty-class ctor: heap_alloc(1) when NULL)
 * unit: hardware
 * @end */
void prime_mem_ctrl_4005_regs_new(void *self)
{
    if (self == (void *)0) {
        heap_alloc((void *)1);
    }
}

/* @k10d prime_mem_ctrl_4005_regs_delete @ 0x1044c278
 * name: verified (PrimeMemCtrl4005Regs empty-class deleting dtor)
 * unit: hardware
 * @end */
void prime_mem_ctrl_4005_regs_delete(void *self, uint32_t flags)
{
    if ((self != (void *)0) && ((flags & 1U) != 0U)) {
        heap_free(self);
    }
}

/* @k10d prime_mem_ctrl_4005_set_ctrl0_bit15 @ 0x1044c290
 * name: verified (PrimeMemCtrl4005Regs: update uRam40050000 bit 15 when controller idle)
 * unit: hardware
 * @end */
bool prime_mem_ctrl_4005_set_ctrl0_bit15(uint32_t self_raw, int enable)
{
    int busy;
    (void)self_raw;

    busy = prime_mem_ctrl_4005_is_busy();
    if (busy == 0) {
        uRam40050000 = (uint16_t)((uRam40050000 & 0x7fffU) | ((uint16_t)(enable != 0) << 15));
    }
    return busy == 0;
}

/* @k10d prime_mem_ctrl_4005_set_ctrl2_bit11 @ 0x1044c2dc
 * name: verified (PrimeMemCtrl4005Regs: update uRam40050002 bit 11 when controller idle)
 * unit: hardware
 * @end */
bool prime_mem_ctrl_4005_set_ctrl2_bit11(uint32_t self_raw, int enable)
{
    int busy;
    (void)self_raw;

    busy = prime_mem_ctrl_4005_is_busy();
    if (busy == 0) {
        uRam40050002 = (uint16_t)((uRam40050002 & 0xf7ffU) | ((uint16_t)(enable != 0) << 11));
    }
    return busy == 0;
}

/* @k10d prime_mem_ctrl_4005_set_ctrl2_bit7 @ 0x1044c32e
 * name: verified (PrimeMemCtrl4005Regs: update uRam40050002 bit 7 when controller idle)
 * unit: hardware
 * @end */
bool prime_mem_ctrl_4005_set_ctrl2_bit7(uint32_t self_raw, int enable)
{
    int busy;
    (void)self_raw;

    busy = prime_mem_ctrl_4005_is_busy();
    if (busy == 0) {
        uRam40050002 = (uint16_t)((uRam40050002 & 0xff7fU) | ((uint16_t)(enable != 0) << 7));
    }
    return busy == 0;
}

/* @k10d prime_mem_ctrl_4005_set_ctrl2_bit6 @ 0x1044c380
 * name: verified (PrimeMemCtrl4005Regs: update uRam40050002 bit 6 when controller idle)
 * unit: hardware
 * @end */
bool prime_mem_ctrl_4005_set_ctrl2_bit6(uint32_t self_raw, int enable)
{
    int busy;
    (void)self_raw;

    busy = prime_mem_ctrl_4005_is_busy();
    if (busy == 0) {
        uRam40050002 = (uint16_t)((uRam40050002 & 0xffbfU) | ((uint16_t)(enable != 0) << 6));
    }
    return busy == 0;
}

/* @k10d prime_mem_ctrl_4005_set_ctrl2_bit5 @ 0x1044c3d0
 * name: verified (PrimeMemCtrl4005Regs: update uRam40050002 bit 5 when controller idle)
 * unit: hardware
 * @end */
bool prime_mem_ctrl_4005_set_ctrl2_bit5(uint32_t self_raw, int enable)
{
    int busy;
    (void)self_raw;

    busy = prime_mem_ctrl_4005_is_busy();
    if (busy == 0) {
        uRam40050002 = (uint16_t)((uRam40050002 & 0xffdfU) | ((uint16_t)(enable != 0) << 5));
    }
    return busy == 0;
}

/* @k10d prime_mem_ctrl_4005_set_ctrl2_bit4 @ 0x1044c420
 * name: verified (PrimeMemCtrl4005Regs: update uRam40050002 bit 4 when controller idle)
 * unit: hardware
 * @end */
bool prime_mem_ctrl_4005_set_ctrl2_bit4(uint32_t self_raw, int enable)
{
    int busy;
    (void)self_raw;

    busy = prime_mem_ctrl_4005_is_busy();
    if (busy == 0) {
        uRam40050002 = (uint16_t)((uRam40050002 & 0xffefU) | ((uint16_t)(enable != 0) << 4));
    }
    return busy == 0;
}

/* @k10d prime_mem_ctrl_4005_is_busy @ 0x1044c496
 * name: verified (PrimeMemCtrl4005Regs: true when uRam40050004 bits[15:14] == 3)
 * unit: hardware
 * @end */
bool prime_mem_ctrl_4005_is_busy(void)
{
    return (uRam40050004 >> 14) == 3U;
}

/* @k10d prime_mem_ctrl_4005_set_cfg40_bit15_inv @ 0x1044c78a
 * name: verified (PrimeMemCtrl4005Regs: update uRam40050040 bit 15 = (disable == 0) when idle)
 * unit: hardware
 * @end */
bool prime_mem_ctrl_4005_set_cfg40_bit15_inv(uint32_t self_raw, int disable)
{
    int busy;
    (void)self_raw;

    busy = prime_mem_ctrl_4005_is_busy();
    if (busy == 0) {
        uRam40050040 = (uint16_t)((uRam40050040 & 0x7fffU) | ((uint16_t)(disable == 0) << 15));
    }
    return busy == 0;
}

/* @k10d prime_mem_ctrl_4005_set_cfg40_low12 @ 0x1044c7d8
 * name: verified (PrimeMemCtrl4005Regs: update uRam40050040 bits[11:0] when idle)
 * unit: hardware
 * @end */
bool prime_mem_ctrl_4005_set_cfg40_low12(uint32_t self_raw, uint16_t val)
{
    int busy;
    (void)self_raw;

    busy = prime_mem_ctrl_4005_is_busy();
    if (busy == 0) {
        uRam40050040 = (uint16_t)((uRam40050040 & 0xf000U) | (val & 0x0fffU));
    }
    return busy == 0;
}

/* @k10d prime_mem_ctrl_4005_set_cfg42_low12_even @ 0x1044c81a
 * name: verified (PrimeMemCtrl4005Regs: update uRam40050042 bits[11:1] (mask 0xffe) when idle)
 * unit: hardware
 * @end */
bool prime_mem_ctrl_4005_set_cfg42_low12_even(uint32_t self_raw, uint16_t val)
{
    int busy;
    (void)self_raw;

    busy = prime_mem_ctrl_4005_is_busy();
    if (busy == 0) {
        uRam40050042 = (uint16_t)((uRam40050042 & 0xf000U) | (val & 0x0ffeU));
    }
    return busy == 0;
}

/* @k10d prime_mem_ctrl_4005_set_cfg44_bit8 @ 0x1044c864
 * name: verified (PrimeMemCtrl4005Regs: update uRam40050044 bit 8 when idle)
 * unit: hardware
 * @end */
bool prime_mem_ctrl_4005_set_cfg44_bit8(uint32_t self_raw, int enable)
{
    int busy;
    (void)self_raw;

    busy = prime_mem_ctrl_4005_is_busy();
    if (busy == 0) {
        uRam40050044 = (uint16_t)((uRam40050044 & 0xfeffU) | ((uint16_t)(enable != 0) << 8));
    }
    return busy == 0;
}

/* @k10d prime_mem_ctrl_4005_set_cfg44_low5 @ 0x1044c8b6
 * name: verified (PrimeMemCtrl4005Regs: update uRam40050044 bits[4:0] when idle)
 * unit: hardware
 * @end */
bool prime_mem_ctrl_4005_set_cfg44_low5(uint32_t self_raw, uint16_t val)
{
    int busy;
    (void)self_raw;

    busy = prime_mem_ctrl_4005_is_busy();
    if (busy == 0) {
        uRam40050044 = (uint16_t)((uRam40050044 & 0xffe0U) | (val & 0x001fU));
    }
    return busy == 0;
}

/* @k10d prime_mem_ctrl_4005_set_cfg46_low8 @ 0x1044c8f6
 * name: verified (PrimeMemCtrl4005Regs: update uRam40050046 bits[7:0] when idle and val != 0)
 * unit: hardware
 * @end */
uint32_t prime_mem_ctrl_4005_set_cfg46_low8(uint32_t self_raw, int val)
{
    int busy;
    uint32_t ok = 0U;
    (void)self_raw;

    busy = prime_mem_ctrl_4005_is_busy();
    if ((busy == 0) && (val != 0)) {
        uRam40050046 = (uint16_t)((uRam40050046 & 0xff00U) | ((uint16_t)val & 0x00ffU));
        ok = 1U;
    }
    return ok;
}

/* @k10d prime_mem_ctrl_4005_base_delete @ 0x1044ce46
 * name: verified (cls_105a1c6c deleting dtor: resets vtables 0x105a1c6c / 0x105a1ddc, calls base dtor)
 * unit: hardware
 * @end */
void prime_mem_ctrl_4005_base_delete(IrqSourceDriverBase *self, uint32_t flags)
{
    if (self != (IrqSourceDriverBase *)0) {
        self->base.vtable     = 0x105a1c6cU/*ROM*/;
        self->irq_slot.vtable = 0x105a1ddcU/*ROM*/;
        irq_source_driver_base_delete(self, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d prime_mem_ctrl_4005_sub_delete @ 0x1044ce88
 * name: verified (0x105a1e04 secondary subobject deleting dtor: writes vtable @+8, frees if flags & 1)
 * unit: hardware
 * @end */
void prime_mem_ctrl_4005_sub_delete(void *self, uint32_t flags)
{
    if (self != (void *)0) {
        *(uint32_t *)((char *)self + 8) = 0x105a1e04U/*ROM*/;
        if ((flags & 1U) != 0U) {
            heap_free(self);
        }
    }
}
