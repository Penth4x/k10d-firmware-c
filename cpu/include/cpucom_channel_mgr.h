/* ---------------------------------------------------------------------------
 * cpucom_channel_mgr.h — CpucomChannelMgr singleton (vtable 0x105a5da4, Unit 131)
 *
 * Singleton at 0x800482e0 (guard _DAT_8004830c, atexit 0x8000fe50) that owns
 * and manages lifecycle (init / start / release) of all 10 CPUCOM SPI channels,
 * including CpucomSvcChannel (+0x04), CpucomDispChannel (+0x18), and
 * CpucomStatusChannel (+0x1c).
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_CHANNEL_MGR_H
#define CPUCOM_CHANNEL_MGR_H

#include <stdint.h>
#include <stddef.h>
#include "frv_intrinsics.h"
#include "cpucom_svc_channel.h"
#include "cpucom_status_ctx.h"
#include "cpucom_cmd02_channel.h"
#include "cpucom_cmd03_channel.h"
#include "cpucom_fwinfo_channel.h"
#include "cpucom_ctrl_channel.h"
#include "cpucom_disp_channel.h"
#include "cpucom_status_channel.h"
#include "cpucom_batt_channel.h"
#include "cpucom_camera_channel.h"

#define CPUCOM_CHANNEL_COUNT 10

typedef struct CpucomChannelMgr {
  uint32_t           vtable;     /* +0x00: &DAT_105a5da4 */
  CpucomSvcChannel  *svc_ch;     /* +0x04: cls_105a7320 (alloc 0x48) */
  CpucomStatusCtx   *status_ctx; /* +0x08: CpucomStatusCtx (alloc 0x64) */
  CpucomCmd03Channel *cmd03_ch;  /* +0x0c: CpucomCmd03Channel (alloc 0x58) */
  CpucomFwInfoChannel *fwinfo_ch; /* +0x10: CpucomFwInfoChannel (alloc 0x48) */
  CpucomCmd02Channel *cmd02_ch;  /* +0x14: CpucomCmd02Channel (alloc 0x4c) */
  CpucomDispChannel *disp_ch;    /* +0x18: cls_105a7a9c (alloc 0x58) */
  CpucomStatusChannel *status_ch; /* +0x1c: cls_105a6a14 (alloc 0x33c) */
  CpucomCtrlChannel *ctrl_ch;    /* +0x20: CpucomCtrlChannel (alloc 0xe4) */
  CpucomBattChannel *batt_ch;    /* +0x24: cls_105a5cb4 (alloc 0x6c) */
  CpucomCameraChannel *cam_ch;   /* +0x28: CpucomCameraChannel (alloc 0x48) */
} CpucomChannelMgr;

_Static_assert(sizeof(CpucomChannelMgr) == 0x2c, "CpucomChannelMgr sizeof");
_Static_assert(offsetof(CpucomChannelMgr, vtable) == 0x00, "vtable offset");
_Static_assert(offsetof(CpucomChannelMgr, svc_ch) == 0x04, "svc_ch offset");
_Static_assert(offsetof(CpucomChannelMgr, disp_ch) == 0x18, "disp_ch offset");
_Static_assert(offsetof(CpucomChannelMgr, status_ch) == 0x1c, "status_ch offset");
_Static_assert(offsetof(CpucomChannelMgr, cam_ch) == 0x28, "ch_28 offset");

/* Genuine virtual-call inline helpers for managed CPUCOM sub-channels */
static inline void cpucom_subch_init(void *ch)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)ch;
  vt[2].fn((uint8_t *)ch + vt[2].adj, 0);
}

static inline void cpucom_subch_start(void *ch)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)ch;
  vt[3].fn((uint8_t *)ch + vt[3].adj, 0);
}

static inline void cpucom_subch_stop_and_delete(void *ch)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)ch;
  vt[4].fn((uint8_t *)ch + vt[4].adj);
  vt = *(const vtbl_entry *const *)ch;
  vt[1].fn((uint8_t *)ch + *(const short *)((const uint8_t *)vt + 8), 3);
}

/* Methods (in ROM address order) */
uint32_t          cpucom_channel_mgr_get_instance(void);
void              cpucom_channel_mgr_init_channels(CpucomChannelMgr *self);
void              cpucom_channel_mgr_start_channels(CpucomChannelMgr *self);
void              cpucom_channel_mgr_release_channels(CpucomChannelMgr *self);
CpucomChannelMgr *cpucom_channel_mgr_new(CpucomChannelMgr *self);
void              cpucom_channel_mgr_delete(CpucomChannelMgr *self, uint flags);

#endif /* CPUCOM_CHANNEL_MGR_H */
