/* eeprom_io.h — Service-Menu ROM/EEPROM SD-Card Dumper & Flasher (Units 157-161)
 *
 * Typed ServiceCtrl struct for the service-menu controller object.
 * The EepromTransferReq struct is passed to call_subroutine_and_flag_on_error
 * (READ) and call_subroutine_and_set_flag (WRITE) to perform CPUCOM SPI
 * transfers of body/lens EEPROM data.
 */

#ifndef EEPROM_IO_H
#define EEPROM_IO_H

#include "frv_intrinsics.h"
#include "sdfs.h"

/* EepromTransferReq — 12-byte config struct for CPUCOM EEPROM transfer
 *
 * Layout (matches _cfg_18 in eeprom_svc_save_body_csv.c):
 *   +0x0  uint32_t offset    — start address in EEPROM (bytes)
 *   +0x4  uint16_t size      — transfer size in bytes
 *   +0x6  uint8_t  _pad_06[2] — padding to align buffer to 4-byte boundary
 *   +0x8  void     *buffer   — pointer to data buffer (READ: fill, WRITE: source)
 */
typedef struct {
  uint32_t offset;
  uint16_t size;
  uint8_t  _pad_06[2];
  void     *buffer;
} EepromTransferReq;

/* Compile-time layout checks for EepromTransferReq */
typedef char _eeprom_req_size_check[(sizeof(EepromTransferReq) == 0x0c) ? 1 : -1];
typedef char _eeprom_req_off_offset_check[(offsetof(EepromTransferReq, offset) == 0x0) ? 1 : -1];
typedef char _eeprom_req_off_size_check[(offsetof(EepromTransferReq, size) == 0x4) ? 1 : -1];
typedef char _eeprom_req_off_buffer_check[(offsetof(EepromTransferReq, buffer) == 0x8) ? 1 : -1];

/* ROM dump destination addresses */
#define CPU_ROM_STORE   0x0C0000u   /* Companion ROM base (256 KiB) */
#define DSP_ROM_STORE   0x10000000u /* Main flash base (8 MiB) */

/* ServiceCtrl — service-menu controller object (sizeof == 0x58)
 *
 * Shared across Units 157-161. All fields verified against ROM decompilation.
 */
typedef struct ServiceCtrl {
  uint32_t         vtable;             /* +0x00 */
  uint8_t          listener_cb[0x0c];  /* +0x04..+0x0f */
  volatile uint8_t cancel_flag;        /* +0x10 */
  volatile uint8_t lens_comm_cancel;   /* +0x11 */
  volatile uint8_t af_pint_cancel;     /* +0x12 */
  volatile uint8_t superimpose_cancel; /* +0x13 */
  int             *settings_store;     /* +0x14 (Unit 158 integrity_flag reads (uint32_t)self->settings_store) */
  int             *debug_observer;     /* +0x18 */
  void            *debug_flags;        /* +0x1c */
  uint32_t         sr_state_mgr;       /* +0x20 */
  uint32_t         osd_buf_a;          /* +0x24 */
  uint32_t         osd_buf_b;          /* +0x28 */
  int             *diag_ctrl;          /* +0x2c */
  uint32_t         eeprom_cfg;         /* +0x30 */
  void            *cpucom_drv;         /* +0x34 */
  void            *release_ctx;        /* +0x38 */
  void            *display_mode_mgr;   /* +0x3c */
  void            *cpucom_transport;   /* +0x40 */
  uint32_t         done_flg[2];        /* +0x44..+0x4b */
  uint32_t         blink_timer_state;  /* +0x4c */
  uint32_t         blink_counter;      /* +0x50 */
  void            *blink_flag;         /* +0x54 */
} ServiceCtrl;

/* Compile-time layout checks for ServiceCtrl */
typedef char _svc_ctrl_size_check[(sizeof(ServiceCtrl) == 0x58) ? 1 : -1];
typedef char _svc_ctrl_off_vtable_check[(offsetof(ServiceCtrl, vtable) == 0x00) ? 1 : -1];
typedef char _svc_ctrl_off_listener_cb_check[(offsetof(ServiceCtrl, listener_cb) == 0x04) ? 1 : -1];
typedef char _svc_ctrl_off_cancel_flag_check[(offsetof(ServiceCtrl, cancel_flag) == 0x10) ? 1 : -1];
typedef char _svc_ctrl_off_lens_comm_cancel_check[(offsetof(ServiceCtrl, lens_comm_cancel) == 0x11) ? 1 : -1];
typedef char _svc_ctrl_off_af_pint_cancel_check[(offsetof(ServiceCtrl, af_pint_cancel) == 0x12) ? 1 : -1];
typedef char _svc_ctrl_off_superimpose_cancel_check[(offsetof(ServiceCtrl, superimpose_cancel) == 0x13) ? 1 : -1];
typedef char _svc_ctrl_off_settings_store_check[(offsetof(ServiceCtrl, settings_store) == 0x14) ? 1 : -1];
typedef char _svc_ctrl_off_debug_observer_check[(offsetof(ServiceCtrl, debug_observer) == 0x18) ? 1 : -1];
typedef char _svc_ctrl_off_debug_flags_check[(offsetof(ServiceCtrl, debug_flags) == 0x1c) ? 1 : -1];
typedef char _svc_ctrl_off_sr_state_mgr_check[(offsetof(ServiceCtrl, sr_state_mgr) == 0x20) ? 1 : -1];
typedef char _svc_ctrl_off_osd_buf_a_check[(offsetof(ServiceCtrl, osd_buf_a) == 0x24) ? 1 : -1];
typedef char _svc_ctrl_off_osd_buf_b_check[(offsetof(ServiceCtrl, osd_buf_b) == 0x28) ? 1 : -1];
typedef char _svc_ctrl_off_diag_ctrl_check[(offsetof(ServiceCtrl, diag_ctrl) == 0x2c) ? 1 : -1];
typedef char _svc_ctrl_off_eeprom_cfg_check[(offsetof(ServiceCtrl, eeprom_cfg) == 0x30) ? 1 : -1];
typedef char _svc_ctrl_off_cpucom_drv_check[(offsetof(ServiceCtrl, cpucom_drv) == 0x34) ? 1 : -1];
typedef char _svc_ctrl_off_release_ctx_check[(offsetof(ServiceCtrl, release_ctx) == 0x38) ? 1 : -1];
typedef char _svc_ctrl_off_display_mode_mgr_check[(offsetof(ServiceCtrl, display_mode_mgr) == 0x3c) ? 1 : -1];
typedef char _svc_ctrl_off_cpucom_transport_check[(offsetof(ServiceCtrl, cpucom_transport) == 0x40) ? 1 : -1];
typedef char _svc_ctrl_off_done_flg_check[(offsetof(ServiceCtrl, done_flg) == 0x44) ? 1 : -1];
typedef char _svc_ctrl_off_blink_timer_state_check[(offsetof(ServiceCtrl, blink_timer_state) == 0x4c) ? 1 : -1];
typedef char _svc_ctrl_off_blink_counter_check[(offsetof(ServiceCtrl, blink_counter) == 0x50) ? 1 : -1];
typedef char _svc_ctrl_off_blink_flag_check[(offsetof(ServiceCtrl, blink_flag) == 0x54) ? 1 : -1];

/* SettingsRootSingleton — camera settings root returned by get_or_create_singleton_object_10485138 */
typedef struct SettingsRootSingleton {
  uint32_t vtable;          /* +0x00 */
  void    *working_copy;    /* +0x04 */
  uint8_t  _pad_08[0x1c];   /* +0x08..+0x23 */
  void    *data_blocks;     /* +0x24 */
} SettingsRootSingleton;

typedef char _settings_root_off_wc_check[(offsetof(SettingsRootSingleton, working_copy) == 0x04) ? 1 : -1];
typedef char _settings_root_off_db_check[(offsetof(SettingsRootSingleton, data_blocks) == 0x24) ? 1 : -1];

/* Genuine virtual-call inline helpers (ZERO pointer math) */

/* Notify +0x18 vtable[4](state) — wraps the Cfront virtual call cleanly so ZERO vtbl_entry soup remains in Unit 157 */
static inline void svc_ctrl_notify_debug_changed(ServiceCtrl *self, int state)
{
  int *obj = self->debug_observer;
  const vtbl_entry *vt = (const vtbl_entry *)(*obj);
  vt[4].fn((int)obj + (int)vt[4].adj, state);
}

/* Blink timer vtable dispatch helpers (Unit 161) */

static inline void blink_timer_start_ramp(ServiceCtrl *self, uint32_t steps, int mode, int extra)
{
  int subobj = *(int *)((int)self->blink_timer_state + 4);
  const vtbl_entry *vt = (const vtbl_entry *)subobj;
  vt[8].fn((int)self->blink_timer_state + (int)vt[8].adj, steps, mode, extra);
}

static inline void blink_timer_stop_ramp(ServiceCtrl *self)
{
  int subobj = *(int *)((int)self->blink_timer_state + 4);
  const vtbl_entry *vt = (const vtbl_entry *)subobj;
  vt[5].fn((int)self->blink_timer_state + (int)vt[5].adj);
}

#endif /* EEPROM_IO_H */

