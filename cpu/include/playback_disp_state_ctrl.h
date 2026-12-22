/* ---------------------------------------------------------------------------
 * playback_disp_state_ctrl.h — PlaybackDispStateCtrl base class (cls_1059cbf0)
 *
 * Size: 0x90 bytes (120 functions: 22 methods/helpers + 98 default vtable stubs).
 * Multiple-inheritance base class for CaptureSequenceCtrl (cls_1059d1d8, 0xf8 B)
 * and display/capture pipeline controllers:
 *   +0x00 SubsystemBase  subsystem  (vtable 0x1059cbf0)
 *   +0x04 EventSinkBase  event_sink (vtable 0x1059cce0)
 *   +0x08 IrqSourceSlot  irq_slot   (vtable 0x1059cd00)
 *   +0x10 RtosTask       task       (vtable 0x1059cd28 at +0x20)
 *   +0x7c RtosEventFlag  main_flag
 *   +0x84 RtosEventFlag  sync_flag
 * --------------------------------------------------------------------------- */
#ifndef K10D_PLAYBACK_DISP_STATE_CTRL_H
#define K10D_PLAYBACK_DISP_STATE_CTRL_H

#include <stddef.h>
#include <stdint.h>
#include "object_base.h"
#include "irq_driver_base.h"
#include "rtos_task.h"
#include "rtos_event_flag.h"

typedef struct PlaybackSlotFlags {
    uint8_t  flags[5];      /* +0x00..+0x04: 5 state/enable bytes (ctor sets {0,0,0,1,0}) */
    uint8_t  _pad_0x05[3];
    uint32_t data;          /* +0x08: 32-bit state/context word */
} PlaybackSlotFlags;

_Static_assert(sizeof(PlaybackSlotFlags) == 0x0c, "PlaybackSlotFlags size");
_Static_assert(offsetof(PlaybackSlotFlags, flags) == 0x00, "PlaybackSlotFlags.flags");
_Static_assert(offsetof(PlaybackSlotFlags, data)  == 0x08, "PlaybackSlotFlags.data");

typedef struct PlaybackDispStateCtrl {
    SubsystemBase     subsystem;          /* +0x00..+0x03: primary vtable 0x1059cbf0 */
    EventSinkBase     event_sink;         /* +0x04..+0x07: secondary vtable 0x1059cce0 */
    IrqSourceSlot     irq_slot;           /* +0x08..+0x0f: secondary vtable 0x1059cd00 */
    RtosTask          task;               /* +0x10..+0x23: task vtable 0x1059cd28 at +0x20 */
    uint32_t          irq_dispatcher;     /* +0x24: IRQ dispatcher service pointer */
    uint32_t          field_0x28;         /* +0x28 */
    uint32_t          service_b8;         /* +0x2c: service_registry_lookup(0xb8) */
    uint32_t          exposure_param_src; /* +0x30: exposure/geometry param provider */
    uint32_t          field_0x34;         /* +0x34 */
    uint32_t          sensor_sync_ctx;    /* +0x38: sensor/CPUCOM sync context */
    uint32_t          spi_ctx;            /* +0x3c: SPI context (binds event_sink at +0x10) */
    uint32_t          field_0x40;         /* +0x40 */
    uint32_t          singleton_1051d40e; /* +0x44: get_or_init_singleton_object_1051d40e() */
    uint32_t          sysparam_store;     /* +0x48: get_sysparam_store_instance() */
    uint32_t          ccd_dma_drv;        /* +0x4c: service_registry_lookup(0xc1) */
    uint32_t          event_observer;     /* +0x50: observer notified with 0xd00001..0xd0000f */
    uint32_t          seq_ctx;            /* +0x54: sequence context returned by 0xd00002 */
    uint32_t          active_job;         /* +0x58: active job descriptor (+0x5d flag) */
    PlaybackSlotFlags slot_a;             /* +0x5c..+0x67 */
    PlaybackSlotFlags slot_b;             /* +0x68..+0x73 */
    uint32_t          pending_cmd;        /* +0x74: command posted by post_cmd (uninit in ctor) */
    uint8_t           suspend_flag;       /* +0x78: set by event 0x80002, cleared by 0x80001 */
    uint8_t           _pad_0x79[3];
    RtosEventFlag     main_flag;          /* +0x7c..+0x83: main task event flag */
    RtosEventFlag     sync_flag;          /* +0x84..+0x8b: sync event flag (bit 0) */
    uint8_t           is_active;          /* +0x8c: active sequence flag */
    uint8_t           run_requested;      /* +0x8d: run-request byte (set_run_request) */
    uint8_t           abort_flag;         /* +0x8e: abort flag (event 0x160001) */
    uint8_t           _pad_0x8f;
} PlaybackDispStateCtrl;

_Static_assert(sizeof(PlaybackDispStateCtrl) == 0x90, "PlaybackDispStateCtrl size");
_Static_assert(offsetof(PlaybackDispStateCtrl, subsystem)          == 0x00, "subsystem");
_Static_assert(offsetof(PlaybackDispStateCtrl, event_sink)         == 0x04, "event_sink");
_Static_assert(offsetof(PlaybackDispStateCtrl, irq_slot)           == 0x08, "irq_slot");
_Static_assert(offsetof(PlaybackDispStateCtrl, task)               == 0x10, "task");
_Static_assert(offsetof(PlaybackDispStateCtrl, irq_dispatcher)     == 0x24, "irq_dispatcher");
_Static_assert(offsetof(PlaybackDispStateCtrl, service_b8)         == 0x2c, "service_b8");
_Static_assert(offsetof(PlaybackDispStateCtrl, exposure_param_src) == 0x30, "exposure_param_src");
_Static_assert(offsetof(PlaybackDispStateCtrl, sensor_sync_ctx)    == 0x38, "sensor_sync_ctx");
_Static_assert(offsetof(PlaybackDispStateCtrl, spi_ctx)            == 0x3c, "spi_ctx");
_Static_assert(offsetof(PlaybackDispStateCtrl, ccd_dma_drv)        == 0x4c, "ccd_dma_drv");
_Static_assert(offsetof(PlaybackDispStateCtrl, event_observer)     == 0x50, "event_observer");
_Static_assert(offsetof(PlaybackDispStateCtrl, active_job)         == 0x58, "active_job");
_Static_assert(offsetof(PlaybackDispStateCtrl, slot_a)             == 0x5c, "slot_a");
_Static_assert(offsetof(PlaybackDispStateCtrl, slot_b)             == 0x68, "slot_b");
_Static_assert(offsetof(PlaybackDispStateCtrl, pending_cmd)        == 0x74, "pending_cmd");
_Static_assert(offsetof(PlaybackDispStateCtrl, suspend_flag)       == 0x78, "suspend_flag");
_Static_assert(offsetof(PlaybackDispStateCtrl, main_flag)          == 0x7c, "main_flag");
_Static_assert(offsetof(PlaybackDispStateCtrl, sync_flag)          == 0x84, "sync_flag");
_Static_assert(offsetof(PlaybackDispStateCtrl, is_active)          == 0x8c, "is_active");
_Static_assert(offsetof(PlaybackDispStateCtrl, run_requested)      == 0x8d, "run_requested");
_Static_assert(offsetof(PlaybackDispStateCtrl, abort_flag)         == 0x8e, "abort_flag");

/* Core PlaybackDispStateCtrl methods */
PlaybackDispStateCtrl *playback_disp_state_ctrl_new(PlaybackDispStateCtrl *self);
void     playback_disp_state_ctrl_delete(PlaybackDispStateCtrl *self, uint32_t flags);
uint32_t playback_disp_state_ctrl_init(PlaybackDispStateCtrl *self);
uint32_t playback_disp_state_ctrl_is_ready(void);
void     playback_disp_state_ctrl_unregister_irqs(PlaybackDispStateCtrl *self);
uint32_t playback_disp_state_ctrl_dispatch_irq(PlaybackDispStateCtrl *self, uint32_t irq_id);
uint32_t playback_disp_state_ctrl_vslot_ret1_1041b00c(void);
uint32_t playback_disp_state_ctrl_handle_event(PlaybackDispStateCtrl *self, int32_t event_id, int32_t arg);
void     playback_disp_state_ctrl_set_observer(PlaybackDispStateCtrl *self, uint32_t observer);
void     playback_disp_state_ctrl_task_loop(PlaybackDispStateCtrl *self);
uint32_t playback_disp_state_ctrl_set_run_request(PlaybackDispStateCtrl *self, uint8_t run);
void     playback_disp_state_ctrl_signal_reset(PlaybackDispStateCtrl *self);
void     playback_disp_state_ctrl_post_cmd(PlaybackDispStateCtrl *self, uint32_t cmd);
void     playback_disp_state_ctrl_read_exposure_params(PlaybackDispStateCtrl *self, uint16_t *out_params);
uint32_t playback_disp_state_ctrl_run_sequence(PlaybackDispStateCtrl *self);
uint32_t playback_disp_state_ctrl_wait_sync(PlaybackDispStateCtrl *self);
void     playback_disp_state_ctrl_signal_sync(PlaybackDispStateCtrl *self);
void     playback_disp_state_ctrl_clear_sync(PlaybackDispStateCtrl *self);

/* Utility & companion interface destructors in playback_disp_state_ctrl.c */
uint32_t playback_disp_align16(uint32_t unused, int32_t value);
void     playback_disp_irq_driver_base_delete(IrqSourceDriverBase *self, uint32_t flags);
void     playback_disp_iface_cf38_delete(void *self, uint32_t flags);
void     playback_disp_iface_cf48_delete(uint32_t *self, uint32_t flags);

/* Default vtable stubs (referenced from rodata_fnptrs.asm) */
uint32_t playback_disp_vslot_noop_1041b460(uint32_t self_raw);
uint32_t playback_disp_vslot_noop_1041b462(uint32_t self_raw);
uint32_t playback_disp_vslot_ret0_1041b464(void);
uint32_t playback_disp_vslot_noop_1041b468(uint32_t self_raw);
uint32_t playback_disp_vslot_ret1_1041b46a(void);
uint32_t playback_disp_vslot_noop_1041b46e(uint32_t self_raw);
uint32_t playback_disp_vslot_noop_1041b5ca(uint32_t self_raw);
uint32_t playback_disp_vslot_noop_1041b726(uint32_t self_raw);
uint32_t playback_disp_vslot_noop_1041b728(uint32_t self_raw);
uint32_t playback_disp_vslot_noop_1041b72a(uint32_t self_raw);
uint32_t playback_disp_vslot_noop_1041b72c(uint32_t self_raw);
uint32_t playback_disp_vslot_noop_1041b72e(uint32_t self_raw);
uint32_t playback_disp_vslot_noop_1041b730(uint32_t self_raw);
uint32_t playback_disp_vslot_noop_1041b786(uint32_t self_raw);
uint32_t playback_disp_vslot_noop_1041b788(uint32_t self_raw);
uint32_t playback_disp_vslot_noop_1041b78a(uint32_t self_raw);
uint32_t playback_disp_vslot_noop_1041b78c(uint32_t self_raw);
uint32_t playback_disp_vslot_noop_1041b78e(uint32_t self_raw);
uint32_t playback_disp_vslot_ret0_1041b830(void);
uint32_t playback_disp_vslot_ret0_1041b834(void);
uint32_t playback_disp_vslot_ret0_1041b838(void);
uint32_t playback_disp_vslot_ret0_1041b83c(void);
uint32_t playback_disp_vslot_ret0_1041b840(void);
uint32_t playback_disp_vslot_ret1_1041b844(void);
uint32_t playback_disp_vslot_ret1_1041b848(void);
uint32_t playback_disp_vslot_ret1_1041b84c(void);
uint32_t playback_disp_vslot_ret1_1041b850(void);
uint32_t playback_disp_vslot_ret2_1041b854(void);
uint32_t playback_disp_vslot_ret0_1041b858(void);
uint32_t playback_disp_vslot_ret0_1041b85c(void);
uint32_t playback_disp_vslot_ret0_1041b860(void);
uint32_t playback_disp_vslot_ret0_1041b864(void);
uint32_t playback_disp_vslot_ret0_1041b868(void);
uint32_t playback_disp_vslot_ret0_1041b86c(void);
uint32_t playback_disp_vslot_ret0_1041b870(void);
uint32_t playback_disp_vslot_ret0_1041b874(void);
uint32_t playback_disp_vslot_ret0_1041b878(void);
uint32_t playback_disp_vslot_ret0_1041b87c(void);
uint32_t playback_disp_vslot_ret1_1041b880(void);
uint32_t playback_disp_vslot_ret0_1041b884(void);
uint32_t playback_disp_vslot_ret0_1041b888(void);
uint32_t playback_disp_vslot_ret0_1041b88c(void);
uint32_t playback_disp_vslot_ret0_1041b890(void);
uint32_t playback_disp_vslot_ret0_1041b894(void);
uint32_t playback_disp_vslot_ret0_1041b898(void);
uint32_t playback_disp_vslot_ret0_1041b89c(void);
uint32_t playback_disp_vslot_ret0_1041b8a0(void);
uint32_t playback_disp_vslot_ret0_1041b8a4(void);
uint32_t playback_disp_vslot_ret0_1041b8a8(void);
uint32_t playback_disp_vslot_ret0_1041b8ac(void);
uint32_t playback_disp_vslot_ret0_1041b8b0(void);
uint32_t playback_disp_vslot_ret0_1041b8b4(void);
uint32_t playback_disp_vslot_ret0_1041b8b8(void);
uint32_t playback_disp_vslot_ret0_1041b8bc(void);
uint32_t playback_disp_vslot_ret0_1041b8c0(void);
uint32_t playback_disp_vslot_ret0_1041b8c4(void);
uint32_t playback_disp_vslot_ret1_1041b8c8(void);
uint32_t playback_disp_vslot_ret0_1041b8cc(void);
uint32_t playback_disp_vslot_ret1_1041b8d0(void);
uint32_t playback_disp_vslot_ret0_1041b8d4(void);
uint32_t playback_disp_vslot_ret0_1041b8d8(void);
uint32_t playback_disp_vslot_ret1_1041b8dc(void);
uint32_t playback_disp_vslot_ret0_1041b8e0(void);
uint32_t playback_disp_vslot_ret0_1041b8e4(void);
uint32_t playback_disp_vslot_ret0_1041b8e8(void);
uint32_t playback_disp_vslot_ret0_1041b8ec(void);
uint32_t playback_disp_vslot_ret0_1041b8f0(void);
uint32_t playback_disp_vslot_ret0_1041b8f4(void);
uint32_t playback_disp_vslot_ret0_1041b8f8(void);
uint32_t playback_disp_vslot_ret0_1041b8fc(void);
uint32_t playback_disp_vslot_ret0_1041b900(void);
uint32_t playback_disp_vslot_ret0_1041b904(void);
uint32_t playback_disp_vslot_ret0_1041b908(void);
uint32_t playback_disp_vslot_ret0_1041b90c(void);
uint32_t playback_disp_vslot_ret0_1041b910(void);
uint32_t playback_disp_vslot_ret0_1041b914(void);
uint32_t playback_disp_vslot_ret0_1041b918(void);
uint32_t playback_disp_vslot_ret0_1041b91c(void);
uint32_t playback_disp_vslot_ret0_1041b920(void);
uint32_t playback_disp_vslot_ret0_1041b924(void);
uint32_t playback_disp_vslot_ret0_1041b928(void);
uint32_t playback_disp_vslot_ret0_1041b92c(void);
uint32_t playback_disp_vslot_ret0_1041b930(void);
uint32_t playback_disp_vslot_ret0_1041b934(void);
uint32_t playback_disp_vslot_ret0_1041b938(void);
uint32_t playback_disp_vslot_ret0_1041b93c(void);
uint32_t playback_disp_vslot_ret0_1041b940(void);
uint32_t playback_disp_vslot_ret0_1041b944(void);
uint32_t playback_disp_vslot_ret1_1041b948(void);
uint32_t playback_disp_vslot_ret0_1041b94c(void);
uint32_t playback_disp_vslot_ret0_1041b950(void);
uint32_t playback_disp_vslot_ret0_1041b954(void);
uint32_t playback_disp_vslot_ret0_1041b958(void);
uint32_t playback_disp_vslot_ret0_1041b95c(void);
uint32_t playback_disp_vslot_ret0_1041b960(void);
uint32_t playback_disp_vslot_ret1_1041b964(void);
uint32_t playback_disp_vslot_ret0_1041b968(void);
uint32_t playback_disp_vslot_ret0_1041b96c(void);

#endif /* K10D_PLAYBACK_DISP_STATE_CTRL_H */
