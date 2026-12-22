#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_mutex.h"
#include "object_base.h"
#include "gpio_pin_driver.h"
#include "gpio_port_subsys_mgr.h"

typedef struct GpioPinCfg {
    volatile uint8_t *pdr;
    volatile uint8_t *ddr;
    volatile uint8_t *pfr;
    uint8_t           bit_mask;
    uint8_t           _pad[3];
    uint32_t          service_id;
    cls_105a2be0     *lock;
    uint8_t          *ddr_shadow;
    uint8_t          *pdr_shadow;
} GpioPinCfg;
_Static_assert(sizeof(GpioPinCfg) == 0x20, "GpioPinCfg size");

typedef struct GpioPortSpec {
    uint8_t pin_count;
    uint8_t has_pfr;
    int8_t  lock_idx;
} GpioPortSpec;

static const GpioPortSpec kGpioPorts[16] = {
    { 8U, 0U,  0 }, /* port 0x0: 0x50000100/200, lock[0] */
    { 7U, 1U, -1 }, /* port 0x1: 0x50000101/201/301 */
    { 8U, 1U,  1 }, /* port 0x2: 0x50000102/202/302, lock[1] */
    { 8U, 1U, -1 }, /* port 0x3: 0x50000103/203/303 */
    { 7U, 1U,  2 }, /* port 0x4: 0x50000104/204/304, lock[2] */
    { 8U, 1U, -1 }, /* port 0x5: 0x50000105/205/305 */
    { 8U, 1U, -1 }, /* port 0x6: 0x50000106/206/306 */
    { 8U, 0U,  4 }, /* port 0x7: 0x50000107/207, lock[4] */
    { 8U, 1U,  5 }, /* port 0x8: 0x50000108/208/308, lock[5] */
    { 8U, 1U,  6 }, /* port 0x9: 0x50000109/209/309, lock[6] */
    { 8U, 0U,  7 }, /* port 0xa: 0x5000010a/20a, lock[7] */
    { 8U, 0U,  8 }, /* port 0xb: 0x5000010b/20b, lock[8] */
    { 8U, 1U, -1 }, /* port 0xc: 0x5000010c/20c/30c */
    { 8U, 0U, -1 }, /* port 0xd: 0x5000010d/20d */
    { 8U, 0U, -1 }, /* port 0xe: pdr_e/ddr_e (SD access LED) */
    { 1U, 0U, -1 }, /* port 0xf: 0x5000010f/20f (bit 0 only) */
};

static const uint8_t kInitDdrShadow[16] = {
    0x00U, 0x70U, 0xefU, 0xffU, 0x7fU, 0xfeU, 0xe0U, 0x1fU,
    0x7eU, 0x05U, 0xffU, 0xffU, 0xf3U, 0xffU, 0xffU, 0x01U,
};

static const uint8_t kInitPdrShadow[16] = {
    0x00U, 0x0fU, 0xf7U, 0x00U, 0x00U, 0xecU, 0x10U, 0x00U,
    0xfeU, 0x04U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U,
};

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

/* @k10d get_or_create_singleton_object_10439b82 @ 0x10439b82
 * name: verified (GpioPortSubsysMgr singleton accessor at SDRAM 0x8001ebe8)
 * unit: hardware
 * @end */
GpioPortSubsysMgr *gpio_port_subsys_mgr_get_instance(void)
{
    if (iRam8001ee30 == 0) {
        iRam8001ee30 = 1;
        gpio_port_subsys_mgr_new((GpioPortSubsysMgr *)(void *)0x8001ebe8/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x8000fc90/*SDRAM*/);
    }
    return (GpioPortSubsysMgr *)(void *)0x8001ebe8/*SDRAM*/;
}

/* @k10d initialize_object_substructures @ 0x10439bba
 * name: verified (GpioPortSubsysMgr vslot[2]: init 9 bank mutexes + 119 GPIO pin drivers across 16 ports)
 * unit: hardware
 * @end */
uint32_t gpio_port_subsys_mgr_init_pins(GpioPortSubsysMgr *self)
{
    const uint32_t *svc_id_table = (const uint32_t *)(void *)0x105a028c/*ROM*/;
    GpioPinCfg cfg;
    uint32_t ret = 0U;
    uint32_t pin_idx = 0U;
    uint32_t i;

    for (i = 0U; i < 9U; i++) {
        rtos_mutex_create_auto((RtosMutex *)(void *)(uintptr_t)(&self->locks[i]), 1, 0x1f);
    }
    gpio_pin_config_new((GpioPinConfig *)(void *)(uintptr_t)((void *)&cfg));

    for (i = 0U; i < 16U; i++) {
        uint32_t bit;
        cfg.pdr = (volatile uint8_t *)(uintptr_t)(0x50000100U + i);
        cfg.ddr = (volatile uint8_t *)(uintptr_t)(0x50000200U + i);
        cfg.pfr = (kGpioPorts[i].has_pfr != 0U)
                      ? (volatile uint8_t *)(uintptr_t)(0x50000300U + i)
                      : (volatile uint8_t *)0;
        cfg.lock = (kGpioPorts[i].lock_idx >= 0)
                       ? &self->locks[kGpioPorts[i].lock_idx]
                       : (cls_105a2be0 *)0;
        cfg.ddr_shadow = &self->ddr_shadow[i];
        cfg.pdr_shadow = &self->pdr_shadow[i];

        for (bit = 0U; bit < kGpioPorts[i].pin_count; bit++) {
            ServiceBase *drv;
            cfg.bit_mask = (uint8_t)(1U << bit);
            cfg.service_id = svc_id_table[pin_idx];
            drv = (ServiceBase *)(void *)gpio_pin_driver_new((GpioPinDriver *)0, (const GpioPinConfig *)(const void *)(uintptr_t)((void *)&cfg));
            self->pins[pin_idx] = drv;
            if (drv != (ServiceBase *)0) {
                ret = drv_vcall_init(drv);
            }
            pin_idx++;
        }
    }

    gpio_pin_config_delete((GpioPinConfig *)(void *)&cfg, 2U);
    return ret;
}

/* @k10d invoke_virtual_slot_on_member_objects @ 0x1043b892
 * name: verified (GpioPortSubsysMgr vslot[3]: start all 119 GPIO pin drivers)
 * unit: hardware
 * @end */
uint32_t gpio_port_subsys_mgr_start_pins(GpioPortSubsysMgr *self)
{
    uint32_t i;

    for (i = 0U; i < 119U; i++) {
        if (self->pins[i] != (ServiceBase *)0) {
            drv_vcall_start(self->pins[i]);
        }
    }
    return 1U;
}

/* @k10d destroy_member_objects_1043b954 @ 0x1043b954
 * name: verified (GpioPortSubsysMgr vslot[4]: stop and destroy all 119 GPIO pin drivers)
 * unit: hardware
 * @end */
void gpio_port_subsys_mgr_stop_pins(GpioPortSubsysMgr *self)
{
    uint32_t i;

    for (i = 0U; i < 119U; i++) {
        if (self->pins[i] != (ServiceBase *)0) {
            drv_vcall_stop(self->pins[i]);
            if (self->pins[i] != (ServiceBase *)0) {
                drv_vcall_delete(self->pins[i], 3U);
            }
        }
        self->pins[i] = (ServiceBase *)0;
    }
}

/* @k10d cls_105a0468_new @ 0x1043b9bc
 * name: verified (GpioPortSubsysMgr ctor; SubsystemBase + 9 mutexes + 119 pin slots + shadow masks)
 * unit: hardware
 * @end */
GpioPortSubsysMgr *gpio_port_subsys_mgr_new(GpioPortSubsysMgr *self)
{
    if ((self != (GpioPortSubsysMgr *)0) ||
        (self = (GpioPortSubsysMgr *)heap_alloc((void *)sizeof(GpioPortSubsysMgr)),
         self != (GpioPortSubsysMgr *)0)) {
        uint32_t i;
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(void *)0x105a0468/*ROM*/;
        for (i = 0U; i < 9U; i++) {
            rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)(&self->locks[i]));
        }
        for (i = 0U; i < 119U; i++) {
            self->pins[i] = (ServiceBase *)0;
        }
        for (i = 0U; i < 16U; i++) {
            self->ddr_shadow[i] = kInitDdrShadow[i];
            self->pdr_shadow[i] = kInitPdrShadow[i];
        }
    }
    return self;
}

/* @k10d cls_105a0468_delete @ 0x1043bb54
 * name: verified (GpioPortSubsysMgr deleting dtor)
 * unit: hardware
 * @end */
void gpio_port_subsys_mgr_delete(GpioPortSubsysMgr *self, uint32_t flags)
{
    if (self != (GpioPortSubsysMgr *)0) {
        int i;
        self->vtable = (uint32_t)(void *)0x105a0468/*ROM*/;
        gpio_port_subsys_mgr_stop_pins(self);
        for (i = 8; i >= 0; i--) {
            rtos_mutex_delete((RtosMutex *)(void *)(uintptr_t)(&self->locks[i]), 2U);
        }
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
