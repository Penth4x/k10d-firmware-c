#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "core_periph_subsys_mgr.h"
#include "gpio_port_subsys_mgr.h"
#include "reload_timer_subsys_mgr.h"
#include "irq_mux_subsys_mgr.h"
#include "multi_timer_subsys_mgr.h"
#include "dma_ctrl_subsys_mgr.h"
#include "uart_bus_subsys_mgr.h"
#include "spi_bus_subsys_mgr.h"
#include "io_port_a_subsys_mgr.h"
#include "io_port_b_subsys_mgr.h"
#include "sys_ctrl_subsys_mgr.h"
#include "display_ctl_subsys_mgr.h"

static inline void subsys_vcall_slot2(void *obj)
{
    vtbl_entry *vt = *(vtbl_entry **)obj;
    vt[2].fn((uint32_t)(uintptr_t)obj + (uint32_t)(int32_t)vt[2].adj, 0U);
}

static inline void subsys_vcall_slot3(void *obj)
{
    vtbl_entry *vt = *(vtbl_entry **)obj;
    vt[3].fn((uint32_t)(uintptr_t)obj + (uint32_t)(int32_t)vt[3].adj, 0U);
}

static inline void subsys_vcall_slot4(void *obj)
{
    vtbl_entry *vt = *(vtbl_entry **)obj;
    vt[4].fn((uint32_t)(uintptr_t)obj + (uint32_t)(int32_t)vt[4].adj);
}

/* @k10d get_or_create_singleton_object_10443050 @ 0x10443050
 * name: verified (CorePeriphSubsysMgr singleton accessor at SDRAM 0x8001ef6c)
 * unit: hardware
 * @end */
CorePeriphSubsysMgr *core_periph_subsys_mgr_get_instance(void)
{
    if (_DAT_8001ef70/*SDRAM*/ == 0U) {
        _DAT_8001ef70/*SDRAM*/ = 1U;
        core_periph_subsys_mgr_new((CorePeriphSubsysMgr *)(void *)0x8001ef6c/*SDRAM*/);
        prepend_to_singly_linked_list((uint32_t *)(void *)0x8000fd6c/*SDRAM*/);
    }
    return (CorePeriphSubsysMgr *)(void *)0x8001ef6c/*SDRAM*/;
}

/* @k10d reset_twelve_subsystem_objects @ 0x10443082
 * name: verified (CorePeriphSubsysMgr vslot[2]: init 11 peripheral sub-singletons in boot order)
 * unit: hardware
 * @end */
void core_periph_subsys_mgr_init_subsystems(void)
{
    subsys_vcall_slot2((void *)gpio_port_subsys_mgr_get_instance());
    subsys_vcall_slot2((void *)irq_mux_subsys_mgr_get_instance());
    subsys_vcall_slot2((void *)reload_timer_subsys_mgr_get_instance());
    subsys_vcall_slot2((void *)io_port_b_subsys_mgr_get_instance());
    subsys_vcall_slot2((void *)sys_ctrl_subsys_mgr_get_instance());
    subsys_vcall_slot2((void *)display_ctl_subsys_mgr_get_instance());
    subsys_vcall_slot2((void *)dma_ctrl_subsys_mgr_get_instance());
    subsys_vcall_slot2((void *)uart_bus_subsys_mgr_get_instance());
    subsys_vcall_slot2((void *)multi_timer_subsys_mgr_get_instance());
    subsys_vcall_slot2((void *)spi_bus_subsys_mgr_get_instance());
    subsys_vcall_slot2((void *)io_port_a_subsys_mgr_get_instance());
}

/* @k10d reset_eleven_subsystem_objects @ 0x104431ac
 * name: verified (CorePeriphSubsysMgr vslot[3]: start 11 peripheral sub-singletons in boot order)
 * unit: hardware
 * @end */
void core_periph_subsys_mgr_start_subsystems(void)
{
    subsys_vcall_slot3((void *)gpio_port_subsys_mgr_get_instance());
    subsys_vcall_slot3((void *)irq_mux_subsys_mgr_get_instance());
    subsys_vcall_slot3((void *)reload_timer_subsys_mgr_get_instance());
    subsys_vcall_slot3((void *)io_port_b_subsys_mgr_get_instance());
    subsys_vcall_slot3((void *)sys_ctrl_subsys_mgr_get_instance());
    subsys_vcall_slot3((void *)display_ctl_subsys_mgr_get_instance());
    subsys_vcall_slot3((void *)dma_ctrl_subsys_mgr_get_instance());
    subsys_vcall_slot3((void *)uart_bus_subsys_mgr_get_instance());
    subsys_vcall_slot3((void *)multi_timer_subsys_mgr_get_instance());
    subsys_vcall_slot3((void *)spi_bus_subsys_mgr_get_instance());
    subsys_vcall_slot3((void *)io_port_a_subsys_mgr_get_instance());
}

/* @k10d invoke_virtual_slot_3_on_members_104432d6 @ 0x104432d6
 * name: verified (CorePeriphSubsysMgr vslot[4]: stop 11 peripheral sub-singletons in reverse order)
 * unit: hardware
 * @end */
void core_periph_subsys_mgr_stop_subsystems(CorePeriphSubsysMgr *self)
{
    (void)self;
    subsys_vcall_slot4((void *)io_port_a_subsys_mgr_get_instance());
    subsys_vcall_slot4((void *)spi_bus_subsys_mgr_get_instance());
    subsys_vcall_slot4((void *)multi_timer_subsys_mgr_get_instance());
    subsys_vcall_slot4((void *)uart_bus_subsys_mgr_get_instance());
    subsys_vcall_slot4((void *)dma_ctrl_subsys_mgr_get_instance());
    subsys_vcall_slot4((void *)display_ctl_subsys_mgr_get_instance());
    subsys_vcall_slot4((void *)sys_ctrl_subsys_mgr_get_instance());
    subsys_vcall_slot4((void *)io_port_b_subsys_mgr_get_instance());
    subsys_vcall_slot4((void *)reload_timer_subsys_mgr_get_instance());
    subsys_vcall_slot4((void *)irq_mux_subsys_mgr_get_instance());
    subsys_vcall_slot4((void *)gpio_port_subsys_mgr_get_instance());
}

/* @k10d cls_105a0e78_new @ 0x104433ea
 * name: verified (CorePeriphSubsysMgr ctor; SubsystemBase, vtable 0x105a0e78)
 * unit: hardware
 * @end */
CorePeriphSubsysMgr *core_periph_subsys_mgr_new(CorePeriphSubsysMgr *self)
{
    if ((self != (CorePeriphSubsysMgr *)0) ||
        (self = (CorePeriphSubsysMgr *)heap_alloc((void *)sizeof(CorePeriphSubsysMgr)),
         self != (CorePeriphSubsysMgr *)0)) {
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(void *)0x105a0e78/*ROM*/;
    }
    return self;
}

/* @k10d cls_105a0e78_delete @ 0x1044341e
 * name: verified (CorePeriphSubsysMgr deleting dtor; stops sub-singletons and destroys SubsystemBase)
 * unit: hardware
 * @end */
void core_periph_subsys_mgr_delete(CorePeriphSubsysMgr *self, uint32_t flags)
{
    if (self != (CorePeriphSubsysMgr *)0) {
        self->vtable = (uint32_t)(void *)0x105a0e78/*ROM*/;
        core_periph_subsys_mgr_stop_subsystems(self);
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
