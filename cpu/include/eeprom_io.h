/* eeprom_io.h — Service-Menu ROM/EEPROM SD-Card Dumper & Flasher (Unit 158)
 *
 * Typed wrappers for the EEPROM transfer protocol used by the service menu.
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

/* Compile-time layout checks */
typedef char _eeprom_req_size_check[(sizeof(EepromTransferReq) == 0x0c) ? 1 : -1];
typedef char _eeprom_req_off_offset_check[(offsetof(EepromTransferReq, offset) == 0x0) ? 1 : -1];
typedef char _eeprom_req_off_size_check[(offsetof(EepromTransferReq, size) == 0x4) ? 1 : -1];
typedef char _eeprom_req_off_buffer_check[(offsetof(EepromTransferReq, buffer) == 0x8) ? 1 : -1];

/* ROM dump destination addresses */
#define CPU_ROM_STORE   0x0C0000u   /* Companion ROM base (256 KiB) */
#define DSP_ROM_STORE   0x10000000u /* Main flash base (8 MiB) */

/* Typed inline getters for service menu object fields */
static inline uint32_t svc_obj_get_integrity_flag(int obj)
{
  return *(uint32_t *)(obj + 0x14);
}

static inline int svc_obj_get_eeprom_cfg_ptr(int obj)
{
  return *(int *)(obj + 0x30);
}

static inline void *svc_obj_get_cpucom_drv(int obj)
{
  return *(void **)(obj + 0x34);
}

static inline void *svc_obj_get_listener_cb(int obj)
{
  return (void *)(obj + 4);
}

static inline uint8_t svc_obj_get_cancel_flag(int obj)
{
  return *(uint8_t *)(obj + 0x10);
}

static inline void *svc_obj_get_release_ctx(int obj)
{
  return *(void **)(obj + 0x38);
}

static inline void svc_obj_set_cancel_flag(int obj, uint8_t val)
{
  *(uint8_t *)(obj + 0x10) = val;
}

static inline uint32_t *svc_obj_get_done_flg(int obj)
{
  return (uint32_t *)(obj + 0x44);
}

/* ServiceCtrl service-menu diagnostics (Unit 160) — typed helpers for cancel flags + diag_ctrl */
static inline int *svc_obj_get_diag_ctrl(int svc)
{
  return *(int **)(svc + 0x2c);
}

static inline uint8_t svc_obj_get_lens_comm_cancel(int svc)
{
  return *(volatile uint8_t *)(svc + 0x11);
}

static inline void svc_obj_set_lens_comm_cancel(int svc, uint8_t v)
{
  *(volatile uint8_t *)(svc + 0x11) = v;
}

static inline uint8_t svc_obj_get_af_pint_cancel(int svc)
{
  return *(volatile uint8_t *)(svc + 0x12);
}

static inline void svc_obj_set_af_pint_cancel(int svc, uint8_t v)
{
  *(volatile uint8_t *)(svc + 0x12) = v;
}

static inline uint8_t svc_obj_get_superimpose_cancel(int svc)
{
  return *(volatile uint8_t *)(svc + 0x13);
}

static inline void svc_obj_set_superimpose_cancel(int svc, uint8_t v)
{
  *(volatile uint8_t *)(svc + 0x13) = v;
}

/* ServiceCtrl event manager (Unit 157) — typed helpers for settings_store, debug_flags, notify, blink timer */
static inline int *svc_ctrl_get_settings_store(int svc)
{
  return *(int **)(svc + 0x14);
}

static inline void *svc_ctrl_get_debug_flags(int svc)
{
  return *(void **)(svc + 0x1c);
}

/* Notify +0x18 vtable[4](state) — wraps the Cfront virtual call cleanly so ZERO vtbl_entry soup remains in Unit 157 */
static inline void svc_ctrl_notify_debug_changed(int self, int state)
{
  int *obj = *(int **)(self + 0x18);
  const vtbl_entry *vt = (const vtbl_entry *)(*obj);
  vt[4].fn((int)obj + (int)vt[4].adj, state);
}

static inline uint32_t *svc_ctrl_get_blink_timer_state(int svc)
{
  return (uint32_t *)(svc + 0x4c);
}

static inline uint32_t *svc_ctrl_get_blink_counter(int svc)
{
  return (uint32_t *)(svc + 0x50);
}

static inline uint32_t *svc_ctrl_get_blink_step(int svc)
{
  return (uint32_t *)(svc + 0x54);
}

static inline void *svc_ctrl_get_display_mode_mgr(int svc)
{
  return *(void **)(svc + 0x3c);
}

/* ServiceCtrl tail (Unit 161) typed helpers */

static inline int *svc_ctrl_get_diag_ctrl_obj(int svc)
{
  return (int *)(svc + 0x2c);
}

static inline void *svc_ctrl_get_cpucom_transport(int svc)
{
  return *(void **)(svc + 0x40);
}

static inline uint32_t *svc_ctrl_get_fw_status_ctx(int svc)
{
  return (uint32_t *)(svc + 0x30);
}

static inline uint32_t *svc_ctrl_get_osd_buf_a(int svc)
{
  return (uint32_t *)(svc + 0x24);
}

static inline uint32_t *svc_ctrl_get_osd_buf_b(int svc)
{
  return (uint32_t *)(svc + 0x28);
}

static inline int *svc_ctrl_get_sr_state_mgr(int svc)
{
  return (int *)(svc + 0x20);
}

/* Blink timer vtable dispatch helpers (Unit 161) */

static inline void blink_timer_start_ramp(int svc, uint32_t steps, int mode, int extra)
{
  int subobj = *(int *)(*(int *)svc_ctrl_get_blink_timer_state(svc) + 4);
  const vtbl_entry *vt = (const vtbl_entry *)subobj;
  vt[8].fn(*(int *)svc_ctrl_get_blink_timer_state(svc) + (int)vt[8].adj, steps, mode, extra);
}

static inline void blink_timer_stop_ramp(int svc)
{
  int subobj = *(int *)(*(int *)svc_ctrl_get_blink_timer_state(svc) + 4);
  const vtbl_entry *vt = (const vtbl_entry *)subobj;
  vt[5].fn(*(int *)svc_ctrl_get_blink_timer_state(svc) + (int)vt[5].adj);
}

#endif /* EEPROM_IO_H */
