#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdhc_regs.h"
#include "rtos_mutex.h"
#include "sd_activity_led_driver.h"
#include "object_base.h"
#include "gpio_pin_driver.h"
#include "sd_card_subsys_mgr.h"
#include "irq_driver_base.h"
#include "service_registry.h"

typedef struct SdSlotInitCfg {
    uint32_t      clock_div;    /* +0x00: 0xc15c */
    uint32_t      clock_khz;    /* +0x04: 66000 */
    uint16_t      flag_a;       /* +0x08: 1 */
    uint16_t      flag_b;       /* +0x0a: 1 */
    uint8_t       mode_a;       /* +0x0c: 1 */
    uint8_t       mode_b;       /* +0x0d: 1 */
    uint8_t       _pad_0e[2];
    void         *gpio_pin;     /* +0x10: ServiceRegistry GPIO pin */
    uint32_t      bus_reg;      /* +0x14: ServiceRegistry bus entry */
    ServiceBase  *dma_helper_a; /* +0x18 */
    ServiceBase  *dma_helper_b; /* +0x1c */
    cls_105a2be0 *slot_lock;    /* +0x20 */
} SdSlotInitCfg;
_Static_assert(sizeof(SdSlotInitCfg) == 0x24, "SdSlotInitCfg size");

typedef struct SdSlotRomDesc {
    int32_t  bus_svc_id;   /* +0x00 */
    int32_t  gpio_svc_id;  /* +0x04 */
    uint32_t reg_svc_id;   /* +0x08 */
    uint32_t reserved_0c;  /* +0x0c */
    uint32_t lock_param;   /* +0x10 */
} SdSlotRomDesc;
_Static_assert(sizeof(SdSlotRomDesc) == 0x14, "SdSlotRomDesc size");

static inline uint32_t drv_vcall_slot2(ServiceBase *drv, void *arg)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)drv->vtable;
    return (uint32_t)vt[2].fn((uint32_t)(uintptr_t)drv + (uint32_t)(int32_t)vt[2].adj, arg);
}

static inline void drv_vcall_slot4(ServiceBase *drv)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)drv->vtable;
    vt[4].fn((uint32_t)(uintptr_t)drv + (uint32_t)(int32_t)vt[4].adj);
}

static inline void drv_vcall_slot11(ServiceBase *drv, uint32_t arg)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)drv->vtable;
    vt[11].fn((uint32_t)(uintptr_t)drv + (uint32_t)(int32_t)vt[11].adj, arg);
}

static inline void drv_vcall_delete(ServiceBase *drv, uint32_t flags)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)drv->vtable;
    vt[1].fn((uint32_t)(uintptr_t)drv + (uint32_t)(int32_t)vt[1].adj, flags);
}

/* @k10d get_or_init_singleton_object_104468ae @ 0x104468ae
 * name: verified (SdCardSubsysMgr singleton accessor at SDRAM 0x8002efa8)
 * unit: hardware
 * @end */
SdCardSubsysMgr *sd_card_subsys_mgr_get_instance(void)
{
    if (_DAT_8002efcc == 0U) {
        _DAT_8002efcc = 1U;
        sd_card_subsys_mgr_new((SdCardSubsysMgr *)(void *)0x8002efa8/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x8000fdd0/*SDRAM*/);
    }
    return (SdCardSubsysMgr *)(void *)0x8002efa8/*SDRAM*/;
}

/* @k10d init_object_with_four_helpers_104468e0 @ 0x104468e0
 * name: verified (SdCardSubsysMgr vslot[2]: init DMA helpers, 2 card slots, and aux driver)
 * unit: hardware
 * @end */
void sd_card_subsys_mgr_init(SdCardSubsysMgr *self)
{
    sd_card_subsys_mgr_init_dma_a(self);
    sd_card_subsys_mgr_init_dma_b(self);
    sd_card_subsys_mgr_init_slot(self, 0);
    sd_card_subsys_mgr_init_slot(self, 1);
    sd_card_subsys_mgr_init_aux_driver(self);
}

/* @k10d release_two_virtual_objects @ 0x10446902
 * name: verified (SdCardSubsysMgr vslot[3]: start both SD card slot controllers with arg 0)
 * unit: hardware
 * @end */
uint32_t sd_card_subsys_mgr_start(SdCardSubsysMgr *self)
{
    if (self->slots[0] != (ServiceBase *)0) {
        drv_vcall_slot11(self->slots[0], 0U);
    }
    if (self->slots[1] != (ServiceBase *)0) {
        drv_vcall_slot11(self->slots[1], 0U);
    }
    return 1U;
}

/* @k10d destroy_derived_object_members @ 0x10446950
 * name: verified (SdCardSubsysMgr vslot[4]: stop and destroy slots, locks, DMA helpers, aux driver)
 * unit: hardware
 * @end */
void sd_card_subsys_mgr_stop(SdCardSubsysMgr *self)
{
    uint32_t i;

    for (i = 0U; i < 2U; i++) {
        if (self->slots[i] != (ServiceBase *)0) {
            drv_vcall_slot4(self->slots[i]);
            if (self->slots[i] != (ServiceBase *)0) {
                drv_vcall_delete(self->slots[i], 3U);
            }
        }
        if (self->slot_locks[i] != (cls_105a2be0 *)0) {
            rtos_mutex_delete((RtosMutex *)(void *)(uintptr_t)(self->slot_locks[i]), 2U);
            heap_free((void *)self->slot_locks[i]);
        }
        self->slots[i] = (ServiceBase *)0;
        self->slot_locks[i] = (cls_105a2be0 *)0;
    }

    if (self->dma_helper_a != (ServiceBase *)0) {
        drv_vcall_delete(self->dma_helper_a, 3U);
    }
    if (self->dma_helper_b != (ServiceBase *)0) {
        drv_vcall_delete(self->dma_helper_b, 3U);
    }
    if (self->aux_driver != (ServiceBase *)0) {
        drv_vcall_delete(self->aux_driver, 3U);
    }
}

/* @k10d release_two_vtable_objects @ 0x10446a7a
 * name: verified (SdCardSubsysMgr vslot[5]: enable both slot controllers with arg 1 + unmask IRQ bit 23)
 * unit: hardware
 * @end */
void sd_card_subsys_mgr_launch(SdCardSubsysMgr *self)
{
    if (self->slots[0] != (ServiceBase *)0) {
        drv_vcall_slot11(self->slots[0], 1U);
    }
    if (self->slots[1] != (ServiceBase *)0) {
        drv_vcall_slot11(self->slots[1], 1U);
    }
    clear_bit23_at_0x6b000004((int)(uintptr_t)self->irq_mux);
}

/* @k10d initialize_camera_mode_context_10446ad4 @ 0x10446ad4
 * name: verified (SdCardSubsysMgr: allocate and configure card slot 0 or 1 from ROM table 0x105a1888)
 * unit: hardware
 * @end */
uint32_t sd_card_subsys_mgr_init_slot(SdCardSubsysMgr *self, int slot_idx)
{
    const SdSlotRomDesc *table = (const SdSlotRomDesc *)(void *)0x105a1888/*ROM*/;
    const SdSlotRomDesc *desc = &table[slot_idx];
    SdSlotInitCfg cfg;
    void *reg;
    void *gpio_pin;
    uint32_t bus_reg;
    ServiceBase *slot;
    cls_105a2be0 *lock;
    uint32_t ret;

    reg = (void *)service_registry_get_instance();
    gpio_pin = (void *)(uintptr_t)service_registry_lookup(reg, desc->gpio_svc_id);
    reg = (void *)service_registry_get_instance();
    bus_reg = service_registry_lookup(reg, desc->bus_svc_id);

    slot = (ServiceBase *)(void *)(uintptr_t)cls_105a1a84_new((cls_105a1a84 *)0, 0);
    self->slots[slot_idx] = slot;

    lock = (cls_105a2be0 *)heap_alloc((void *)0xc);
    if (lock != (cls_105a2be0 *)0) {
        rtos_mutex_new((RtosMutex *)(void *)lock);
        lock[1].field_0x0 = desc->lock_param;
    }
    self->slot_locks[slot_idx] = lock;

    ret = sdhc_regs_init_lock((SdhcRegs *)(void *)(uintptr_t)((char *)self->slot_locks[slot_idx]));
    gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)gpio_pin);
    gpio_pin_driver_set_output((GpioPinDriver *)(void *)gpio_pin);

    initialize_36_byte_struct((uint32_t *)(void *)&cfg);
    cfg.clock_div = 0xc15cU;
    cfg.clock_khz = 66000U;
    cfg.flag_a = 1U;
    cfg.flag_b = 1U;
    cfg.mode_a = 1U;
    cfg.mode_b = 1U;
    cfg.gpio_pin = gpio_pin;
    cfg.bus_reg = bus_reg;
    cfg.dma_helper_a = self->dma_helper_a;
    cfg.dma_helper_b = self->dma_helper_b;
    cfg.slot_lock = self->slot_locks[slot_idx];

    if (drv_vcall_slot2(self->slots[slot_idx], &cfg) != 0U) {
        irq_source_driver_base_register_service(
            (IrqSourceDriverBase *)(void *)self->slots[slot_idx], desc->reg_svc_id);
        ret = sd_card_subsys_mgr_bind_slot_irq(self, slot_idx);
    }
    free_if_flag_set_1044a988((uint32_t *)(void *)&cfg, 2U);
    return ret;
}

/* @k10d initialize_subobject_with_config @ 0x10446c1c
 * name: verified (SdCardSubsysMgr: init DMA channel 3 helper A cls_105c11c8 at 0xd60..0xd7c)
 * unit: hardware
 * @end */
void sd_card_subsys_mgr_init_dma_a(SdCardSubsysMgr *self)
{
    uint32_t cfg[9] = {
        0xd60U, 0xd62U, 0xd64U, 0xd68U, 0xd6cU, 0xd70U, 0xd74U, 0xd78U, 0xd7cU
    };
    ServiceBase *drv = (ServiceBase *)(void *)cls_105c11c8_new((cls_105c11c8 *)0);
    self->dma_helper_a = drv;
    if (drv != (ServiceBase *)0) {
        drv_vcall_slot2(drv, cfg);
    }
}

/* @k10d initialize_object_with_virtual_call_10446cb4 @ 0x10446cb4
 * name: verified (SdCardSubsysMgr: init DMA channel 3 helper B cls_105c1218 at 0xd60..0xd7c)
 * unit: hardware
 * @end */
void sd_card_subsys_mgr_init_dma_b(SdCardSubsysMgr *self)
{
    uint32_t cfg[9] = {
        0xd60U, 0xd62U, 0xd64U, 0xd68U, 0xd6cU, 0xd70U, 0xd74U, 0xd78U, 0xd7cU
    };
    ServiceBase *drv = (ServiceBase *)(void *)cls_105c1218_new((cls_105c1218 *)0);
    self->dma_helper_b = drv;
    if (drv != (ServiceBase *)0) {
        drv_vcall_slot2(drv, cfg);
    }
}

/* @k10d initialize_subobject_at_offset_0x1c @ 0x10446d4c
 * name: verified (SdCardSubsysMgr: init aux driver cls_105c2120 and register service 0xcd)
 * unit: hardware
 * @end */
uint32_t sd_card_subsys_mgr_init_aux_driver(SdCardSubsysMgr *self)
{
    ServiceBase *drv = (ServiceBase *)(void *)sd_activity_led_driver_new((SdActivityLedDriver *)(void *)((cls_105c2120 *)0));
    self->aux_driver = drv;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(void *)drv, 0xcd);
    if (drv != (ServiceBase *)0) {
        drv_vcall_slot2(drv, (void *)0);
    }
    return 1U;
}

/* @k10d dispatch_mode_command_10446d8a @ 0x10446d8a
 * name: verified (SdCardSubsysMgr: bind slot 0 to IRQ mux 0x0e event 0x3f or slot 1 to IRQ 0x1e)
 * unit: hardware
 * @end */
uint32_t sd_card_subsys_mgr_bind_slot_irq(SdCardSubsysMgr *self, int slot_idx)
{
    if (slot_idx == 0) {
        void *reg = (void *)service_registry_get_instance();
        uint8_t *mux = (uint8_t *)(uintptr_t)service_registry_lookup(reg, 0x0e);
        uint32_t listener;
        vtbl_entry *vt;
        self->irq_mux = (void *)mux;
        listener = (self->slots[0] != (ServiceBase *)0)
                       ? ((uint32_t)(uintptr_t)self->slots[0] + 8U)
                       : 0U;
        vt = *(vtbl_entry **)(mux + 8);
        vt[3].fn((uint32_t)(uintptr_t)(mux + 8) + (uint32_t)(int32_t)vt[3].adj, listener, 0x3fU);
        return 1U;
    }
    if (slot_idx == 1) {
        irq_source_driver_base_bind_irq((IrqSourceDriverBase *)(void *)self->slots[1], 0x1e);
        return 1U;
    }
    return 0U;
}

/* @k10d cls_105a18b4_new @ 0x10446df4
 * name: verified (SdCardSubsysMgr ctor; SubsystemBase, vtable 0x105a18b4)
 * unit: hardware
 * @end */
SdCardSubsysMgr *sd_card_subsys_mgr_new(SdCardSubsysMgr *self)
{
    if ((self != (SdCardSubsysMgr *)0) ||
        (self = (SdCardSubsysMgr *)heap_alloc((void *)sizeof(SdCardSubsysMgr)),
         self != (SdCardSubsysMgr *)0)) {
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(uintptr_t)&DAT_105a18b4/*ROM*/;
        self->dma_helper_a = (ServiceBase *)0;
        self->dma_helper_b = (ServiceBase *)0;
        self->aux_driver = (ServiceBase *)0;
        self->irq_mux = (void *)0;
        self->slots[0] = (ServiceBase *)0;
        self->slot_locks[0] = (cls_105a2be0 *)0;
        self->slots[1] = (ServiceBase *)0;
        self->slot_locks[1] = (cls_105a2be0 *)0;
    }
    return self;
}

/* @k10d cls_105a18b4_delete @ 0x10446e4e
 * name: verified (SdCardSubsysMgr deleting dtor)
 * unit: hardware
 * @end */
void sd_card_subsys_mgr_delete(SdCardSubsysMgr *self, uint32_t flags)
{
    if (self != (SdCardSubsysMgr *)0) {
        self->vtable = (uint32_t)(uintptr_t)&DAT_105a18b4/*ROM*/;
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
