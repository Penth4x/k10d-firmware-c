#ifndef K10D_CAMERA_HW_SUBSYSTEM_MGR_H
#define K10D_CAMERA_HW_SUBSYSTEM_MGR_H

#include <stdint.h>
#include "irq_driver_base.h"

#define CAMERA_HW_DRIVER_COUNT 19U

/*
 * CameraHwSubsystemMgr (cls_1059d568, 0x50 bytes, SDRAM singleton 0x8001d098).
 * Derives from SubsystemBase (cls_1059e380) and owns 19 IrqSourceDriverBase
 * hardware driver instances registered under ServiceRegistry IDs 0xb8..0xca.
 */
typedef struct CameraHwSubsystemMgr {
    uint32_t     vtable;                          /* +0x00: ROM vtable (0x1059d568) */
    ServiceBase *drivers[CAMERA_HW_DRIVER_COUNT]; /* +0x04..+0x4f: 19 hardware drivers */
} CameraHwSubsystemMgr;
_Static_assert(sizeof(CameraHwSubsystemMgr) == 0x50, "CameraHwSubsystemMgr size");

CameraHwSubsystemMgr *camera_hw_subsystem_mgr_get_instance(void);
void camera_hw_subsystem_mgr_init_drivers(CameraHwSubsystemMgr *self);
uint32_t camera_hw_subsystem_mgr_start_drivers(CameraHwSubsystemMgr *self);
void camera_hw_subsystem_mgr_stop_drivers(CameraHwSubsystemMgr *self);
uint32_t camera_hw_subsystem_mgr_on_reset(CameraHwSubsystemMgr *self);
CameraHwSubsystemMgr *camera_hw_subsystem_mgr_new(CameraHwSubsystemMgr *self);
void camera_hw_subsystem_mgr_delete(CameraHwSubsystemMgr *self, uint32_t flags);

#endif /* K10D_CAMERA_HW_SUBSYSTEM_MGR_H */
