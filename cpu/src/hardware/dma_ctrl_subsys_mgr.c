#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "dma_ctrl_subsys_mgr.h"
#include "dma_channel_driver.h"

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

/* @k10d get_or_create_singleton_object_1044229a @ 0x1044229a
 * name: verified (DmaCtrlSubsysMgr singleton accessor at SDRAM 0x8001ef3c)
 * unit: hardware
 * @end */
DmaCtrlSubsysMgr *dma_ctrl_subsys_mgr_get_instance(void)
{
    if (iRam8001ef50 == 0) {
        iRam8001ef50 = 1;
        dma_ctrl_subsys_mgr_new((DmaCtrlSubsysMgr *)(void *)0x8001ef3c/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x8000fd30/*SDRAM*/);
    }
    return (DmaCtrlSubsysMgr *)(void *)0x8001ef3c/*SDRAM*/;
}

/* @k10d initialize_four_child_objects @ 0x104422cc
 * name: verified (DmaCtrlSubsysMgr vslot[2]: init 4 FR-V DMA channels at 0xd00..0xd7c)
 * unit: hardware
 * @end */
uint32_t dma_ctrl_subsys_mgr_init_channels(DmaCtrlSubsysMgr *self)
{
    DmaChannelInitCfg cfg;
    ServiceBase *drv;
    uint32_t ret = 0U;
    uint32_t i;

    dma_channel_init_cfg_new(&cfg);
    for (i = 0U; i < 4U; i++) {
        uint32_t base = 0xd00U + (i * 0x20U);
        cfg.reg_ctrl0      = base + 0x00U;
        cfg.reg_status     = base + 0x02U;
        cfg.reg_ctrl1      = base + 0x04U;
        cfg.reg_src_addr   = base + 0x08U;
        cfg.reg_dst_addr   = base + 0x0cU;
        cfg.reg_src_stride = base + 0x10U;
        cfg.reg_dst_stride = base + 0x14U;
        cfg.reg_count      = base + 0x18U;
        cfg.reg_1c         = base + 0x1cU;
        cfg.service_id     = 0x9cU + i;
        cfg.irq_vec        = 0x27U + i;
        drv = (ServiceBase *)(void *)dma_channel_driver_new((DmaChannelDriver *)0, &cfg);
        self->channels[i] = drv;
        if (drv != (ServiceBase *)0) {
            ret = drv_vcall_init(drv);
        }
    }
    dma_channel_init_cfg_delete(&cfg, 2U);
    return ret;
}

/* @k10d invoke_slot2_on_four_members_10442536 @ 0x10442536
 * name: verified (DmaCtrlSubsysMgr vslot[3]: start all 4 DMA channel drivers)
 * unit: hardware
 * @end */
bool dma_ctrl_subsys_mgr_start_channels(DmaCtrlSubsysMgr *self)
{
    bool any = false;
    uint32_t i;

    for (i = 0U; i < 4U; i++) {
        if (self->channels[i] != (ServiceBase *)0) {
            drv_vcall_start(self->channels[i]);
            any = true;
        }
    }
    return any;
}

/* @k10d destroy_two_member_objects @ 0x104425da
 * name: verified (DmaCtrlSubsysMgr vslot[4]: stop and destroy all 4 DMA channel drivers)
 * unit: hardware
 * @end */
void dma_ctrl_subsys_mgr_stop_channels(DmaCtrlSubsysMgr *self)
{
    uint32_t i;

    for (i = 0U; i < 4U; i++) {
        if (self->channels[i] != (ServiceBase *)0) {
            drv_vcall_stop(self->channels[i]);
            if (self->channels[i] != (ServiceBase *)0) {
                drv_vcall_delete(self->channels[i], 3U);
            }
        }
        self->channels[i] = (ServiceBase *)0;
    }
}

/* @k10d cls_105a0d28_new @ 0x10442690
 * name: verified (DmaCtrlSubsysMgr ctor; SubsystemBase, vtable 0x105a0d28)
 * unit: hardware
 * @end */
DmaCtrlSubsysMgr *dma_ctrl_subsys_mgr_new(DmaCtrlSubsysMgr *self)
{
    if ((self != (DmaCtrlSubsysMgr *)0) ||
        (self = (DmaCtrlSubsysMgr *)heap_alloc((void *)sizeof(DmaCtrlSubsysMgr)),
         self != (DmaCtrlSubsysMgr *)0)) {
        uint32_t i;
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(void *)0x105a0d28/*ROM*/;
        for (i = 0U; i < 4U; i++) {
            self->channels[i] = (ServiceBase *)0;
        }
    }
    return self;
}

/* @k10d cls_105a0d28_delete @ 0x104426d8
 * name: verified (DmaCtrlSubsysMgr deleting dtor)
 * unit: hardware
 * @end */
void dma_ctrl_subsys_mgr_delete(DmaCtrlSubsysMgr *self, uint32_t flags)
{
    if (self != (DmaCtrlSubsysMgr *)0) {
        self->vtable = (uint32_t)(void *)0x105a0d28/*ROM*/;
        dma_ctrl_subsys_mgr_stop_channels(self);
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
