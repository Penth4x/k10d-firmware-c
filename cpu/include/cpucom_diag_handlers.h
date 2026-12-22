/* ---------------------------------------------------------------------------
 * cpucom_diag_handlers.h — CPUCOM / SettingsDispatcher diagnostic command handlers
 * (Target #181 Phase B, 22 functions in cpu/src/hardware/io_control_driver.c)
 *
 * Four cls_1059e87c subclasses registered with SettingsDispatcher by
 * SettingsCtxMgr (settings_ctx_mgr_109.c):
 *   - CpucomOsdDiagHandler      (cls_1059ec78, 0x38 B, slot 9 — OSD/event handler methods)
 *   - CpucomCamDiagHandler      (cls_1059ed0c, 0x14 B, slot 0x13 — cam_ch 0x8a..0x8d/0xcb & release count)
 *   - CpucomDelegateDiagHandler (cls_1059ed94, 0x10 B, slots 4..5 — MediaRootMgr delegate)
 *   - CpucomSysInfoDiagHandler  (cls_1059eec4, 0x7c B, slots 0..1 — system/model/mode/status info)
 * --------------------------------------------------------------------------- */
#ifndef K10D_CPUCOM_DIAG_HANDLERS_H
#define K10D_CPUCOM_DIAG_HANDLERS_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"
#include "object_base.h"
#include "fat_geom_req.h"
#include "rtos_event_flag.h"
#include "settings_snapshot.h"
#include "cpucom_status_ctx.h"
#include "cpucom_status_channel.h"
#include "cpucom_camera_channel.h"
#include "cpucom_ctrl_channel.h"
#include "cpucom_batt_channel.h"
#include "cpucom_fwinfo_channel.h"

/* CpucomOsdDiagHandler (cls_1059ec78, 0x38 bytes; ctor @ 0x1042e116) */
typedef struct CpucomOsdDiagHandler {
    cls_1059e87c      base;        /* +0x00..+0x07: vtable 0x1059ec78 + cls_1059e87c */
    StateListenerBase listener;    /* +0x08..+0x0b: secondary vtable 0x1059ecb0 */
    void             *osd_blitter; /* +0x0c: OsdBlitter instance */
    void             *req_target;  /* +0x10: virtual slot[14] target */
    FatGeomReq        geom_req;    /* +0x14..+0x2b: 0x18-byte request struct */
    RtosEventFlag     event_flag;  /* +0x2c..+0x33: 8-byte RTOS event flag */
    CpucomStatusCtx  *status_ctx;  /* +0x34..+0x37: camera mode/status context */
} CpucomOsdDiagHandler;
_Static_assert(sizeof(CpucomOsdDiagHandler) == 0x38, "CpucomOsdDiagHandler size");
_Static_assert(offsetof(CpucomOsdDiagHandler, base)        == 0x00, "CpucomOsdDiagHandler.base");
_Static_assert(offsetof(CpucomOsdDiagHandler, listener)    == 0x08, "CpucomOsdDiagHandler.listener");
_Static_assert(offsetof(CpucomOsdDiagHandler, osd_blitter) == 0x0c, "CpucomOsdDiagHandler.osd_blitter");
_Static_assert(offsetof(CpucomOsdDiagHandler, req_target)  == 0x10, "CpucomOsdDiagHandler.req_target");
_Static_assert(offsetof(CpucomOsdDiagHandler, geom_req)    == 0x14, "CpucomOsdDiagHandler.geom_req");
_Static_assert(offsetof(CpucomOsdDiagHandler, event_flag)  == 0x2c, "CpucomOsdDiagHandler.event_flag");
_Static_assert(offsetof(CpucomOsdDiagHandler, status_ctx)  == 0x34, "CpucomOsdDiagHandler.status_ctx");

/* CpucomCamDiagHandler (cls_1059ed0c, 0x14 bytes; ctor @ 0x1042e352) */
typedef struct CpucomCamDiagHandler {
    cls_1059e87c         base;       /* +0x00..+0x07: vtable 0x1059ed0c + cls_1059e87c */
    CpucomStatusChannel *status_ch;  /* +0x08: from CpucomChannelMgr + 0x1c */
    CpucomCameraChannel *cam_ch;     /* +0x0c: from CpucomChannelMgr + 0x28 */
    CpucomStatusCtx     *status_ctx; /* +0x10: from CpucomChannelMgr + 0x08 */
} CpucomCamDiagHandler;
_Static_assert(sizeof(CpucomCamDiagHandler) == 0x14, "CpucomCamDiagHandler size");
_Static_assert(offsetof(CpucomCamDiagHandler, base)       == 0x00, "CpucomCamDiagHandler.base");
_Static_assert(offsetof(CpucomCamDiagHandler, status_ch)  == 0x08, "CpucomCamDiagHandler.status_ch");
_Static_assert(offsetof(CpucomCamDiagHandler, cam_ch)     == 0x0c, "CpucomCamDiagHandler.cam_ch");
_Static_assert(offsetof(CpucomCamDiagHandler, status_ctx) == 0x10, "CpucomCamDiagHandler.status_ctx");

/* CpucomDelegateDiagHandler (cls_1059ed94, 0x10 bytes; ctor @ 0x1042e612) */
typedef struct CpucomDelegateDiagHandler {
    cls_1059e87c     base;       /* +0x00..+0x07: vtable 0x1059ed94 + cls_1059e87c */
    void            *delegate;   /* +0x08: MediaRootMgr+0x10 delegate (vslot[3]) */
    CpucomStatusCtx *status_ctx; /* +0x0c: from CpucomChannelMgr + 0x08 */
} CpucomDelegateDiagHandler;
_Static_assert(sizeof(CpucomDelegateDiagHandler) == 0x10, "CpucomDelegateDiagHandler size");
_Static_assert(offsetof(CpucomDelegateDiagHandler, base)       == 0x00, "CpucomDelegateDiagHandler.base");
_Static_assert(offsetof(CpucomDelegateDiagHandler, delegate)   == 0x08, "CpucomDelegateDiagHandler.delegate");
_Static_assert(offsetof(CpucomDelegateDiagHandler, status_ctx) == 0x0c, "CpucomDelegateDiagHandler.status_ctx");

/* CpucomSysInfoDiagHandler (cls_1059eec4, 0x7c bytes; ctor @ 0x1042e74c) */
typedef struct CpucomSysInfoDiagHandler {
    cls_1059e87c         base;          /* +0x00..+0x07: vtable 0x1059eec4 + cls_1059e87c */
    uint32_t             word_block[16];/* +0x08..+0x47: 64-byte scratch block (init_64_byte_struct) */
    uint32_t             model_info;    /* +0x48..+0x4b: embedded CameraModelInfo (1B padded to 4B) */
    void                *exposure_ctx;  /* +0x4c: SettingsCtxMgr+0x14 */
    void                *obj_50;        /* +0x50: SettingsCtxMgr+0x18 */
    void                *obj_54;        /* +0x54: SettingsCtxMgr+0x1c */
    void                *mode_snap_ctx; /* +0x58: SettingsCtxMgr+0x30 */
    void                *obj_5c;        /* +0x5c: SettingsCtxMgr+0x10 */
    CpucomStatusChannel *status_ch;     /* +0x60: from CpucomChannelMgr + 0x1c */
    CpucomCtrlChannel   *ctrl_ch;       /* +0x64: from CpucomChannelMgr + 0x20 */
    CpucomStatusCtx     *status_ctx;    /* +0x68: from CpucomChannelMgr + 0x08 */
    CpucomBattChannel   *batt_ch;       /* +0x6c: from CpucomChannelMgr + 0x24 */
    CpucomFwInfoChannel *fwinfo_ch;     /* +0x70: from CpucomChannelMgr + 0x10 */
    RtosEventFlag        event_flag;    /* +0x74..+0x7b: 8-byte RTOS event flag */
} CpucomSysInfoDiagHandler;
_Static_assert(sizeof(CpucomSysInfoDiagHandler) == 0x7c, "CpucomSysInfoDiagHandler size");
_Static_assert(offsetof(CpucomSysInfoDiagHandler, base)          == 0x00, "CpucomSysInfoDiagHandler.base");
_Static_assert(offsetof(CpucomSysInfoDiagHandler, word_block)    == 0x08, "CpucomSysInfoDiagHandler.word_block");
_Static_assert(offsetof(CpucomSysInfoDiagHandler, model_info)    == 0x48, "CpucomSysInfoDiagHandler.model_info");
_Static_assert(offsetof(CpucomSysInfoDiagHandler, exposure_ctx)  == 0x4c, "CpucomSysInfoDiagHandler.exposure_ctx");
_Static_assert(offsetof(CpucomSysInfoDiagHandler, obj_50)        == 0x50, "CpucomSysInfoDiagHandler.obj_50");
_Static_assert(offsetof(CpucomSysInfoDiagHandler, obj_54)        == 0x54, "CpucomSysInfoDiagHandler.obj_54");
_Static_assert(offsetof(CpucomSysInfoDiagHandler, mode_snap_ctx) == 0x58, "CpucomSysInfoDiagHandler.mode_snap_ctx");
_Static_assert(offsetof(CpucomSysInfoDiagHandler, obj_5c)        == 0x5c, "CpucomSysInfoDiagHandler.obj_5c");
_Static_assert(offsetof(CpucomSysInfoDiagHandler, status_ch)     == 0x60, "CpucomSysInfoDiagHandler.status_ch");
_Static_assert(offsetof(CpucomSysInfoDiagHandler, ctrl_ch)       == 0x64, "CpucomSysInfoDiagHandler.ctrl_ch");
_Static_assert(offsetof(CpucomSysInfoDiagHandler, status_ctx)    == 0x68, "CpucomSysInfoDiagHandler.status_ctx");
_Static_assert(offsetof(CpucomSysInfoDiagHandler, batt_ch)       == 0x6c, "CpucomSysInfoDiagHandler.batt_ch");
_Static_assert(offsetof(CpucomSysInfoDiagHandler, fwinfo_ch)     == 0x70, "CpucomSysInfoDiagHandler.fwinfo_ch");
_Static_assert(offsetof(CpucomSysInfoDiagHandler, event_flag)    == 0x74, "CpucomSysInfoDiagHandler.event_flag");

/* CpucomOsdDiagHandler methods (0x1042e246..0x1042e26c) */
uint32_t cpucom_osd_diag_on_event(CpucomOsdDiagHandler *self, int event_id, const int *arg);
uint32_t cpucom_osd_diag_dispatch(CpucomOsdDiagHandler *self, uint32_t slot, SettingsSnapshot *snap);

/* CpucomCamDiagHandler methods (0x1042e352..0x1042e402) */
CpucomCamDiagHandler *cpucom_cam_diag_new(CpucomCamDiagHandler *self);
void     cpucom_cam_diag_delete(CpucomCamDiagHandler *self, uint32_t flags);
uint32_t cpucom_cam_diag_init(CpucomCamDiagHandler *self, uint32_t unused_arg);
uint32_t cpucom_cam_diag_start(CpucomCamDiagHandler *self, uint32_t unused_arg);
uint32_t cpucom_cam_diag_stop(CpucomCamDiagHandler *self);
uint32_t cpucom_cam_diag_dispatch(CpucomCamDiagHandler *self, uint32_t slot, SettingsSnapshot *snap);

/* CpucomDelegateDiagHandler methods (0x1042e612..0x1042e726) */
CpucomDelegateDiagHandler *cpucom_delegate_diag_new(CpucomDelegateDiagHandler *self);
void     cpucom_delegate_diag_delete(CpucomDelegateDiagHandler *self, uint32_t flags);
uint32_t cpucom_delegate_diag_init(CpucomDelegateDiagHandler *self, uint32_t unused_arg);
uint32_t cpucom_delegate_diag_start(CpucomDelegateDiagHandler *self, uint32_t unused_arg);
uint32_t cpucom_delegate_diag_stop(CpucomDelegateDiagHandler *self);
uint32_t cpucom_delegate_diag_dispatch_a(CpucomDelegateDiagHandler *self, uint32_t slot, uint32_t arg);
uint32_t cpucom_delegate_diag_dispatch_b(CpucomDelegateDiagHandler *self, uint32_t slot, uint32_t arg);
uint32_t cpucom_delegate_diag_invoke(CpucomDelegateDiagHandler *self, uint32_t arg1, uint32_t arg2);

/* CpucomSysInfoDiagHandler methods (0x1042e74c..0x1042e884) */
CpucomSysInfoDiagHandler *cpucom_sysinfo_diag_new(CpucomSysInfoDiagHandler *self);
void     cpucom_sysinfo_diag_delete(CpucomSysInfoDiagHandler *self, uint32_t flags);
uint32_t cpucom_sysinfo_diag_init(CpucomSysInfoDiagHandler *self, uint32_t unused_arg);
uint32_t cpucom_sysinfo_diag_start(CpucomSysInfoDiagHandler *self, uint32_t unused_arg);
uint32_t cpucom_sysinfo_diag_stop(CpucomSysInfoDiagHandler *self);
uint32_t cpucom_sysinfo_diag_dispatch(CpucomSysInfoDiagHandler *self, uint32_t slot, SettingsSnapshot *snap);

#endif /* K10D_CPUCOM_DIAG_HANDLERS_H */
