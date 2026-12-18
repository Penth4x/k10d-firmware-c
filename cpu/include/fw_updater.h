/* fw_updater.h — FwUpdater (cls_105a8040) and CpucomRing struct definitions
 *
 * FwUpdater is the K10D firmware update controller (user FWDC162*.BIN + factory KB421*.BIN).
 * It loads firmware files from the SD card, verifies them, and writes them to flash.
 * The object is 0x294 bytes with vtable 0x105a8040.
 *
 * CpucomRing is the 0x24-byte ring buffer used by the CPUCOM protocol to
 * accumulate 'A' switch records (9-byte entries) before forwarding them to
 * the main CPU.
 */

#ifndef FW_UPDATER_H
#define FW_UPDATER_H

#include "frv_intrinsics.h"
#include <stddef.h>

/* ---------------------------------------------------------------------------
 * Named constants for the firmware update subsystem
 * --------------------------------------------------------------------------- */

#define FW_XOR_KEY              0xb4    /* XOR key for KB file name obfuscation */
#define FW_SECTION_MAIN         0       /* Main CPU firmware section            */
#define FW_SECTION_COMPANION    1       /* Companion MCU firmware section       */
#define FW_COMPANION_MAX_RETRIES 3      /* Max retries for companion update     */
#define RAMFLASH_TARGET_MAIN    0       /* ramflash: target main CPU only       */
#define RAMFLASH_TARGET_COMPANION 1     /* ramflash: target companion MCU only  */
#define RAMFLASH_TARGET_BOTH    2       /* ramflash: target main + companion    */
#define RAMFLASH_MODE_USER      0       /* ramflash: user-mode update           */
#define RAMFLASH_MODE_FACTORY   1       /* ramflash: factory-mode update        */

/* ---------------------------------------------------------------------------
 * FwVersion — 8-byte version word array at FwUpdater+0x205
 *
 * Each byte is read with a mask via fwver_get_byte(). The bytes encode
 * firmware version fields (major, minor, patch, build, etc.) that are sent
 * to the companion CPU during the update handshake.
 * --------------------------------------------------------------------------- */

typedef struct {
  uint8_t bytes[8];
} FwVersion;

/* Read byte at offset `off` from the version array, masked with `mask`. */
static inline uint8_t fwver_get_byte(const FwVersion *v, int off, uint8_t mask)
{
  return v->bytes[off] & mask;
}

/* ---------------------------------------------------------------------------
 * CpucomRing — 0x24-byte CPUCOM 'A' record ring buffer
 *
 * The companion CPU sends 9-byte 'A' switch records over CPUCOM. The main CPU
 * accumulates them in this ring before forwarding. Layout:
 *
 *   +0x00  slots[2][9]  two 9-byte slots stored inline (18 bytes)
 *   +0x12  _pad_12[2]   2 bytes padding
 *   +0x14  write_idx    index of the next slot to write (wraps at 2: <1 ? +1 : 0)
 *   +0x18  read_idx     index of the next slot to read  (wraps at 2: <1 ? +1 : 0)
 *   +0x1c  prev_read_idx previous value of read_idx before advance (no wrap)
 *   +0x20  armed        nonzero once the first record has been stored
 *
 * Total size: 0x24 bytes.
 * --------------------------------------------------------------------------- */

typedef struct {
  uint8_t  slots[2][9];    /* +0x00: two 9-byte CPUCOM 'A' record slots */
  uint8_t  _pad_12[2];     /* +0x12: padding                           */
  int      write_idx;      /* +0x14: next slot to write (wraps at 2)   */
  int      read_idx;       /* +0x18: next slot to read  (wraps at 2)   */
  int      prev_read_idx;  /* +0x1c: previous value of read_idx (no wrap) */
  uint8_t  armed;          /* +0x20: nonzero after first record stored */
} CpucomRing;

/* Compile-time size check for CpucomRing */
typedef char _cpucomring_size_check[(sizeof(CpucomRing) == 0x24) ? 1 : -1];
typedef char _cpucomring_off_slots_check[(offsetof(CpucomRing, slots) == 0x00) ? 1 : -1];
typedef char _cpucomring_off_pad_check[(offsetof(CpucomRing, _pad_12) == 0x12) ? 1 : -1];
typedef char _cpucomring_off_widx_check[(offsetof(CpucomRing, write_idx) == 0x14) ? 1 : -1];
typedef char _cpucomring_off_ridx_check[(offsetof(CpucomRing, read_idx) == 0x18) ? 1 : -1];
typedef char _cpucomring_off_prevread_check[(offsetof(CpucomRing, prev_read_idx) == 0x1c) ? 1 : -1];
typedef char _cpucomring_off_armed_check[(offsetof(CpucomRing, armed) == 0x20) ? 1 : -1];

/* ---------------------------------------------------------------------------
 * FwUpdater — cls_105a8040, 0x294 bytes, vtable 0x105a8040
 *
 * The main firmware update object. Fields are mapped from the constructor
 * (cls_105a8040_new @ 0x104678e4) and usage across the unit.
 *
 * Inherits from cls_1059e4e0 (parent vtable at 0x1059e4e0). The parent
 * occupies +0x00..+0x203; FwUpdater-specific fields start at +0x204.
 * --------------------------------------------------------------------------- */

typedef struct {
  /* --- Parent cls_1059e4e0 (vtable + inherited fields) --- */
  uint32_t vtable;             /* +0x000: → 0x105a8040                    */
  uint8_t  cpucom_rx_buf[256]; /* +0x004..+0x103: CPUCOM RX buffer (zeroed in ctor) */
  uint8_t  cpucom_tx_buf[256]; /* +0x104..+0x203: CPUCOM TX buffer (zeroed in ctor) */

  /* --- FwUpdater-specific fields --- */
  uint8_t  model_info;         /* +0x204: Model info object (kernel ID / K10D string) */
  FwVersion fw_version;        /* +0x205..+0x20c: firmware version word array             */
  uint8_t  _pad_20d[3];        /* +0x20d..+0x20f: padding                                 */
  CpucomRing cpucom_rx_ring;   /* +0x210..+0x233: CPUCOM 'A' record ring (0x24 bytes)     */

  void    *mode_flag_obj;      /* +0x234: tested by fwupdate_mode_flag_test → test_flag_clear() */
  void    *notify_obj;         /* +0x238: passed to set_flag_with_notify()                    */
  uint32_t table_0x8a_val;     /* +0x23c: from read_table_entry_field(sram, 0x8a)            */
  void    *cpucom_ctx;         /* +0x240: companion MCU SPI channel context                  */
  void    *release_obj;        /* +0x244: passed to release_struct_fields_10466d8a, drain_queue */
  void    *sd_fs_obj;          /* +0x248: SD filesystem object (vtable slots 5=open, 6=close, 7=read) */
  uint32_t sensor_field;       /* +0x24c: from get_sensor_singleton()+4                       */
  uint16_t field_0x250;        /* +0x250: (zeroed in ctor, purpose TBD)                       */
  uint16_t field_0x252;        /* +0x252: zeroed in ctor                                      */
  uint32_t model_id;           /* +0x254: from get_kernel_object_id(+0x204) or kb_model_override */
  uint16_t current_fw_version_hi; /* +0x258: from return_global_word_104592ce()              */
  uint16_t current_fw_version_lo; /* +0x25a: from return_global_word_104592d8(+0x204)        */
  uint32_t kb_model_override;  /* +0x25c: from C:\KBCHG.BIN, if nonzero overrides model_id   */
  uint16_t block_count;        /* +0x260: count for write_sequential_data_entries etc.       */
  uint16_t field_0x262;        /* +0x262: zeroed in ctor                                      */

  /* KB file name paths (XOR-0xb4 decoded, 16 bytes each).
   * Pentax factory-service paths for the three firmware sections.
   * The number portion is overwritten at runtime by the cfg bytes from
   * format_string_to_buffer_10545140 with "%03d".
   *   +0x264: C:\KB421.BIN   (main CPU firmware)
   *   +0x274: C:\KB421C.BIN  (companion MCU firmware, type C)
   *   +0x284: C:\KB421B.BIN  (both main + companion)
   */
  uint8_t  kb_main_path[16];   /* +0x264..+0x273: C:\KB421.BIN   */
  uint8_t  kb_companion_c_path[16]; /* +0x274..+0x283: C:\KB421C.BIN */
  uint8_t  kb_both_path[16];    /* +0x284..+0x293: C:\KB421B.BIN (main + companion) */

} FwUpdater;

/* Compile-time size check for FwUpdater */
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
typedef char _fwupdater_off_250_check[(offsetof(FwUpdater, field_0x250) == 0x250) ? 1 : -1];
typedef char _fwupdater_off_252_check[(offsetof(FwUpdater, field_0x252) == 0x252) ? 1 : -1];
typedef char _fwupdater_off_modelid_check[(offsetof(FwUpdater, model_id) == 0x254) ? 1 : -1];
typedef char _fwupdater_off_fwhi_check[(offsetof(FwUpdater, current_fw_version_hi) == 0x258) ? 1 : -1];
typedef char _fwupdater_off_fwlo_check[(offsetof(FwUpdater, current_fw_version_lo) == 0x25a) ? 1 : -1];
typedef char _fwupdater_off_kbmodel_check[(offsetof(FwUpdater, kb_model_override) == 0x25c) ? 1 : -1];
typedef char _fwupdater_off_blockcount_check[(offsetof(FwUpdater, block_count) == 0x260) ? 1 : -1];
typedef char _fwupdater_off_262_check[(offsetof(FwUpdater, field_0x262) == 0x262) ? 1 : -1];
typedef char _fwupdater_off_kbmain_check[(offsetof(FwUpdater, kb_main_path) == 0x264) ? 1 : -1];
typedef char _fwupdater_off_kbcompc_check[(offsetof(FwUpdater, kb_companion_c_path) == 0x274) ? 1 : -1];
typedef char _fwupdater_off_kbboth_check[(offsetof(FwUpdater, kb_both_path) == 0x284) ? 1 : -1];

/* ---------------------------------------------------------------------------
 * SdFs vtable wrappers — typed access to the SD filesystem object
 *
 * The sd_fs_obj at FwUpdater+0x248 has a vtable with:
 *   slot 5 = open(path, mode, handle_out) -> int (0 on failure)
 *   slot 7 = read(handle, buf, size)      -> int (0 on failure)
 *   slot 6 = close(handle)                -> void
 * --------------------------------------------------------------------------- */

static inline int sdfs_open(void *sd_fs, const void *path, int mode, uint32_t *handle_out)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)sd_fs;
  return vt[5].fn((uint8_t *)sd_fs + vt[5].adj, path, mode, handle_out);
}

static inline int sdfs_read(void *sd_fs, uint32_t handle, void *buf, uint32_t size)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)sd_fs;
  return vt[7].fn((uint8_t *)sd_fs + vt[7].adj, handle, buf, size);
}

static inline void sdfs_close(void *sd_fs, uint32_t handle)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)sd_fs;
  vt[6].fn((uint8_t *)sd_fs + vt[6].adj, handle);
}

#endif /* FW_UPDATER_H */
