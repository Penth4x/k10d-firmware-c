#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "spi_bus_subsys_mgr.h"
#include "spi_port_driver.h"
#include "service_registry.h"

static inline uint32_t drv_vcall_init(ServiceBase *drv)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)drv->vtable;
    return (uint32_t)vt[2].fn((uint32_t)(uintptr_t)drv + (uint32_t)(int32_t)vt[2].adj, 0U);
}

static inline void drv_vcall_start(ServiceBase *drv)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)drv->vtable;
    vt[3].fn((uint32_t)(uintptr_t)drv + (uint32_t)(int32_t)vt[3].adj, 0U);
}

static inline void drv_vcall_stop(ServiceBase *drv)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)drv->vtable;
    vt[4].fn((uint32_t)(uintptr_t)drv + (uint32_t)(int32_t)vt[4].adj);
}

static inline void drv_vcall_delete(ServiceBase *drv, uint32_t flags)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)drv->vtable;
    vt[1].fn((uint32_t)(uintptr_t)drv + (uint32_t)(int32_t)vt[1].adj, flags);
}

/* @k10d get_or_create_object_at_8001ef10 @ 0x104408e0
 * name: verified (SpiBusSubsysMgr singleton accessor at SDRAM 0x8001ef10)
 * unit: hardware
 * @end */
SpiBusSubsysMgr *spi_bus_subsys_mgr_get_instance(void)
{
    if (iRam8001ef20 == 0) {
        iRam8001ef20 = 1;
        spi_bus_subsys_mgr_new((SpiBusSubsysMgr *)(void *)0x8001ef10/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x8000fcf4/*SDRAM*/);
    }
    return (SpiBusSubsysMgr *)(void *)0x8001ef10/*SDRAM*/;
}

/* @k10d init_three_mmio_channel_objects @ 0x10440912
 * name: verified (SpiBusSubsysMgr vslot[2]: create and init 3 SPI channels 0x5c004000/20/40)
 * unit: hardware
 * @end */
uint32_t spi_bus_subsys_mgr_init_channels(SpiBusSubsysMgr *self)
{
    uint32_t cfg[9];
    void *registry = (void *)service_registry_get_instance();
    ServiceBase *ch;
    uint32_t ret = 0U;

    spi_port_config_new((SpiPortConfig *)(void *)cfg);
    cfg[3] = service_registry_lookup(registry, 0x10);

    cfg[0] = service_registry_lookup(registry, 0x3c);
    cfg[1] = service_registry_lookup(registry, 0x38);
    cfg[2] = service_registry_lookup(registry, 0x3a);
    cfg[4] = 0x5c004000U;
    cfg[5] = 0x5c004003U;
    cfg[6] = 0x5c004004U;
    cfg[8] = 0x41U;
    cfg[7] = 0xb4U;
    ch = &spi_port_driver_new((SpiPortDriver *)0, (const SpiPortConfig *)(const void *)cfg)->base.base;
    self->channels[0] = ch;
    if (ch != (ServiceBase *)0) {
        drv_vcall_init(ch);
    }

    cfg[0] = service_registry_lookup(registry, 0x51);
    cfg[1] = service_registry_lookup(registry, 0x4f);
    cfg[2] = service_registry_lookup(registry, 0x50);
    cfg[4] = 0x5c004020U;
    cfg[5] = 0x5c004023U;
    cfg[6] = 0x5c004024U;
    cfg[8] = 0x42U;
    cfg[7] = 0xb5U;
    ch = &spi_port_driver_new((SpiPortDriver *)0, (const SpiPortConfig *)(const void *)cfg)->base.base;
    self->channels[1] = ch;
    if (ch != (ServiceBase *)0) {
        drv_vcall_init(ch);
    }

    cfg[0] = service_registry_lookup(registry, 0x41);
    cfg[1] = service_registry_lookup(registry, 0x42);
    cfg[2] = service_registry_lookup(registry, 0x43);
    cfg[4] = 0x5c004040U; /* SPI-CPUCOM */
    cfg[5] = 0x5c004043U;
    cfg[8] = 0x43U;
    cfg[6] = 0x5c004044U;
    cfg[7] = 0xb6U;
    ch = &spi_port_driver_new((SpiPortDriver *)0, (const SpiPortConfig *)(const void *)cfg)->base.base;
    self->channels[2] = ch;
    if (ch != (ServiceBase *)0) {
        ret = drv_vcall_init(ch);
    }

    spi_port_config_delete((SpiPortConfig *)(void *)cfg, 2U);
    return ret;
}

/* @k10d release_three_child_objects @ 0x10440ad6
 * name: verified (SpiBusSubsysMgr vslot[3]: start all 3 SPI channel drivers)
 * unit: hardware
 * @end */
uint32_t spi_bus_subsys_mgr_start_channels(SpiBusSubsysMgr *self)
{
    uint32_t i;
    for (i = 0U; i < SPI_BUS_CHANNEL_COUNT; i++) {
        if (self->channels[i] != (ServiceBase *)0) {
            drv_vcall_start(self->channels[i]);
        }
    }
    return 1U;
}

/* @k10d release_three_member_objects @ 0x10440b4a
 * name: verified (SpiBusSubsysMgr vslot[4]: stop, delete, and clear all 3 SPI channels)
 * unit: hardware
 * @end */
void spi_bus_subsys_mgr_stop_channels(SpiBusSubsysMgr *self)
{
    uint32_t i;
    for (i = 0U; i < SPI_BUS_CHANNEL_COUNT; i++) {
        if (self->channels[i] != (ServiceBase *)0) {
            drv_vcall_stop(self->channels[i]);
            if (self->channels[i] != (ServiceBase *)0) {
                drv_vcall_delete(self->channels[i], 3U);
            }
        }
        self->channels[i] = (ServiceBase *)0;
    }
}

/* @k10d cls_105a0b64_new @ 0x10440c20
 * name: verified (SpiBusSubsysMgr ctor; SubsystemBase + 3 NULL SPI slots, vtable 0x105a0b64)
 * unit: hardware
 * @end */
SpiBusSubsysMgr *spi_bus_subsys_mgr_new(SpiBusSubsysMgr *self)
{
    if ((self != (SpiBusSubsysMgr *)0) ||
        (self = (SpiBusSubsysMgr *)heap_alloc((void *)sizeof(SpiBusSubsysMgr)),
         self != (SpiBusSubsysMgr *)0)) {
        uint32_t i;
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(void *)0x105a0b64/*ROM*/;
        for (i = 0U; i < SPI_BUS_CHANNEL_COUNT; i++) {
            self->channels[i] = (ServiceBase *)0;
        }
    }
    return self;
}

/* @k10d cls_105a0b64_delete @ 0x10440c62
 * name: verified (SpiBusSubsysMgr deleting dtor; stops channels and destroys SubsystemBase)
 * unit: hardware
 * @end */
void spi_bus_subsys_mgr_delete(SpiBusSubsysMgr *self, uint32_t flags)
{
    if (self != (SpiBusSubsysMgr *)0) {
        self->vtable = (uint32_t)(void *)0x105a0b64/*ROM*/;
        spi_bus_subsys_mgr_stop_channels(self);
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
