/* ---------------------------------------------------------------------------
 * cpucom_channel_mgr.c — CpucomChannelMgr singleton (vtable 0x105a5da4, Unit 131)
 *
 * Methods (in ROM address order):
 *   cpucom_channel_mgr_get_instance     @ 0x1045d6a0
 *   cpucom_channel_mgr_init_channels    @ 0x1045d6d2
 *   cpucom_channel_mgr_start_channels   @ 0x1045d8fe
 *   cpucom_channel_mgr_release_channels @ 0x1045da28
 *   cpucom_channel_mgr_new              @ 0x1045dc68
 *   cpucom_channel_mgr_delete           @ 0x1045dcc6
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "cpucom_channel_mgr.h"

/* @k10d cpucom_channel_mgr_get_instance @ 0x1045d6a0
 * name: verified (ROM-verified: singleton getter for CpucomChannelMgr at 0x800482e0)
 * unit: 131_settings_manager
 * purpose:
 *   Lazily constructs the singleton CpucomChannelMgr at 0x800482e0 (guard _DAT_8004830c,
 *   atexit registration at 0x8000fe50) and returns its address.
 * @end */
uint32_t cpucom_channel_mgr_get_instance(void)
{
  if (_DAT_8004830c/*SDRAM*/ == 0) {
    _DAT_8004830c/*SDRAM*/ = 1;
    cpucom_channel_mgr_new((CpucomChannelMgr *)0x800482e0/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8000fe50/*SDRAM*/);
  }
  return 0x800482e0/*SDRAM*/;
}

/* @k10d cpucom_channel_mgr_init_channels @ 0x1045d6d2
 * name: verified (ROM-verified: vtable[2] allocates, constructs, and initializes all 10 CPUCOM channels)
 * unit: 131_settings_manager
 * purpose:
 *   Allocates and constructs all 10 managed CPUCOM channel objects (preserving exact stock
 *   allocation sizes) and invokes vtable[2](ch, 0) on each to register commands.
 * @end */
void cpucom_channel_mgr_init_channels(CpucomChannelMgr *self)
{
  void *ch;

  ch = heap_alloc((void *)0x48);
  self->svc_ch = (CpucomSvcChannel *)ch;
  if (ch != (void *)0x0) {
    cpucom_svc_channel_new((CpucomSvcChannel *)ch);
    cpucom_subch_init(ch);
  }

  ch = heap_alloc((void *)0x64);
  self->status_ctx = ch;
  if (ch != (void *)0x0) {
    cpucom_status_ctx_new((CpucomStatusCtx *)ch);
    cpucom_subch_init(ch);
  }

  ch = heap_alloc((void *)0x58);
  self->cmd03_ch = ch;
  if (ch != (void *)0x0) {
    cpucom_cmd03_channel_new((CpucomCmd03Channel *)ch);
    cpucom_subch_init(ch);
  }

  ch = heap_alloc((void *)0x48);
  self->fwinfo_ch = ch;
  if (ch != (void *)0x0) {
    cpucom_fwinfo_channel_new((CpucomFwInfoChannel *)ch);
    cpucom_subch_init(ch);
  }

  ch = heap_alloc((void *)0x4c);
  self->cmd02_ch = ch;
  if (ch != (void *)0x0) {
    cpucom_cmd02_channel_new((CpucomCmd02Channel *)ch);
    cpucom_subch_init(ch);
  }

  ch = heap_alloc((void *)0x58);
  self->disp_ch = (CpucomDispChannel *)ch;
  if (ch != (void *)0x0) {
    cpucom_disp_channel_new((CpucomDispChannel *)ch);
    cpucom_subch_init(ch);
  }

  ch = heap_alloc((void *)0x33c);
  self->status_ch = (CpucomStatusChannel *)ch;
  if (ch != (void *)0x0) {
    cpucom_status_channel_new((CpucomStatusChannel *)ch);
    cpucom_subch_init(ch);
  }

  ch = heap_alloc((void *)0xe4);
  self->ctrl_ch = ch;
  if (ch != (void *)0x0) {
    cpucom_ctrl_channel_new((CpucomCtrlChannel *)ch);
    cpucom_subch_init(ch);
  }

  ch = heap_alloc((void *)0x6c);
  self->batt_ch = (CpucomBattChannel *)ch;
  if (ch != (void *)0x0) {
    cpucom_batt_channel_new((CpucomBattChannel *)ch);
    cpucom_subch_init(ch);
  }

  ch = heap_alloc((void *)0x48);
  self->cam_ch = ch;
  if (ch != (void *)0x0) {
    cpucom_cam_channel_new((CpucomCameraChannel *)ch);
    cpucom_subch_init(ch);
  }
}

/* @k10d cpucom_channel_mgr_start_channels @ 0x1045d8fe
 * name: verified (ROM-verified: vtable[3] calls vtable[3](ch, 0) on each non-NULL managed channel)
 * unit: 131_settings_manager
 * purpose:
 *   Starts all 10 managed CPUCOM channels by calling vtable[3](ch, 0) on each non-NULL pointer.
 * @end */
void cpucom_channel_mgr_start_channels(CpucomChannelMgr *self)
{
  if (self->svc_ch != (CpucomSvcChannel *)0x0) {
    cpucom_subch_start(self->svc_ch);
  }
  if (self->status_ctx != (void *)0x0) {
    cpucom_subch_start(self->status_ctx);
  }
  if (self->cmd03_ch != (void *)0x0) {
    cpucom_subch_start(self->cmd03_ch);
  }
  if (self->fwinfo_ch != (void *)0x0) {
    cpucom_subch_start(self->fwinfo_ch);
  }
  if (self->cmd02_ch != (void *)0x0) {
    cpucom_subch_start(self->cmd02_ch);
  }
  if (self->disp_ch != (CpucomDispChannel *)0x0) {
    cpucom_subch_start(self->disp_ch);
  }
  if (self->status_ch != (CpucomStatusChannel *)0x0) {
    cpucom_subch_start(self->status_ch);
  }
  if (self->ctrl_ch != (void *)0x0) {
    cpucom_subch_start(self->ctrl_ch);
  }
  if (self->batt_ch != (CpucomBattChannel *)0x0) {
    cpucom_subch_start(self->batt_ch);
  }
  if (self->cam_ch != (void *)0x0) {
    cpucom_subch_start(self->cam_ch);
  }
}

/* @k10d cpucom_channel_mgr_release_channels @ 0x1045da28
 * name: verified (ROM-verified: vtable[4] stops and deleting-destructs all 10 CPUCOM channels)
 * unit: 131_settings_manager
 * purpose:
 *   Stops (vtable[4]) and deletes (vtable[1](ch+adj, 3)) each non-NULL managed CPUCOM channel
 *   and zeroes all 10 channel pointers.
 * @end */
void cpucom_channel_mgr_release_channels(CpucomChannelMgr *self)
{
  if (self->svc_ch != (CpucomSvcChannel *)0x0) {
    cpucom_subch_stop_and_delete(self->svc_ch);
  }
  self->svc_ch = (CpucomSvcChannel *)0x0;

  if (self->status_ctx != (void *)0x0) {
    cpucom_subch_stop_and_delete(self->status_ctx);
  }
  self->status_ctx = (void *)0x0;

  if (self->cmd03_ch != (void *)0x0) {
    cpucom_subch_stop_and_delete(self->cmd03_ch);
  }
  self->cmd03_ch = (void *)0x0;

  if (self->fwinfo_ch != (void *)0x0) {
    cpucom_subch_stop_and_delete(self->fwinfo_ch);
  }
  self->fwinfo_ch = (void *)0x0;

  if (self->cmd02_ch != (void *)0x0) {
    cpucom_subch_stop_and_delete(self->cmd02_ch);
  }
  self->cmd02_ch = (void *)0x0;

  if (self->disp_ch != (CpucomDispChannel *)0x0) {
    cpucom_subch_stop_and_delete(self->disp_ch);
  }
  self->disp_ch = (CpucomDispChannel *)0x0;

  if (self->status_ch != (CpucomStatusChannel *)0x0) {
    cpucom_subch_stop_and_delete(self->status_ch);
  }
  self->status_ch = (CpucomStatusChannel *)0x0;

  if (self->ctrl_ch != (void *)0x0) {
    cpucom_subch_stop_and_delete(self->ctrl_ch);
  }
  self->ctrl_ch = (void *)0x0;

  if (self->batt_ch != (CpucomBattChannel *)0x0) {
    cpucom_subch_stop_and_delete(self->batt_ch);
  }
  self->batt_ch = (CpucomBattChannel *)0x0;

  if (self->cam_ch != (void *)0x0) {
    cpucom_subch_stop_and_delete(self->cam_ch);
  }
  self->cam_ch = (void *)0x0;
}

/* @k10d cpucom_channel_mgr_new @ 0x1045dc68
 * name: verified (ROM-verified: CpucomChannelMgr constructor, 0x2c bytes, vtable 0x105a5da4)
 * unit: 131_settings_manager
 * purpose:
 *   Constructs a CpucomChannelMgr (heap-allocating 0x2c bytes if NULL), sets vtable
 *   0x105a5da4, and zeroes all 10 managed channel pointers.
 * @end */
CpucomChannelMgr *cpucom_channel_mgr_new(CpucomChannelMgr *self)
{
  if ((self != (CpucomChannelMgr *)0x0) ||
      (self = (CpucomChannelMgr *)heap_alloc((void *)0x2c), self != (CpucomChannelMgr *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
    self->vtable = (uintptr_t)&DAT_105a5da4/*ROM*/;
    self->svc_ch = (CpucomSvcChannel *)0x0;
    self->status_ctx = (void *)0x0;
    self->cmd03_ch = (void *)0x0;
    self->fwinfo_ch = (void *)0x0;
    self->cmd02_ch = (void *)0x0;
    self->disp_ch = (CpucomDispChannel *)0x0;
    self->status_ch = (CpucomStatusChannel *)0x0;
    self->ctrl_ch = (void *)0x0;
    self->batt_ch = (CpucomBattChannel *)0x0;
    self->cam_ch = (void *)0x0;
  }
  return self;
}

/* @k10d cpucom_channel_mgr_delete @ 0x1045dcc6
 * name: verified (ROM-verified: CpucomChannelMgr deleting destructor, vtable 0x105a5da4)
 * unit: 131_settings_manager
 * purpose:
 *   Restores vtable 0x105a5da4, releases all 10 managed CPUCOM channels, tears down
 *   the base object, and frees memory when (flags & 1) is set.
 * @end */
void cpucom_channel_mgr_delete(CpucomChannelMgr *self, uint flags)
{
  if (self != (CpucomChannelMgr *)0x0) {
    self->vtable = (uintptr_t)&DAT_105a5da4/*ROM*/;
    cpucom_channel_mgr_release_channels(self);
    object_base_delete((ObjectBase *)(void *)((void *)&self->vtable), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}
