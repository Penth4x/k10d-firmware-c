#ifndef K10D_APP_MAIN_BOOT_MGR_H
#define K10D_APP_MAIN_BOOT_MGR_H

#include <stdint.h>

/*
 * AppMainBootMgr (cls_105a020c, 0x04 bytes, SDRAM singleton 0x8001ebe0).
 * Top-level root SubsystemBase orchestrator invoked by app_main_task1:
 *   vslot[2] (init_all):   init INTC/IRQ/ServiceRegistry + 8 HW + 17 App + 2 Event subsystems
 *   vslot[3] (start_all):  start 8 HW + 16 App + FwUpdate check + 2 Event subsystems
 *   vslot[4] (stop_noop):  no-op stub
 *   vslot[5] (launch_all): launch tasks on 8 HW + 16 App + 2 Event subsystems
 */
typedef struct AppMainBootMgr {
    uint32_t vtable; /* +0x00: ROM vtable (0x105a020c) */
} AppMainBootMgr;
_Static_assert(sizeof(AppMainBootMgr) == 0x4, "AppMainBootMgr size");

AppMainBootMgr *app_main_boot_mgr_get_instance(void);
uint32_t app_main_boot_mgr_init_all(AppMainBootMgr *self);
uint32_t app_main_boot_mgr_start_all(AppMainBootMgr *self);
uint32_t app_main_boot_mgr_stop_noop(uint32_t self);
void app_main_boot_mgr_launch_all(AppMainBootMgr *self);
void app_main_boot_mgr_init_hw_subsystems(AppMainBootMgr *self, uint32_t unused_flag);
void app_main_boot_mgr_start_hw_subsystems(AppMainBootMgr *self, uint32_t unused_flag);
void app_main_boot_mgr_launch_hw_subsystems(void);
void app_main_boot_mgr_init_app_subsystems(AppMainBootMgr *self, uint32_t unused_flag);
void app_main_boot_mgr_start_app_subsystems(AppMainBootMgr *self, uint32_t unused_flag);
void app_main_boot_mgr_launch_app_subsystems(AppMainBootMgr *self);
void app_main_boot_mgr_init_event_subsystems(AppMainBootMgr *self, uint32_t unused_flag);
void app_main_boot_mgr_start_event_subsystems(AppMainBootMgr *self, uint32_t unused_flag);
void app_main_boot_mgr_launch_event_subsystems(AppMainBootMgr *self);
AppMainBootMgr *app_main_boot_mgr_new(AppMainBootMgr *self);
void app_main_boot_mgr_delete(AppMainBootMgr *self, uint32_t flags);

#endif /* K10D_APP_MAIN_BOOT_MGR_H */
