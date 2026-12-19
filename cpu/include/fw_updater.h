/* ---------------------------------------------------------------------------
 * fw_updater.h — FwUpdater class (vtable 0x105a8040, 0x294 bytes, 18 methods)
 *
 * K10D firmware update controller (user FWDC162*.BIN + factory KB421*.BIN).
 * Loads firmware files from SD, verifies headers/versions, and invokes flashers.
 * --------------------------------------------------------------------------- */
#ifndef FW_UPDATER_H
#define FW_UPDATER_H

#include "frv_intrinsics.h"
#include "cpucom_ring.h"
#include "fw_version.h"
#include "sdfs.h"
#include <stddef.h>

/* ---------------------------------------------------------------------------
 * Named constants for the firmware update subsystem
 * --------------------------------------------------------------------------- */

#define FW_XOR_KEY                0xb4  /* XOR key for KB file name obfuscation */
#define FW_SECTION_MAIN           0     /* Main CPU firmware section            */
#define FW_SECTION_COMPANION      1     /* Companion MCU firmware section       */
#define FW_COMPANION_MAX_RETRIES  3     /* Max retries for companion update     */
#define RAMFLASH_TARGET_MAIN      0     /* ramflash: target main CPU only       */
#define RAMFLASH_TARGET_COMPANION 1     /* ramflash: target companion MCU only  */
#define RAMFLASH_TARGET_BOTH      2     /* ramflash: target main + companion    */
#define RAMFLASH_MODE_USER        0     /* ramflash: user-mode update           */
#define RAMFLASH_MODE_FACTORY     1     /* ramflash: factory-mode update        */

/* ---------------------------------------------------------------------------
 * FwUpdater — cls_105a8040, 0x294 bytes, vtable 0x105a8040
 * --------------------------------------------------------------------------- */

typedef struct FwUpdater {
  /* --- Parent cls_1059e4e0 (vtable + inherited fields) --- */
  uint32_t   vtable;                /* +0x000: -> 0x105a8040                      */
  uint8_t    cpucom_rx_buf[256];    /* +0x004..+0x103: CPUCOM RX buffer           */
  uint8_t    cpucom_tx_buf[256];    /* +0x104..+0x203: CPUCOM TX buffer           */

  /* --- FwUpdater-specific fields --- */
  uint8_t    model_info;            /* +0x204: Model info object                  */
  FwVersion  fw_version;            /* +0x205..+0x20c: firmware version bytes     */
  uint8_t    _pad_20d[3];           /* +0x20d..+0x20f: padding                    */
  CpucomRing cpucom_rx_ring;        /* +0x210..+0x233: CPUCOM 'A' record ring     */

  void      *mode_flag_obj;         /* +0x234: tested by fwupdater_is_factory_mode*/
  void      *notify_obj;            /* +0x238: passed to set_flag_with_notify()   */
  uint32_t   table_0x8a_val;        /* +0x23c: SRAM config entry 0x8a             */
  void      *cpucom_ctx;            /* +0x240: companion MCU SPI channel context  */
  void      *release_obj;           /* +0x244: passed to release/drain helpers    */
  void      *sd_fs_obj;             /* +0x248: SD filesystem object               */
  uint32_t   sensor_field;          /* +0x24c: from get_sensor_singleton()+4      */
  uint16_t   reserved_250;          /* +0x250                                     */
  uint16_t   reserved_252;          /* +0x252                                     */
  uint32_t   model_id;              /* +0x254: model ID or kb_model_override      */
  uint16_t   current_fw_version_hi; /* +0x258                                     */
  uint16_t   current_fw_version_lo; /* +0x25a                                     */
  uint32_t   kb_model_override;     /* +0x25c: from C:\KBCHG.BIN                  */
  uint16_t   block_count;           /* +0x260                                     */
  uint16_t   reserved_262;          /* +0x262                                     */

  uint8_t    kb_main_path[16];        /* +0x264..+0x273: C:\KB421.BIN  */
  uint8_t    kb_companion_c_path[16]; /* +0x274..+0x283: C:\KB421C.BIN */
  uint8_t    kb_both_path[16];        /* +0x284..+0x293: C:\KB421B.BIN */
} FwUpdater;

typedef char _fwupdater_size_check[(sizeof(FwUpdater) == 0x294) ? 1 : -1];
typedef char _fwupdater_off_vtable_check[(offsetof(FwUpdater, vtable) == 0x000) ? 1 : -1];
typedef char _fwupdater_off_rxbuf_check[(offsetof(FwUpdater, cpucom_rx_buf) == 0x004) ? 1 : -1];
typedef char _fwupdater_off_txbuf_check[(offsetof(FwUpdater, cpucom_tx_buf) == 0x104) ? 1 : -1];
typedef char _fwupdater_off_modelinfo_check[(offsetof(FwUpdater, model_info) == 0x204) ? 1 : -1];
typedef char _fwupdater_off_fwver_check[(offsetof(FwUpdater, fw_version) == 0x205) ? 1 : -1];
typedef char _fwupdater_off_pad20d_check[(offsetof(FwUpdater, _pad_20d) == 0x20d) ? 1 : -1];
typedef char _fwupdater_off_ring_check[(offsetof(FwUpdater, cpucom_rx_ring) == 0x210) ? 1 : -1];
typedef char _fwupdater_off_modeflag_check[(offsetof(FwUpdater, mode_flag_obj) == 0x234) ? 1 : -1];
typedef char _fwupdater_off_notify_check[(offsetof(FwUpdater, notify_obj) == 0x238) ? 1 : -1];
typedef char _fwupdater_off_table8a_check[(offsetof(FwUpdater, table_0x8a_val) == 0x23c) ? 1 : -1];
typedef char _fwupdater_off_cpucomctx_check[(offsetof(FwUpdater, cpucom_ctx) == 0x240) ? 1 : -1];
typedef char _fwupdater_off_release_check[(offsetof(FwUpdater, release_obj) == 0x244) ? 1 : -1];
typedef char _fwupdater_off_sdcheck[(offsetof(FwUpdater, sd_fs_obj) == 0x248) ? 1 : -1];
typedef char _fwupdater_off_sensor_check[(offsetof(FwUpdater, sensor_field) == 0x24c) ? 1 : -1];
typedef char _fwupdater_off_250_check[(offsetof(FwUpdater, reserved_250) == 0x250) ? 1 : -1];
typedef char _fwupdater_off_252_check[(offsetof(FwUpdater, reserved_252) == 0x252) ? 1 : -1];
typedef char _fwupdater_off_modelid_check[(offsetof(FwUpdater, model_id) == 0x254) ? 1 : -1];
typedef char _fwupdater_off_fwhi_check[(offsetof(FwUpdater, current_fw_version_hi) == 0x258) ? 1 : -1];
typedef char _fwupdater_off_fwlo_check[(offsetof(FwUpdater, current_fw_version_lo) == 0x25a) ? 1 : -1];
typedef char _fwupdater_off_kbmodel_check[(offsetof(FwUpdater, kb_model_override) == 0x25c) ? 1 : -1];
typedef char _fwupdater_off_blockcount_check[(offsetof(FwUpdater, block_count) == 0x260) ? 1 : -1];
typedef char _fwupdater_off_262_check[(offsetof(FwUpdater, reserved_262) == 0x262) ? 1 : -1];
typedef char _fwupdater_off_kbmain_check[(offsetof(FwUpdater, kb_main_path) == 0x264) ? 1 : -1];
typedef char _fwupdater_off_kbcompc_check[(offsetof(FwUpdater, kb_companion_c_path) == 0x274) ? 1 : -1];
typedef char _fwupdater_off_kbboth_check[(offsetof(FwUpdater, kb_both_path) == 0x284) ? 1 : -1];

uint32_t   populate_object_fields_from_globals(FwUpdater *self);
uint32_t   fw_updater_is_ready_stub(void);
uint32_t   fw_updater_noop_stub(uint32_t val);
FwUpdater *fw_updater_new(FwUpdater *self);
void       fw_updater_delete(FwUpdater *self, uint flags);
uint32_t   firmware_update_handler(FwUpdater *self, uint32_t arg2, uint32_t r6_in, void *r7_in);
void       fwupdater_init_kb_paths(FwUpdater *self, uint32_t arg2, uint32_t arg3, void *cfg);
void       fwupdater_fill_model_and_version(FwUpdater *self);
void       fwupdater_load_kbchg_override(FwUpdater *self);
uint32_t   fwupdater_flash_factory_main(FwUpdater *self);
uint32_t   fwupdater_flash_factory_companion(FwUpdater *self);
uint32_t   fwupdater_flash_factory_both(FwUpdater *self);
uint32_t   fwupdater_flash_user_main(FwUpdater *self);
uint32_t   fwupdater_flash_user_companion(FwUpdater *self);
uint32_t   fwupdater_flash_user_both(FwUpdater *self);
uint32_t   fwupdater_flash_companion_blocks(FwUpdater *self, int target, int mode);
uint       fwupdater_is_factory_mode(FwUpdater *self);
uint32_t   fwupdater_is_cpucom_ready(FwUpdater *self);

#endif /* FW_UPDATER_H */
