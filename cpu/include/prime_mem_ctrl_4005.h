/* ---------------------------------------------------------------------------
 * prime_mem_ctrl_4005.h — PRIME Memory Controller 0x40050000 Driver & Manager
 *
 * - PrimeMemCtrl4005Driver  (cls_105a1bec, 0x10 B, inherits IrqSourceDriverBase;
 *   primary vtable 0x105a1bec, secondary vtable 0x105a1c14)
 * - PrimeMemCtrl4005Manager (cls_105a1c3c, 0x08 B, inherits ObjectBase;
 *   singleton @ 0x8002efec, vtable 0x105a1c3c, owns PrimeMemCtrl4005Driver)
 * - PrimeMemCtrl4005Regs    (0x01 B helper for 0x40050000..0x40050046 MMIO)
 * - PrimeMemCtrl4005Base    (cls_105a1c6c, 0x10 B, base dtor + subobject dtor)
 * --------------------------------------------------------------------------- */
#ifndef K10D_PRIME_MEM_CTRL_4005_H
#define K10D_PRIME_MEM_CTRL_4005_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"
#include "object_base.h"

typedef struct PrimeMemCtrl4005Driver {
    IrqSourceDriverBase base; /* +0x00..+0x0f: vtable 0x105a1bec / 0x105a1c14 */
} PrimeMemCtrl4005Driver;
_Static_assert(sizeof(PrimeMemCtrl4005Driver) == 0x10, "PrimeMemCtrl4005Driver size");
_Static_assert(offsetof(PrimeMemCtrl4005Driver, base) == 0x00, "PrimeMemCtrl4005Driver.base");

typedef struct PrimeMemCtrl4005Manager {
    ObjectBase              base;   /* +0x00: vtable 0x105a1c3c */
    PrimeMemCtrl4005Driver *driver; /* +0x04: owned PrimeMemCtrl4005Driver (svc 0x88) */
} PrimeMemCtrl4005Manager;
_Static_assert(sizeof(PrimeMemCtrl4005Manager) == 0x08, "PrimeMemCtrl4005Manager size");
_Static_assert(offsetof(PrimeMemCtrl4005Manager, base)   == 0x00, "PrimeMemCtrl4005Manager.base");
_Static_assert(offsetof(PrimeMemCtrl4005Manager, driver) == 0x04, "PrimeMemCtrl4005Manager.driver");

/* PrimeMemCtrl4005Driver (cls_105a1bec) */
PrimeMemCtrl4005Driver *prime_mem_ctrl_4005_driver_new(PrimeMemCtrl4005Driver *self);
void     prime_mem_ctrl_4005_driver_delete(PrimeMemCtrl4005Driver *self, uint32_t flags);
uint32_t prime_mem_ctrl_4005_driver_vslot2_ok(void);
uint32_t prime_mem_ctrl_4005_driver_vslot3_ok(void);
uint32_t prime_mem_ctrl_4005_driver_vslot4_noop(uint32_t self_raw);

/* PrimeMemCtrl4005Manager (cls_105a1c3c) */
PrimeMemCtrl4005Manager *prime_mem_ctrl_4005_mgr_get_instance(void);
PrimeMemCtrl4005Manager *prime_mem_ctrl_4005_mgr_new(PrimeMemCtrl4005Manager *self);
void     prime_mem_ctrl_4005_mgr_delete(PrimeMemCtrl4005Manager *self, uint32_t flags);
void     prime_mem_ctrl_4005_mgr_init(PrimeMemCtrl4005Manager *self);
uint32_t prime_mem_ctrl_4005_mgr_start(PrimeMemCtrl4005Manager *self);
void     prime_mem_ctrl_4005_mgr_stop(PrimeMemCtrl4005Manager *self);
uint32_t prime_mem_ctrl_4005_mgr_vslot5_noop(uint32_t self_raw);

/* PrimeMemCtrl4005Regs (0x40050000..0x40050046 MMIO accessors) */
void     prime_mem_ctrl_4005_regs_new(void *self);
void     prime_mem_ctrl_4005_regs_delete(void *self, uint32_t flags);
bool     prime_mem_ctrl_4005_is_busy(void);
bool     prime_mem_ctrl_4005_set_ctrl0_bit15(uint32_t self_raw, int enable);
bool     prime_mem_ctrl_4005_set_ctrl2_bit11(uint32_t self_raw, int enable);
bool     prime_mem_ctrl_4005_set_ctrl2_bit7(uint32_t self_raw, int enable);
bool     prime_mem_ctrl_4005_set_ctrl2_bit6(uint32_t self_raw, int enable);
bool     prime_mem_ctrl_4005_set_ctrl2_bit5(uint32_t self_raw, int enable);
bool     prime_mem_ctrl_4005_set_ctrl2_bit4(uint32_t self_raw, int enable);
bool     prime_mem_ctrl_4005_set_cfg40_bit15_inv(uint32_t self_raw, int disable);
bool     prime_mem_ctrl_4005_set_cfg40_low12(uint32_t self_raw, uint16_t val);
bool     prime_mem_ctrl_4005_set_cfg42_low12_even(uint32_t self_raw, uint16_t val);
bool     prime_mem_ctrl_4005_set_cfg44_bit8(uint32_t self_raw, int enable);
bool     prime_mem_ctrl_4005_set_cfg44_low5(uint32_t self_raw, uint16_t val);
uint32_t prime_mem_ctrl_4005_set_cfg46_low8(uint32_t self_raw, int val);

/* PrimeMemCtrl4005Base (cls_105a1c6c) & secondary subobject dtors */
void     prime_mem_ctrl_4005_base_delete(IrqSourceDriverBase *self, uint32_t flags);
void     prime_mem_ctrl_4005_sub_delete(void *self, uint32_t flags);

#endif /* K10D_PRIME_MEM_CTRL_4005_H */
