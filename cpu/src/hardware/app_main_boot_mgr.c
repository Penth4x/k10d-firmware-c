#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "img_proc_subsys_mgr.h"
#include "img_pipeline_subsys_mgr.h"
#include "mode_ctrl_subsys_mgr.h"
#include "event_ctx_subsys_mgr.h"
#include "app_main_boot_mgr.h"
#include "irq_dispatcher.h"
#include "core_periph_subsys_mgr.h"
#include "sd_card_subsys_mgr.h"
#include "spi_reg_subsys_mgr.h"
#include "nor_flash_subsys_mgr.h"
#include "eeprom_subsys_mgr.h"
#include "display_engine_subsys_mgr.h"
#include "camera_hw_subsystem_mgr.h"
#include "usb_hdc_subsystem.h"
#include "ui_screen_mgr.h"
#include "nv_settings_subsystem.h"
#include "camera_settings_mgr.h"
#include "rtc_clock_mgr.h"
#include "osd_blitter.h"
#include "cpucom_channel_mgr.h"
#include "media_root_mgr.h"
#include "cpucom_mgr.h"
#include "cpucom_cam_ctrl_mgr.h"
#include "fw_update_mgr.h"
#include "fw_updater.h"
#include "screen_manager_holder.h"
#include "settings_dispatcher_mgr.h"
#include "top_lcd_subsystem.h"
#include "service_ctrl_mgr.h"
#include "factory_test_host_mgr.h"
#include "service_registry.h"
#include "console_uart.h"

#ifdef K10D_CUSTOM_LVGL_LUA
extern void k10d_lua_lvgl_boot_ui(void);
#endif

static inline void subsys_vcall_init(void *obj)
{
    vtbl_entry *vt = *(vtbl_entry **)obj;
    vt[2].fn((uint32_t)(uintptr_t)obj + (uint32_t)(int32_t)vt[2].adj, 0U);
}

static inline void subsys_vcall_start(void *obj)
{
    vtbl_entry *vt = *(vtbl_entry **)obj;
    vt[3].fn((uint32_t)(uintptr_t)obj + (uint32_t)(int32_t)vt[3].adj, 0U);
}

static inline void subsys_vcall_launch(void *obj)
{
    vtbl_entry *vt = *(vtbl_entry **)obj;
    vt[5].fn((uint32_t)(uintptr_t)obj + (uint32_t)(int32_t)vt[5].adj);
}

/* @k10d init_singleton_getter @ 0x10438a58
 * name: verified (AppMainBootMgr singleton accessor at SDRAM 0x8001ebe0)
 * unit: hardware
 * @end */
AppMainBootMgr *app_main_boot_mgr_get_instance(void)
{
    if (iRam8001ebe4 == 0) {
        iRam8001ebe4 = 1;
        app_main_boot_mgr_new((AppMainBootMgr *)(void *)0x8001ebe0/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x8000fc7c/*SDRAM*/);
    }
    return (AppMainBootMgr *)(void *)0x8001ebe0/*SDRAM*/;
}

/* @k10d appmain_init_method1 @ 0x10438a90
 * name: verified (AppMainBootMgr vslot[2]: init INTC/IRQ/registry + 8 HW + 17 App + 2 Event subsystems)
 * unit: hardware
 * @end */
uint32_t app_main_boot_mgr_init_all(AppMainBootMgr *self)
{
    console_uart_init();
    console_trace_enter_noop(0);
    service_registry_get_instance();
    irq_dispatch_prologue();
    intc_init();
    app_main_boot_mgr_init_hw_subsystems(self, 0U);
    app_main_boot_mgr_init_app_subsystems(self, 0U);
    app_main_boot_mgr_init_event_subsystems(self, 0U);
    return 1U;
}

/* @k10d appmain_init_method2 @ 0x10438ad8
 * name: verified (AppMainBootMgr vslot[3]: start 8 HW + 16 App + FwUpdate check + 2 Event subsystems)
 * unit: hardware
 * @end */
uint32_t app_main_boot_mgr_start_all(AppMainBootMgr *self)
{
    FwUpdateMgr *fw_mgr;

    app_main_boot_mgr_start_hw_subsystems(self, 0U);
    app_main_boot_mgr_start_app_subsystems(self, 0U);
    fw_mgr = fw_update_mgr_get_instance();
    subsys_vcall_start((void *)fw_mgr);
    fw_mgr = fw_update_mgr_get_instance();
    firmware_update_handler(fw_mgr->fw_updater, __frv_reg_unset(5), __frv_reg_unset(6),
                            (void *)__frv_reg_unset(7));
    app_main_boot_mgr_start_event_subsystems(self, 0U);
    return 1U;
}

/* @k10d empty_stub_10438b26 @ 0x10438b26
 * name: verified (AppMainBootMgr vslot[4]: bare-ret no-op stub returning r4 unchanged)
 * unit: hardware
 * @end */
uint32_t app_main_boot_mgr_stop_noop(uint32_t self)
{
    return self;
}

/* @k10d appmain_init_method3 @ 0x10438b28
 * name: verified (AppMainBootMgr vslot[5]: launch RTOS tasks on all 3 subsystem tiers)
 * unit: hardware
 * @end */
void app_main_boot_mgr_launch_all(AppMainBootMgr *self)
{
    app_main_boot_mgr_launch_hw_subsystems();
    app_main_boot_mgr_launch_app_subsystems(self);
    app_main_boot_mgr_launch_event_subsystems(self);
}

/* @k10d invoke_virtual_slot_two_on_objects_10438b44 @ 0x10438b44
 * name: verified (AppMainBootMgr stage 1 init: 8 core hardware subsystem managers)
 * unit: hardware
 * @end */
void app_main_boot_mgr_init_hw_subsystems(AppMainBootMgr *self, uint32_t unused_flag)
{
    (void)self;
    (void)unused_flag;
    subsys_vcall_init((void *)core_periph_subsys_mgr_get_instance());
    subsys_vcall_init((void *)sd_card_subsys_mgr_get_instance());
    subsys_vcall_init((void *)camera_hw_subsystem_mgr_get_instance());
    subsys_vcall_init((void *)display_engine_subsys_mgr_get_instance());
    subsys_vcall_init((void *)nor_flash_subsys_mgr_get_instance());
    subsys_vcall_init((void *)spi_reg_subsys_mgr_get_instance());
    subsys_vcall_init((void *)eeprom_subsys_mgr_get_instance());
    subsys_vcall_init((void *)usb_hdc_subsystem_get_instance());
}

/* @k10d invoke_virtual_slot_3_on_eight_objects @ 0x10438c20
 * name: verified (AppMainBootMgr stage 1 start: 8 core hardware subsystem managers)
 * unit: hardware
 * @end */
void app_main_boot_mgr_start_hw_subsystems(AppMainBootMgr *self, uint32_t unused_flag)
{
    (void)self;
    (void)unused_flag;
    subsys_vcall_start((void *)core_periph_subsys_mgr_get_instance());
    subsys_vcall_start((void *)sd_card_subsys_mgr_get_instance());
    subsys_vcall_start((void *)camera_hw_subsystem_mgr_get_instance());
    subsys_vcall_start((void *)display_engine_subsys_mgr_get_instance());
    subsys_vcall_start((void *)nor_flash_subsys_mgr_get_instance());
    subsys_vcall_start((void *)spi_reg_subsys_mgr_get_instance());
    subsys_vcall_start((void *)eeprom_subsys_mgr_get_instance());
    subsys_vcall_start((void *)usb_hdc_subsystem_get_instance());
}

/* @k10d invoke_virtual_slot_on_eight_objects @ 0x10438cfe
 * name: verified (AppMainBootMgr stage 1 launch: 8 core hardware subsystem managers)
 * unit: hardware
 * @end */
void app_main_boot_mgr_launch_hw_subsystems(void)
{
    subsys_vcall_launch((void *)core_periph_subsys_mgr_get_instance());
    subsys_vcall_launch((void *)sd_card_subsys_mgr_get_instance());
    subsys_vcall_launch((void *)camera_hw_subsystem_mgr_get_instance());
    subsys_vcall_launch((void *)display_engine_subsys_mgr_get_instance());
    subsys_vcall_launch((void *)nor_flash_subsys_mgr_get_instance());
    subsys_vcall_launch((void *)spi_reg_subsys_mgr_get_instance());
    subsys_vcall_launch((void *)eeprom_subsys_mgr_get_instance());
    subsys_vcall_launch((void *)usb_hdc_subsystem_get_instance());
}

/* @k10d invoke_virtual_slot_two_on_seventeen_objects @ 0x10438dca
 * name: verified (AppMainBootMgr stage 2 init: 17 application subsystem managers)
 * unit: hardware
 * @end */
void app_main_boot_mgr_init_app_subsystems(AppMainBootMgr *self, uint32_t unused_flag)
{
    (void)self;
    (void)unused_flag;
#ifndef K10D_CUSTOM_LVGL_LUA
    subsys_vcall_init((void *)ui_screen_mgr_get_instance());
#endif
    subsys_vcall_init((void *)nv_settings_subsystem_get_instance());
    subsys_vcall_init((void *)camera_settings_mgr_get_instance());
    subsys_vcall_init((void *)rtc_clock_mgr_get_instance());
    subsys_vcall_init((void *)osd_blitter_get_sensor());
    subsys_vcall_init((void *)cpucom_channel_mgr_get_instance());
    subsys_vcall_init((void *)media_root_mgr_get_instance());
    subsys_vcall_init((void *)cpucom_mgr_get_instance());
    subsys_vcall_init((void *)cpucom_cam_ctrl_mgr_instance());
    subsys_vcall_init((void *)img_proc_subsys_mgr_get_instance());
    subsys_vcall_init((void *)img_pipeline_subsys_mgr_get_instance());
    subsys_vcall_init((void *)fw_update_mgr_get_instance());
#ifndef K10D_CUSTOM_LVGL_LUA
    subsys_vcall_init((void *)screen_mgr_holder_get_instance());
#endif
    subsys_vcall_init((void *)settings_disp_mgr_get_instance());
    subsys_vcall_init((void *)top_lcd_subsystem_get_instance());
    subsys_vcall_init((void *)service_ctrl_mgr_get_instance());
#ifndef K10D_CUSTOM_LVGL_LUA
    subsys_vcall_init((void *)factory_test_host_mgr_get_instance());
#endif
}

/* @k10d reset_sixteen_module_objects @ 0x10438f90
 * name: verified (AppMainBootMgr stage 2 start: 16 application subsystem managers; FwUpdateMgr started separately)
 * unit: hardware
 * @end */
void app_main_boot_mgr_start_app_subsystems(AppMainBootMgr *self, uint32_t unused_flag)
{
    (void)self;
    (void)unused_flag;
#ifndef K10D_CUSTOM_LVGL_LUA
    subsys_vcall_start((void *)ui_screen_mgr_get_instance());
#endif
    subsys_vcall_start((void *)nv_settings_subsystem_get_instance());
    subsys_vcall_start((void *)camera_settings_mgr_get_instance());
    subsys_vcall_start((void *)rtc_clock_mgr_get_instance());
    subsys_vcall_start((void *)osd_blitter_get_sensor());
    subsys_vcall_start((void *)cpucom_channel_mgr_get_instance());
    subsys_vcall_start((void *)media_root_mgr_get_instance());
    subsys_vcall_start((void *)cpucom_mgr_get_instance());
    subsys_vcall_start((void *)cpucom_cam_ctrl_mgr_instance());
    subsys_vcall_start((void *)img_proc_subsys_mgr_get_instance());
    subsys_vcall_start((void *)img_pipeline_subsys_mgr_get_instance());
#ifndef K10D_CUSTOM_LVGL_LUA
    subsys_vcall_start((void *)screen_mgr_holder_get_instance());
#endif
    subsys_vcall_start((void *)settings_disp_mgr_get_instance());
    subsys_vcall_start((void *)top_lcd_subsystem_get_instance());
    subsys_vcall_start((void *)service_ctrl_mgr_get_instance());
#ifndef K10D_CUSTOM_LVGL_LUA
    subsys_vcall_start((void *)factory_test_host_mgr_get_instance());
#endif
}

/* @k10d invoke_virtual_slot_on_sixteen_objects_1043913e @ 0x1043913e
 * name: verified (AppMainBootMgr stage 2 launch: 16 application subsystem managers)
 * unit: hardware
 * @end */
void app_main_boot_mgr_launch_app_subsystems(AppMainBootMgr *self)
{
    (void)self;
#ifndef K10D_CUSTOM_LVGL_LUA
    subsys_vcall_launch((void *)ui_screen_mgr_get_instance());
#endif
    subsys_vcall_launch((void *)nv_settings_subsystem_get_instance());
    subsys_vcall_launch((void *)camera_settings_mgr_get_instance());
    subsys_vcall_launch((void *)rtc_clock_mgr_get_instance());
    subsys_vcall_launch((void *)osd_blitter_get_sensor());
    subsys_vcall_launch((void *)cpucom_channel_mgr_get_instance());
    subsys_vcall_launch((void *)media_root_mgr_get_instance());
    subsys_vcall_launch((void *)cpucom_mgr_get_instance());
    subsys_vcall_launch((void *)cpucom_cam_ctrl_mgr_instance());
    subsys_vcall_launch((void *)img_proc_subsys_mgr_get_instance());
    subsys_vcall_launch((void *)img_pipeline_subsys_mgr_get_instance());
#ifdef K10D_CUSTOM_LVGL_LUA
    k10d_lua_lvgl_boot_ui();
#else
    subsys_vcall_launch((void *)screen_mgr_holder_get_instance());
#endif
    subsys_vcall_launch((void *)settings_disp_mgr_get_instance());
    subsys_vcall_launch((void *)top_lcd_subsystem_get_instance());
    subsys_vcall_launch((void *)service_ctrl_mgr_get_instance());
#ifndef K10D_CUSTOM_LVGL_LUA
    subsys_vcall_launch((void *)factory_test_host_mgr_get_instance());
#endif
}

/* @k10d invoke_virtual_slot_two_on_two_objects_104392ca @ 0x104392ca
 * name: verified (AppMainBootMgr stage 3 init: 2 event-context subsystem managers)
 * unit: hardware
 * @end */
void app_main_boot_mgr_init_event_subsystems(AppMainBootMgr *self, uint32_t unused_flag)
{
    (void)self;
    (void)unused_flag;
#ifndef K10D_CUSTOM_LVGL_LUA
    subsys_vcall_init((void *)mode_ctrl_subsys_mgr_get_instance());
    subsys_vcall_init((void *)event_ctx_subsys_mgr_get_instance());
#endif
}

/* @k10d invoke_virtual_slot_two_on_two_objects_1043930a @ 0x1043930a
 * name: verified (AppMainBootMgr stage 3 start: 2 event-context subsystem managers)
 * unit: hardware
 * @end */
void app_main_boot_mgr_start_event_subsystems(AppMainBootMgr *self, uint32_t unused_flag)
{
    (void)self;
    (void)unused_flag;
#ifndef K10D_CUSTOM_LVGL_LUA
    subsys_vcall_start((void *)mode_ctrl_subsys_mgr_get_instance());
    subsys_vcall_start((void *)event_ctx_subsys_mgr_get_instance());
#endif
}

/* @k10d invoke_virtual_slot_on_two_objects_1043934c @ 0x1043934c
 * name: verified (AppMainBootMgr stage 3 launch: 2 event-context subsystem managers)
 * unit: hardware
 * @end */
void app_main_boot_mgr_launch_event_subsystems(AppMainBootMgr *self)
{
    (void)self;
#ifndef K10D_CUSTOM_LVGL_LUA
    subsys_vcall_launch((void *)mode_ctrl_subsys_mgr_get_instance());
    subsys_vcall_launch((void *)event_ctx_subsys_mgr_get_instance());
#endif
}

/* @k10d cls_105a020c_new @ 0x10439388
 * name: verified (AppMainBootMgr ctor; SubsystemBase, vtable 0x105a020c)
 * unit: hardware
 * @end */
AppMainBootMgr *app_main_boot_mgr_new(AppMainBootMgr *self)
{
    if ((self != (AppMainBootMgr *)0) ||
        (self = (AppMainBootMgr *)heap_alloc((void *)sizeof(AppMainBootMgr)),
         self != (AppMainBootMgr *)0)) {
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(void *)0x105a020c/*ROM*/;
    }
    return self;
}

/* @k10d cls_105a020c_delete @ 0x104393bc
 * name: verified (AppMainBootMgr deleting dtor)
 * unit: hardware
 * @end */
void app_main_boot_mgr_delete(AppMainBootMgr *self, uint32_t flags)
{
    if (self != (AppMainBootMgr *)0) {
        self->vtable = (uint32_t)(void *)0x105a020c/*ROM*/;
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
