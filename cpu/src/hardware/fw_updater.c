/* ---------------------------------------------------------------------------
 * fw_updater.c — FwUpdater class (vtable 0x105a8040, 0x294 bytes, 94 methods)
 *
 * Methods (in ROM address order):
 *   populate_object_fields_from_globals @ 0x1046789c
 *   fw_updater_is_ready_stub            @ 0x104678de
 *   fw_updater_noop_stub                @ 0x104678e2
 *   fw_updater_new                      @ 0x104678e4
 *   fw_updater_delete                   @ 0x104679d8
 *   firmware_update_handler             @ 0x10467a3e
 *   fwupdater_init_kb_paths             @ 0x10467b06
 *   fwupdater_fill_model_and_version    @ 0x10467c78
 *   fwupdater_load_kbchg_override       @ 0x10467cec
 *   fwupdater_flash_factory_main        @ 0x10467e18
 *   fwupdater_flash_factory_companion   @ 0x10467f2c
 *   fwupdater_flash_factory_both        @ 0x10468070
 *   fwupdater_flash_user_main           @ 0x104681e0
 *   fwupdater_flash_user_companion      @ 0x104682dc
 *   fwupdater_flash_user_both           @ 0x104683e2
 *   fwupdater_flash_companion_blocks    @ 0x1046851a
 *   fwupdater_is_factory_mode           @ 0x104685f4
 *   fwupdater_is_cpucom_ready           @ 0x10468608
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_model_info.h"
#include "object_base.h"
#include "gpio_pin_driver.h"
#include "rtos_heap_pool.h"
#include "media_root_mgr.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"
#include "osd_display_driver.h"
#include "cpucom_spi_driver.h"
#include "cpucom_poll_timeout.h"
#include "cpucom_mgr.h"
#include "osd_blitter.h"
#include "fw_version.h"
#include "cpucom_ring.h"
#include "fw_updater.h"
#include "ram_flasher.h"
#include "service_registry.h"
#include "rtos_kernel_ops.h"

/* @k10d populate_object_fields_from_globals @ 0x1046789c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 146_firmware_update (unit names are model-proposed)
 * @end */
uint32_t populate_object_fields_from_globals(FwUpdater *self)
{
  int val1;
  void *vptr2;
  uint32_t uval3;

  val1 = (uint32_t)(uintptr_t)cpucom_mgr_get_instance();
  self->cpucom_ctx   = *(void **)(val1 + 0xc);
  self->release_obj  = *(void **)(val1 + 8);
  vptr2 = (void *)service_registry_get_instance();
  uval3 = service_registry_lookup(vptr2, 0x4d);
  self->mode_flag_obj = (void *)uval3;
  return 1;
}

/* @k10d fw_updater_is_ready_stub @ 0x104678de
 * name: verified (ROM-verified: FW updater vtable slot 3 — returns true, no side effects)
 * unit: 146_firmware_update
 * purpose:
 *   Returns the constant value 1 (true) with no side effects. Virtual method slot 3 of cls_105a8040.
 * @end */
uint32_t fw_updater_is_ready_stub(void)

{
  return 1;
}

/* @k10d fw_updater_noop_stub @ 0x104678e2
 * name: verified (ROM-verified: FW updater vtable slot — bare ret, returns self unchanged)
 * unit: 146_firmware_update
 * purpose:
 *   A bare ret stub: r4 (the first argument) comes back unchanged, and stock callers may read it.
 * @end */
uint32_t fw_updater_noop_stub(uint32_t val)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return val;
}

/* @k10d fw_updater_new @ 0x104678e4
 * name: verified (ROM-verified: FW updater constructor, vtable 0x105a8040, 0x294 bytes)
 * unit: 146_firmware_update
 * purpose:
 *   Constructor of class cls_105a8040 (FW updater).
 *   Heap-allocates the object when this is NULL, initializes it, returns it.
 * @end */
FwUpdater *fw_updater_new(FwUpdater *self)
{
  int i;

  if (self != NULL || (self = (FwUpdater *)heap_alloc((void *)sizeof(FwUpdater)), self != NULL)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)(void *)self));
    self->vtable = 0x105a8040/*ROM*/;
    camera_model_info_new((int)&self->model_info);
    zero_init_eight_byte_buffer(&self->fw_version);
    fw_cpucom_rx_ring_init(&self->cpucom_rx_ring);

    /* Zero parent fields at +0x234..+0x262 */
    self->mode_flag_obj         = (void *)0;
    self->notify_obj            = (void *)0;
    self->table_0x8a_val        = 0;
    self->cpucom_ctx            = (void *)0;
    self->release_obj           = (void *)0;
    self->sd_fs_obj             = (void *)0;
    self->sensor_field          = 0;
    self->reserved_250           = 0;
    self->reserved_252           = 0;
    self->model_id              = 0;
    self->current_fw_version_hi = 0;
    self->current_fw_version_lo = 0;
    self->kb_model_override     = 0;
    self->block_count           = 0;
    self->reserved_262           = 0;

    /* Zero cpucom_rx_buf[256] (64 iterations × 4 bytes) */
    for (i = 0; i < 64; i++) {
      self->cpucom_rx_buf[i * 4 + 0] = 0;
      self->cpucom_rx_buf[i * 4 + 1] = 0;
      self->cpucom_rx_buf[i * 4 + 2] = 0;
      self->cpucom_rx_buf[i * 4 + 3] = 0;
    }

    /* Zero cpucom_tx_buf[256] (64 iterations × 4 bytes) */
    for (i = 0; i < 64; i++) {
      self->cpucom_tx_buf[i * 4 + 0] = 0;
      self->cpucom_tx_buf[i * 4 + 1] = 0;
      self->cpucom_tx_buf[i * 4 + 2] = 0;
      self->cpucom_tx_buf[i * 4 + 3] = 0;
    }
  }
  return self;
}

/* @k10d fw_updater_delete @ 0x104679d8
 * name: verified (ROM-verified: FW updater destructor, vtable 0x105a8040)
 * unit: 146_firmware_update
 * purpose:
 *   Deleting destructor of class cls_105a8040 (FW updater).
 *   Resets the vtable, destroys members/base, frees the object when flags&1.
 * @end */
void fw_updater_delete(FwUpdater *self, uint flags)
{
  if (self != NULL) {
    self->vtable = 0x105a8040/*ROM*/;
    fw_cpucom_rx_ring_delete(&self->cpucom_rx_ring, 2);
    free_heap_block_if_flagged_10467726(&self->fw_version, 2);
    camera_model_info_delete(&self->model_info, 2);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)(void *)self), 0);
    if ((flags & 1) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d firmware_update_handler @ 0x10467a3e
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_update_path_by_flag)
 * unit: 146_firmware_update (unit names are model-proposed)
 * purpose:
 *   Selects one of two update paths based on a status flag and executes the corresponding
 *   sequence of helper calls.
 * summary:
 *   This function is a virtual method (slot 3) of class cls_105a8040. It first calls
 *   cpucom_poll_timeout_req_high on a member at offset 0x244, then queries a status via
 *   fwupdate_mode_flag_test. Depending on the result, it branches into two distinct paths:
 *   one involving rear_pathA_inner and populate_struct_with_obfuscated_bytes, and the other
 *   directly calling populate_struct_with_obfuscated_bytes. Both paths then call
 *   sdfs_locked_mount with a member at offset 0x248 and a global pointer, and if
 *   successful, execute a series of four helper functions (fwupdater_delay_200ms, and
 *   three others) before finalizing with sdfs_locked_unmount. The specific
 *   subsystem (firmware update, UI, etc.) is not determinable from the code alone.
 * @end */
uint32_t firmware_update_handler(FwUpdater *self, uint32_t arg2, uint32_t r6_in, void *r7_in)
{
  uint uval1;
  int val2;

  cpucom_poll_timeout_req_high((CpucomPollTimeout *)(uintptr_t)(self->release_obj));
  uval1 = fwupdater_is_factory_mode(self);
  if (uval1 == 0) {
    val2 = fwupdater_is_cpucom_ready(self);
    if (val2 != 0) {
      fwupdater_init_kb_paths(self, 0, r6_in, r7_in);
      val2 = sdfs_locked_mount((SdFsLocked *)(uintptr_t)(self->sd_fs_obj), &DAT_1054739e/*ROM*/);
      if (val2 != 0) {
        fwupdater_delay_200ms(self);
        fwupdater_flash_user_both(self);
        fwupdater_flash_user_main(self);
        fwupdater_flash_user_companion(self);
        sdfs_locked_unmount((SdFsLocked *)(uintptr_t)((int)self->sd_fs_obj), &DAT_1054739e/*ROM*/);
      }
    }
  }
  else {
    fwupdater_init_kb_paths(self, 0, r6_in, r7_in);
    val2 = sdfs_locked_mount((SdFsLocked *)(uintptr_t)(self->sd_fs_obj), &DAT_1054739e/*ROM*/);
    if (val2 != 0) {
      fwupdater_delay_200ms(self);
      fwupdater_flash_factory_both(self);
      fwupdater_flash_factory_main(self);
      fwupdater_flash_factory_companion(self);
      sdfs_locked_unmount((SdFsLocked *)(uintptr_t)((int)self->sd_fs_obj), &DAT_1054739e/*ROM*/);
    }
  }
  return 0;
}

/* @k10d fwupdater_init_kb_paths @ 0x10467b06
 * name: verified (structural evidence: XOR-0xb4 decode of C:\KB421.BIN/KB421C.BIN/KB421B.BIN into FwUpdater+0x264/0x274/0x284)
 * unit: 146_firmware_update
 * purpose:
 *   Initializes the FwUpdater's KB firmware path fields by decoding three XOR-0xb4 obfuscated
 *   ROM tables into kb_main_path, kb_companion_c_path, and kb_both_path. Also populates
 *   sd_fs_obj (from camera object), notify_obj + table_0x8a_val (from SRAM config table),
 *   sensor_field (from sensor singleton), and formats the kernel ID into the cfg buffer.
 * @end */
void fwupdater_init_kb_paths(FwUpdater *self, uint32_t arg2, uint32_t arg3, void *cfg)
{
  struct {
    uint8_t cfg_hi;
    uint8_t cfg_mid;
    uint8_t cfg_lo;
    uint8_t _pad[1];
  } cfg_buf;
  int i;

  /* Populate SD filesystem object from camera object (+0xc). */
  self->sd_fs_obj = *(void **)(media_root_mgr_get_instance() + 0xc);

  /* Populate notify_obj and table_0x8a_val from SRAM config table entries 0x7f and 0x8a. */
  self->notify_obj = (void *)service_registry_lookup(service_registry_get_instance(), 0x7f);
  self->table_0x8a_val = service_registry_lookup(service_registry_get_instance(), 0x8a);

  /* Populate sensor_field from sensor singleton (+4). */
  self->sensor_field = *(uint32_t *)(osd_blitter_get_sensor() + 4);

  /* Clear kb_model_override. */
  self->kb_model_override = 0;

  /* Format model ID into cfg buffer using "%03d" template. */
  format_string_to_buffer_10545140(&cfg_buf.cfg_hi, &DAT_105a8068/*ROM*/,
                                    camera_model_info_get_model_id((int)&self->model_info), cfg);

  /* Decode three XOR-0xb4 obfuscated KB path tables into the FwUpdater.
   * Each table is 16 bytes; the loop runs 4 iterations × 4 bytes = 16 bytes per path.
   * The decoded paths are:
   *   kb_main_path:         C:\KB421.BIN   (main CPU firmware)
   *   kb_companion_c_path:  C:\KB421C.BIN  (companion MCU firmware, type C)
   *   kb_both_path:         C:\KB421B.BIN  (both main + companion)
   */
  for (i = 0; i < 16; i += 4) {
    self->kb_main_path[i]     = (uint8_t)(DAT_105a7fd8/*ROM*/)[i] ^ FW_XOR_KEY;
    self->kb_companion_c_path[i] = (uint8_t)(DAT_105a7fe8/*ROM*/)[i] ^ FW_XOR_KEY;
    self->kb_both_path[i]     = (uint8_t)(DAT_105a7ff8/*ROM*/)[i] ^ FW_XOR_KEY;
    self->kb_main_path[i+1]   = (uint8_t)(DAT_105a7fd9/*ROM*/)[i] ^ FW_XOR_KEY;
    self->kb_companion_c_path[i+1] = (uint8_t)(DAT_105a7fe9/*ROM*/)[i] ^ FW_XOR_KEY;
    self->kb_both_path[i+1]   = (uint8_t)(DAT_105a7ff9/*ROM*/)[i] ^ FW_XOR_KEY;
    self->kb_main_path[i+2]   = (uint8_t)(DAT_105a7fda/*ROM*/)[i] ^ FW_XOR_KEY;
    self->kb_companion_c_path[i+2] = (uint8_t)(DAT_105a7fea/*ROM*/)[i] ^ FW_XOR_KEY;
    self->kb_both_path[i+2]   = (uint8_t)(DAT_105a7ffa/*ROM*/)[i] ^ FW_XOR_KEY;
    self->kb_main_path[i+3]   = (uint8_t)(DAT_105a7fdb/*ROM*/)[i] ^ FW_XOR_KEY;
    self->kb_companion_c_path[i+3] = (uint8_t)(DAT_105a7feb/*ROM*/)[i] ^ FW_XOR_KEY;
    self->kb_both_path[i+3]   = (uint8_t)(DAT_105a7ffb/*ROM*/)[i] ^ FW_XOR_KEY;
  }

  /* Overwrite the model number bytes (offsets [6][7][8] in each path) with the
   * formatted kernel ID from the cfg buffer.
   * "C:\\KB000.BIN" has C=0, :=1, \=2, \=3, K=4, B=5, 0=6, 0=7, 0=8 */
  self->kb_main_path[6]     = cfg_buf.cfg_hi;
  self->kb_companion_c_path[6] = cfg_buf.cfg_hi;
  self->kb_both_path[6]     = cfg_buf.cfg_hi;
  self->kb_main_path[7]     = cfg_buf.cfg_mid;
  self->kb_companion_c_path[7] = cfg_buf.cfg_mid;
  self->kb_both_path[7]     = cfg_buf.cfg_mid;
  self->kb_main_path[8]     = cfg_buf.cfg_lo;
  self->kb_companion_c_path[8] = cfg_buf.cfg_lo;
  self->kb_both_path[8]     = cfg_buf.cfg_lo;
}

/* @k10d fwupdater_fill_model_and_version @ 0x10467c78
 * name: verified (structural evidence: resolves model_id or uses kb_model_override at +0x25c, stores current_fw_version_hi/lo at +0x258/+0x25a, copies "PENTAX K10D" to SDRAM 0x800042d2)
 * unit: 146_firmware_update
 * purpose:
 *   Fills the FwUpdater's model and version fields: resolves model_id (or uses the
 *   kb_model_override if set), stores current firmware version words, and copies the
 *   "PENTAX K10D" string to fixed SDRAM 0x800042d2 for display.
 * @end */
void fwupdater_fill_model_and_version(FwUpdater *self)
{

  /* Resolve model ID: use override if set, otherwise query the model_info object. */
  if (self->kb_model_override == 0) {
    self->model_id = camera_model_info_get_model_id((int)&self->model_info);
  } else {
    self->model_id = self->kb_model_override;
  }

  /* Store current firmware version words. */
  self->current_fw_version_hi = camera_model_info_get_fw_major();
  self->current_fw_version_lo = camera_model_info_get_fw_minor((int)&self->model_info);

  /* Copy "PENTAX K10D" to fixed SDRAM for display. */
  copy_null_terminated_string((void *)0x800042d2/*SDRAM*/,
                               (void *)camera_model_info_get_model_name((int)&self->model_info));
}

/* @k10d fwupdater_load_kbchg_override @ 0x10467cec
 * name: verified (structural evidence: opens C:\KBCHG.BIN via sd_fs_obj vtable[5], reads via vtable[7], null-terminates, sscanf into kb_model_override, draws "KB%03d DETECT." on LCD)
 * unit: 146_firmware_update
 * purpose:
 *   Loads the C:\KBCHG.BIN override file from the SD card into a heap buffer, parses the
 *   model number via sscanf(buf, "%ld", &self->kb_model_override), and draws "KB" + "%03d"
 *   + " DETECT.   " on LCD row 2 (cols _DAT_800042d0+1/+3/+6, color 4). The file is closed
 *   and the buffer freed after processing.
 * @end */
void fwupdater_load_kbchg_override(FwUpdater *self)
{
  int result;
  byte *buf;
  ushort lcd_col;
  /* stock frame offsets 0x10..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t file_handle;
    uint32_t file_size;
  } frame_;

  frame_.file_handle = 0;
  frame_.file_size = 0;

  /* Stat C:\KBCHG.BIN to get its size, then open it via sd_fs_obj. */
  result = fwupdater_stat_kb_file(self, s_C__KBCHG_BIN_1054740a, (void *)(&frame_.file_size));
  if ((result != 0) &&
      (sdfs_open(self->sd_fs_obj, s_C__KBCHG_BIN_1054740a, 1, &frame_.file_handle) != 0)) {
    /* Allocate buffer and read file contents. */
    buf = (byte *)heap_alloc_2((int)frame_.file_size + 1);
    result = sdfs_read(self->sd_fs_obj, frame_.file_handle, buf, frame_.file_size);
    if (result != 0) {
      /* Null-terminate and parse the model number. */
      buf[frame_.file_size] = 0;
      count_lens_fw_update_chars(buf, (void *)(&DAT_105a8070/*ROM*/), (char *)&self->kb_model_override, frame_.file_size);

      /* Draw "KB" on LCD row 2. */
      lcd_col = _DAT_800042d0/*SDRAM*/ + 1;
      fwupdater_draw_text_default(self, 2, (uint)lcd_col, (void *)(&DAT_105a8074/*ROM*/), 4);

      /* Draw "%03d" (model number) on LCD row 2. */
      lcd_col = _DAT_800042d0/*SDRAM*/ + 3;
      fwupdater_draw_formatted_text(self, 2, (uint)lcd_col, (void *)self->kb_model_override, (char *)(&DAT_105a8078/*ROM*/), 4);

      /* Draw " DETECT.   " on LCD row 2. */
      lcd_col = _DAT_800042d0/*SDRAM*/ + 6;
      fwupdater_draw_text_default(self, 2, (uint)lcd_col, (void *)(&DAT_105a8080/*ROM*/), 4);
    }

    /* Close the file and free the buffer. */
    sdfs_close(self->sd_fs_obj, frame_.file_handle);
    heap_free_2((void *)buf);
  }
}

/* @k10d fwupdater_flash_factory_main @ 0x10467e18
 * name: verified (structural evidence: factory-mode flash of main CPU only, halts on success)
 * unit: 146_firmware_update
 * purpose:
 *   Executes the factory-mode firmware update sequence for the main CPU only:
 *   [1] Probe SD for self->kb_main_path (KB421.BIN); return 0 if absent.
 *   [2] Allocate SDRAM staging pools, release old slots, notify self->notify_obj.
 *   [3] Load image from SD into SDRAM (_DAT_800042c0).
 *   [4] Fill model_id + running version, verify header markers (slot 0).
 *   [5] FACTORY mode: NO version guard, NO LCD confirmation — flash unconditionally.
 *   [6] Process state transition, poll sub-object, write exposure param blocks,
 *       copy SRAM NOR flasher + rodata, jump to ramflash_8000067e(RAMFLASH_TARGET_MAIN, RAMFLASH_MODE_FACTORY), __halt().
 * @end */
uint32_t fwupdater_flash_factory_main(FwUpdater *self)
{
  int ok;
  uint8_t file_size_buf[4];

  /* [1] Probe SD for self->kb_main_path (KB421.BIN). */
  ok = fwupdater_stat_kb_main(self, file_size_buf);
  if (ok != 0) {
    /* [2] Allocate SDRAM staging pools, release old slots, notify. */
    fwupdater_alloc_mem_pools(self);
    fwupdater_reset_spi_hw(self);
    fwupdater_isp_enter_timeout(self, RAMFLASH_TARGET_MAIN);
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->notify_obj);

    /* [3] Load image from SD into SDRAM. */
    ok = fwupdater_load_kb_main(self, _DAT_800042c0/*SDRAM*/);
    if (ok == 0) {
      fwupdater_draw_card_error(self, RAMFLASH_MODE_FACTORY);
    } else {
      /* [4] Fill model_id + running version, verify header markers. */
      fwupdater_fill_model_and_version(self);
      ok = fwupdater_check_markers(self, FW_SECTION_MAIN);
      if (ok == 0) {
        fwupdater_draw_fw_data_error(self, RAMFLASH_MODE_FACTORY);
      } else {
        /* [5] FACTORY mode: NO version guard, NO LCD confirmation. */
        fwupdater_isp_exit_timeout(self, RAMFLASH_MODE_FACTORY);
        fwupdater_wait_rdy_high_timeout(self);

        /* [6] Write exposure param blocks, copy SRAM NOR flasher + rodata, jump to ramflash. */
        fwupdater_draw_dsp_versions(self, (uint)(ushort)self->block_count,
                                    (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1), RAMFLASH_MODE_FACTORY);
        fwupdater_prompt_eject_card(self, (uint)(ushort)((short)self->block_count + 4),
                                     (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1));
        fwupdater_wait_rdy_low_timeout(self);
        fwupdater_isp_assert_timeout(self);
        rtos_copy_564_bytes_to_sram();
        rtos_copy_rodata_to_sram_10008114();
        ramflash_8000067e(RAMFLASH_TARGET_MAIN, RAMFLASH_MODE_FACTORY);
      }
    }

    /* Final cleanup and halt. */
    fwupdater_isp_release_lines(self);
    __halt();
  }
  return 0;
}

/* @k10d fwupdater_flash_factory_companion @ 0x10467f2c
 * name: verified (structural evidence: factory-mode flash of companion MCU only, halts on success)
 * unit: 146_firmware_update
 * purpose:
 *   Executes the factory-mode firmware update sequence for the companion MCU only:
 *   [1] Probe SD for self->kb_companion_path (KB421C.BIN); return 0 if absent.
 *   [2] Allocate SDRAM staging pools, release old slots, notify self->notify_obj.
 *   [3] Load image from SD into SDRAM (_DAT_800042c0).
 *   [4] Fill model_id + running version, verify header markers (slot 1).
 *   [5] FACTORY mode: NO version guard, NO LCD confirmation — flash unconditionally.
 *   [6] Query companion MCU version via CPUCOM 'N' (fwupdater_poll_cpu_info),
 *       write sequential data entries + exposure param blocks, flash companion blocks.
 *   [7] Call cleanup subroutine, deinit sub-object, __halt().
 * @end */
uint32_t fwupdater_flash_factory_companion(FwUpdater *self)
{
  int ok;
  uint8_t file_size_buf[4];

  /* [1] Probe SD for self->kb_companion_path (KB421C.BIN). */
  ok = fwupdater_stat_kb_companion(self, file_size_buf);
  if (ok == 0) {
    return 0;
  }

  /* [2] Allocate SDRAM staging pools, release old slots, notify. */
  fwupdater_alloc_mem_pools(self);
  fwupdater_reset_spi_hw(self);
  fwupdater_isp_enter_wait(self, RAMFLASH_TARGET_COMPANION);
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->notify_obj);

  /* [3] Load image from SD into SDRAM. */
  ok = fwupdater_load_kb_companion(self, _DAT_800042c0/*SDRAM*/);
  if (ok == 0) {
    fwupdater_draw_card_error(self, RAMFLASH_MODE_FACTORY);
  } else {
    /* [4] Fill model_id + running version, verify header markers. */
    fwupdater_fill_model_and_version(self);
    ok = fwupdater_check_markers(self, FW_SECTION_COMPANION);
    if (ok == 0) {
      fwupdater_draw_fw_data_error(self, RAMFLASH_MODE_FACTORY);
    } else {
      /* [5] FACTORY mode: NO version guard, NO LCD confirmation. */
      fwupdater_isp_exit_wait(self, RAMFLASH_MODE_FACTORY);
      fwupdater_configure_spi_hw(self);
      fwupdater_wait_rdy_high_a(self);

      /* [6] Query companion MCU version via CPUCOM 'N'. */
      ok = fwupdater_poll_cpu_info(self);
      if (ok == 0) {
        fwupdater_draw_com_err_cpu_info(self, RAMFLASH_MODE_FACTORY);
      } else {
        /* Write sequential data entries + exposure param blocks, flash companion. */
        fwupdater_draw_cpu_versions(self, (uint)(ushort)self->block_count,
                                      (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1), RAMFLASH_MODE_FACTORY);
        fwupdater_prompt_eject_card(self, (uint)(ushort)((short)self->block_count + 4),
                                     (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1));
        fwupdater_wait_rdy_low_a(self);
        ok = fwupdater_flash_companion_blocks(self, RAMFLASH_TARGET_COMPANION, RAMFLASH_MODE_FACTORY);
        if (ok != 0) {
          /* [7] Call cleanup subroutine, deinit sub-object, halt. */
          fwupdater_shutdown_spi_hw(self);
          fwupdater_isp_pulse_rst(self);
          __halt();
        }
      }
    }
  }

  /* Final cleanup and halt. */
  fwupdater_isp_release_lines(self);
  fwupdater_shutdown_spi_hw(self);
  __halt();
}

/* @k10d fwupdater_flash_factory_both @ 0x10468070
 * name: verified (structural evidence: factory-mode flash of both main + companion, halts on success)
 * unit: 146_firmware_update
 * purpose:
 *   Executes the factory-mode firmware update sequence for both main CPU and companion MCU:
 *   [1] Probe SD for self->kb_both_path (KB421B.BIN); return 0 if absent.
 *   [2] Allocate SDRAM staging pools, release old slots, notify self->notify_obj.
 *   [3] Load image from SD into SDRAM (_DAT_800042c0).
 *   [4] Fill model_id + running version, verify header markers (slot 0 & 1).
 *   [5] FACTORY mode: NO version guard, NO LCD confirmation — flash unconditionally.
 *   [6] Query companion MCU version via CPUCOM 'N' (fwupdater_poll_cpu_info),
 *       write sequential data entries + exposure param blocks, flash companion blocks.
 *   [7] Copy SRAM NOR flasher + rodata, jump to ramflash_8000067e(RAMFLASH_TARGET_BOTH, RAMFLASH_MODE_FACTORY), __halt().
 * @end */
uint32_t fwupdater_flash_factory_both(FwUpdater *self)
{
  int ok;
  uint32_t file_size_buf;

  file_size_buf = 0;
  /* [1] Probe SD for self->kb_both_path (KB421B.BIN). */
  ok = fwupdater_stat_kb_both(self, &file_size_buf);
  if (ok != 0) {
    /* [2] Allocate SDRAM staging pools, release old slots, notify. */
    fwupdater_alloc_mem_pools(self);
    fwupdater_reset_spi_hw(self);
    fwupdater_isp_enter_wait(self, RAMFLASH_TARGET_BOTH);
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->notify_obj);

    /* [3] Load image from SD into SDRAM. */
    ok = fwupdater_load_kb_both(self, _DAT_800042c0/*SDRAM*/);
    if (ok == 0) {
      fwupdater_draw_card_error(self, RAMFLASH_MODE_FACTORY);
    } else {
      /* [4] Fill model_id + running version, verify header markers. */
      fwupdater_fill_model_and_version(self);
      ok = fwupdater_check_markers(self, FW_SECTION_MAIN);
      if ((ok == 0) || (ok = fwupdater_check_markers(self, FW_SECTION_COMPANION), ok == 0)) {
        fwupdater_draw_fw_data_error(self, RAMFLASH_MODE_FACTORY);
      } else {
        /* [5] FACTORY mode: NO version guard, NO LCD confirmation. */
        fwupdater_isp_exit_wait(self, RAMFLASH_MODE_FACTORY);
        fwupdater_configure_spi_hw(self);
        fwupdater_wait_rdy_high_a(self);

        /* [6] Query companion MCU version via CPUCOM 'N'. */
        ok = fwupdater_poll_cpu_info(self);
        if (ok == 0) {
          fwupdater_draw_com_err_cpu_info(self, RAMFLASH_MODE_FACTORY);
        } else {
          /* Write sequential data entries + exposure param blocks, flash companion. */
          fwupdater_draw_cpu_versions(self, (uint)(ushort)self->block_count,
                                        (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1), RAMFLASH_MODE_FACTORY);
          fwupdater_draw_dsp_versions(self, (uint)(ushort)((short)self->block_count + 3),
                                      (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1), RAMFLASH_MODE_FACTORY);
          fwupdater_prompt_eject_card(self, (uint)(ushort)((short)self->block_count + 6),
                                       (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1));
          fwupdater_wait_rdy_low_a(self);
          ok = fwupdater_flash_companion_blocks(self, RAMFLASH_TARGET_BOTH, RAMFLASH_MODE_FACTORY);
          if (ok != 0) {
            /* [7] Copy SRAM NOR flasher + rodata, jump to ramflash. */
            fwupdater_shutdown_spi_hw(self);
            fwupdater_isp_assert_wait(self);
            rtos_copy_564_bytes_to_sram();
            rtos_copy_rodata_to_sram_10008114();
            ramflash_8000067e(RAMFLASH_TARGET_BOTH, RAMFLASH_MODE_FACTORY);
          }
        }
      }
    }

    /* Final cleanup and halt. */
    fwupdater_isp_release_lines(self);
    fwupdater_shutdown_spi_hw(self);
    __halt();
  }
  return 0;
}

/* @k10d fwupdater_flash_user_main @ 0x104681e0
 * name: verified (structural evidence: user-mode flash of main CPU only, halts on success)
 * unit: 146_firmware_update
 * purpose:
 *   Executes the user-mode firmware update sequence for the main CPU only:
 *   [1] Probe SD for C:\FWDC162D.BIN (main image); return 0 if absent.
 *   [2] Allocate SDRAM staging pools, release old slots, notify self->notify_obj.
 *   [3] Load image from SD into SDRAM (_DAT_800042c0).
 *   [4] Fill model_id + running version, verify header markers (slot 0).
 *   [5] USER mode: enforce 32-bit version downgrade guard (fwupdater_check_version)
 *       + LCD YES/NO confirmation (fwupdater_confirm_prompt). FACTORY mode skips both.
 *   [6] Copy SRAM NOR flasher + rodata, jump to ramflash_8000067e(RAMFLASH_TARGET_MAIN, RAMFLASH_MODE_USER), __halt().
 * @end */
uint32_t fwupdater_flash_user_main(FwUpdater *self)
{
  uint found;
  int ok;
  uint8_t file_size_buf[4];

  /* [1] Probe SD for C:\FWDC162D.BIN (main image). */
  found = fwupdater_stat_user_main(self, file_size_buf);
  if (found != 0) {
    /* [2] Allocate SDRAM staging pools, release old slots, notify. */
    fwupdater_alloc_mem_pools(self);
    fwupdater_reset_spi_hw(self);
    fwupdater_isp_enter_wait(self, RAMFLASH_TARGET_MAIN);
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->notify_obj);

    /* [3] Load image from SD into SDRAM. */
    ok = fwupdater_load_user_main(self, _DAT_800042c0/*SDRAM*/);
    if (ok == 0) {
      fwupdater_draw_card_error(self, RAMFLASH_MODE_USER);
    } else {
      /* [4] Fill model_id + running version, verify header markers. */
      fwupdater_fill_model_and_version(self);
      ok = fwupdater_check_markers(self, FW_SECTION_MAIN);
      if (ok == 0) {
        fwupdater_draw_fw_data_error(self, RAMFLASH_MODE_USER);
      } else {
        /* [5] USER mode: enforce version downgrade guard + LCD YES/NO confirmation. */
        ok = fwupdater_check_version(self, FW_SECTION_MAIN);
        if (ok == 0) {
          fwupdater_draw_version_old_error(self, RAMFLASH_MODE_USER);
        } else {
          /* Release old object and prepare for flash. */
          fwupdater_isp_exit_wait(self, RAMFLASH_MODE_USER);
          fwupdater_configure_spi_hw(self);
          fwupdater_wait_rdy_high_a(self);

          /* [6] LCD YES/NO confirmation + copy SRAM NOR flasher + rodata, jump to ramflash. */
          ok = fwupdater_confirm_prompt(self, RAMFLASH_TARGET_MAIN);
          if (ok != 0) {
            fwupdater_wait_rdy_low_a(self);
            fwupdater_isp_assert_wait(self);
            rtos_copy_564_bytes_to_sram();
            rtos_copy_rodata_to_sram_10008114();
            ramflash_8000067e(RAMFLASH_TARGET_MAIN, RAMFLASH_MODE_USER);
          }
        }
      }
    }

    /* Final cleanup and halt. */
    fwupdater_isp_release_lines(self);
    fwupdater_shutdown_spi_hw(self);
    __halt();
  }
  return 0;
}

/* @k10d fwupdater_flash_user_companion @ 0x104682dc
 * name: verified (structural evidence: user-mode flash of companion MCU only, halts on success)
 * unit: 146_firmware_update
 * purpose:
 *   Executes the user-mode firmware update sequence for the companion MCU only:
 *   [1] Probe SD for C:\FWDC162C.BIN (companion image); return 0 if absent.
 *   [2] Allocate SDRAM staging pools, release old slots, notify self->notify_obj.
 *   [3] Load image from SD into SDRAM (_DAT_800042c0).
 *   [4] Fill model_id + running version, verify header markers (slot 1).
 *   [5] USER mode: enforce 32-bit version downgrade guard (fwupdater_check_version)
 *       + LCD YES/NO confirmation (fwupdater_confirm_prompt). FACTORY mode skips both.
 *   [6] Query companion MCU version via CPUCOM 'N' (fwupdater_poll_cpu_info),
 *       flash companion blocks (up to DAT_10547394=3 retries).
 *   [7] Call cleanup subroutine, deinit sub-object, __halt().
 * @end */
uint32_t fwupdater_flash_user_companion(FwUpdater *self)
{
  uint found;
  int ok;
  uint8_t file_size_buf[4];

  /* [1] Probe SD for C:\FWDC162C.BIN (companion image). */
  found = fwupdater_stat_user_companion(self, file_size_buf);
  if (found == 0) {
    return 0;
  }

  /* [2] Allocate SDRAM staging pools, release old slots, notify. */
  fwupdater_alloc_mem_pools(self);
  fwupdater_reset_spi_hw(self);
  fwupdater_isp_enter_wait(self, RAMFLASH_TARGET_COMPANION);
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->notify_obj);

  /* [3] Load image from SD into SDRAM. */
  ok = fwupdater_load_user_companion(self, _DAT_800042c0/*SDRAM*/);
  if (ok == 0) {
    fwupdater_draw_card_error(self, RAMFLASH_MODE_USER);
  } else {
    /* [4] Fill model_id + running version, verify header markers. */
    fwupdater_fill_model_and_version(self);
    ok = fwupdater_check_markers(self, FW_SECTION_COMPANION);
    if (ok == 0) {
      fwupdater_draw_fw_data_error(self, RAMFLASH_MODE_USER);
    } else {
      /* [5] USER mode: enforce version downgrade guard + LCD YES/NO confirmation. */
      ok = fwupdater_check_version(self, FW_SECTION_COMPANION);
      if (ok == 0) {
        fwupdater_draw_version_old_error(self, RAMFLASH_MODE_USER);
      } else {
        /* Release old object and prepare for flash. */
        fwupdater_isp_exit_wait(self, RAMFLASH_MODE_USER);
        fwupdater_configure_spi_hw(self);
        fwupdater_wait_rdy_high_a(self);

        /* [6] Query companion MCU version via CPUCOM 'N'. */
        ok = fwupdater_poll_cpu_info(self);
        if (ok == 0) {
          fwupdater_draw_com_err_cpu_info(self, RAMFLASH_MODE_USER);
        } else {
          /* LCD YES/NO confirmation + flash companion blocks. */
          ok = fwupdater_confirm_prompt(self, RAMFLASH_TARGET_COMPANION);
          if (ok != 0) {
            fwupdater_wait_rdy_low_a(self);
            ok = fwupdater_flash_companion_blocks(self, RAMFLASH_TARGET_COMPANION, RAMFLASH_MODE_USER);
            if (ok != 0) {
              /* [7] Call cleanup subroutine, deinit sub-object, halt. */
              fwupdater_shutdown_spi_hw(self);
              fwupdater_isp_pulse_rst(self);
              __halt();
            }
          }
        }
      }
    }
  }

  /* Final cleanup and halt. */
  fwupdater_isp_release_lines(self);
  fwupdater_shutdown_spi_hw(self);
  __halt();
}

/* @k10d fwupdater_flash_user_both @ 0x104683e2
 * name: verified (structural evidence: user-mode flash of both main + companion, halts on success)
 * unit: 146_firmware_update
 * purpose:
 *   Executes the full user-mode firmware update sequence for both main CPU and companion MCU:
 *   [1] Probe SD for C:\FWDC162B.BIN (both image); return 0 if absent.
 *   [2] Allocate SDRAM staging pools, release old slots, notify self->notify_obj.
 *   [3] Load image from SD into SDRAM (_DAT_800042c0).
 *   [4] Fill model_id + running version, verify header markers (slot 0 & 1).
 *   [5] USER mode: enforce 32-bit version downgrade guard (fwupdater_check_version)
 *       + LCD YES/NO confirmation (fwupdater_confirm_prompt). FACTORY mode skips both.
 *   [6] Query companion MCU version via CPUCOM 'N' (fwupdater_poll_cpu_info),
 *       flash companion blocks (up to DAT_10547394=3 retries).
 *   [7] Copy SRAM NOR flasher + rodata, jump to ramflash_8000067e(RAMFLASH_TARGET_BOTH, RAMFLASH_MODE_USER), __halt().
 * @end */
uint32_t fwupdater_flash_user_both(FwUpdater *self)
{
  uint found;
  int ok;
  uint8_t file_size_buf[4];

  /* [1] Probe SD for C:\FWDC162B.BIN (both image). */
  found = fwupdater_stat_user_both(self, file_size_buf);
  if (found != 0) {
    /* [2] Allocate SDRAM staging pools, release old slots, notify. */
    fwupdater_alloc_mem_pools(self);
    fwupdater_reset_spi_hw(self);
    fwupdater_isp_enter_wait(self, RAMFLASH_TARGET_BOTH);
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->notify_obj);

    /* [3] Load image from SD into SDRAM. */
    ok = fwupdater_load_user_both(self, _DAT_800042c0/*SDRAM*/);
    if (ok == 0) {
      fwupdater_draw_card_error(self, RAMFLASH_MODE_USER);
    } else {
      /* [4] Fill model_id + running version, verify header markers. */
      fwupdater_fill_model_and_version(self);
      ok = fwupdater_check_markers(self, FW_SECTION_MAIN);
      if ((ok == 0) || (ok = fwupdater_check_markers(self, FW_SECTION_COMPANION), ok == 0)) {
        fwupdater_draw_fw_data_error(self, RAMFLASH_MODE_USER);
      } else {
        /* [5] USER mode: enforce version downgrade guard + LCD YES/NO confirmation. */
        ok = fwupdater_check_version(self, FW_SECTION_MAIN);
        if ((ok == 0) || (ok = fwupdater_check_version(self, FW_SECTION_COMPANION), ok == 0)) {
          fwupdater_draw_version_old_error(self, RAMFLASH_MODE_USER);
        } else {
          /* Release old object and prepare for flash. */
          fwupdater_isp_exit_wait(self, RAMFLASH_MODE_USER);
          fwupdater_configure_spi_hw(self);
          fwupdater_wait_rdy_high_a(self);

          /* [6] Query companion MCU version via CPUCOM 'N'. */
          ok = fwupdater_poll_cpu_info(self);
          if (ok == 0) {
            fwupdater_draw_com_err_cpu_info(self, RAMFLASH_MODE_USER);
          } else {
            /* LCD YES/NO confirmation + flash companion blocks. */
            ok = fwupdater_confirm_prompt(self, RAMFLASH_TARGET_BOTH);
            if (ok != 0) {
              fwupdater_wait_rdy_low_a(self);
              ok = fwupdater_flash_companion_blocks(self, RAMFLASH_TARGET_BOTH, RAMFLASH_MODE_USER);
              if (ok != 0) {
                /* [7] Copy SRAM NOR flasher + rodata, jump to ramflash. */
                fwupdater_shutdown_spi_hw(self);
                fwupdater_isp_assert_wait(self);
                rtos_copy_564_bytes_to_sram();
                rtos_copy_rodata_to_sram_10008114();
                ramflash_8000067e(RAMFLASH_TARGET_BOTH, RAMFLASH_MODE_USER);
              }
            }
          }
        }
      }
    }

    /* Final cleanup and halt. */
    fwupdater_isp_release_lines(self);
    fwupdater_shutdown_spi_hw(self);
    __halt();
  }
  return 0;
}

/* @k10d fwupdater_flash_companion_blocks @ 0x1046851a
 * name: verified (structural evidence: retry loop for companion MCU block flash, up to DAT_10547394=3 attempts)
 * unit: 146_firmware_update
 * purpose:
 *   Flashes companion MCU firmware blocks with retry logic:
 *   [1] Loop up to FW_COMPANION_MAX_RETRIES (DAT_10547394=3) times.
 *   [2] Dispatch mode config sequence; if counter non-zero, reset sub-objects and clear +0x240.
 *   [3] Write 32 blocks; on failure, send config packets and return 0.
 *   [4] Wait for pointer flag clear, copy buffer block; on failure, send config commands and return 0.
 *   [5] Compare two SRAM blocks; on match, drain queue, send sequential command blocks, return 1.
 *   [6] On mismatch, increment counter and retry.
 * @end */
uint32_t fwupdater_flash_companion_blocks(FwUpdater *self, int target, int mode)
{
  int ok;
  int attempt;
  void *result;

  result = (void *)0x0;
  if (0 < DAT_10547394/*ROM*/) {
    do {
      /* [2] Dispatch mode config sequence. */
      fwupdater_draw_updating_banner(self, result, target, mode);
      if (0 < (int)result) {
        fwupdater_shutdown_spi_hw(self);
        fwupdater_isp_reset_cycle(self, mode);
        fwupdater_configure_spi_hw(self);
      }
      fwupdater_draw_erase_program(self, mode);

      /* [3] Write 32 blocks. */
      ok = fwupdater_write_companion_blocks(self, mode);
      if (ok == 0) {
        fwupdater_draw_com_err_update_data(self, mode);
        return 0;
      }
      fwupdater_draw_verify(self, mode);
      fwupdater_wait_rdy_high_b(self);

      /* [4] Copy buffer block. */
      attempt = fwupdater_read_companion_verify(self);
      if (attempt == 0) {
        fwupdater_draw_com_err_verify_data(self, mode);
        return 0;
      }

      /* [5] Compare two SRAM blocks. */
      ok = fwupdater_verify_companion_ram();
      if (ok != 0) {
        fwupdater_wait_rdy_low_b(self);
        fwupdater_draw_version_line(self, target, mode);
        return 1;
      }

      /* [6] Mismatch — increment counter and retry. */
      fwupdater_draw_cpu_verify_error(self, mode);
      result = (void *)((int)result + 1);
    } while ((int)result < DAT_10547394/*ROM*/);
  }
  return 0;
}

/* @k10d fwupdater_is_factory_mode @ 0x104685f4
 * name: verified (structural evidence: reads mode_flag_obj at +0x234, tests flag clear)
 * unit: 146_firmware_update
 * purpose:
 *   Returns nonzero if the FwUpdater's mode flag object indicates factory/update mode is
 *   active. The mode_flag_obj (at +0x234) is set during initialization from SRAM config
 *   table entry 0x7f; test_flag_clear returns true when the flag is in the "clear" state,
 *   which corresponds to the update-mode condition (0x4d = factory/update mode active).
 * @end */
uint fwupdater_is_factory_mode(FwUpdater *self)
{
  return (uint)gpio_pin_driver_is_low((const GpioPinDriver *)(const void *)self->mode_flag_obj);
}

/* @k10d fwupdater_is_cpucom_ready @ 0x10468608
 * name: verified (structural evidence: calls cpucom_spi_hw_read_status on cpucom_ctx at +0x240, which traces to test_flag_set(spi+0x14))
 * unit: 146_firmware_update
 * purpose:
 *   Tests whether the companion CPUCOM SPI channel flag is set, indicating the companion
 *   MCU is ready for firmware update. Traces: cpucom_spi_hw_read_status →
 *   call_subroutine_on_object_field → test_flag_set(*(void **)(spi + 0x14)).
 * @end */
uint32_t fwupdater_is_cpucom_ready(FwUpdater *self)
{
  return cpucom_spi_hw_read_status((CpucomSpiDriver *)(uintptr_t)((int)self->cpucom_ctx));
}

/* @k10d fwupdater_check_markers @ 0x1046861c
 * name: verified (structural evidence: model word via table 0x105a8008[section] must equal obj+0x254; three marker pairs via 0x105a8010 must be model*0x10001 followed by 0xA55A5AA5; then calls the word-sum check)
 * unit: 147_sram_integrity_check (unit names are model-proposed)
 * purpose:
 *   Integrity check of one loaded update-image section (param_2: 0 = main, 1 = control
 *   CPU): model word, then three (model*0x10001, 0xA55A5AA5) marker pairs, then the
 *   section word-sum (fwupdater_check_wordsum).
 * summary:
 *   VERIFIED: model word via table 0x105a8008[section] must equal obj+0x254; three marker
 *   pairs via 0x105a8010 must be model*0x10001 followed by 0xA55A5AA5; then calls the
 *   word-sum check
 * @end */
uint32_t fwupdater_check_markers(FwUpdater *self,int arg2)
{
  int iv1;
  bool bv2;
  int iv3;
  uint32_t uv4;
  int *piv5;
  
  bv2 = false;
  if (*(int *)(_DAT_800042c0/*SDRAM*/ + *(int *)(DAT_105a8008/*ROM*/ + arg2 * 4) * 2) ==
      (int)self->model_id) {
    bv2 = true;
    iv3 = arg2 * 0xc;
    iv1 = iv3 + 0xc;
    do {
      piv5 = (int *)(_DAT_800042c0/*SDRAM*/ + *(int *)(DAT_105a8010/*ROM*/ + iv3) * 2);
      if (*piv5 != (int)self->model_id * 0x10001) {
        bv2 = false;
        break;
      }
      if (piv5[1] != -0x5aa5a55b) {
        bv2 = false;
        break;
      }
      iv3 = iv3 + 4;
    } while (iv3 < iv1);
  }
  uv4 = 0;
  if (bv2) {
    uv4 = fwupdater_check_wordsum(self,arg2);
  }
  return uv4;
}

/* @k10d fwupdater_check_wordsum @ 0x1046869c
 * name: verified (structural evidence: passes if the word via 0x105a8028[section] is 0xFFFFFFFF; else 32-bit word sum over the range via 0x105a8030/0x105a8038[section] must be 0)
 * unit: 147_sram_integrity_check (unit names are model-proposed)
 * purpose:
 *   Word-sum check of one update-image section: the 32-bit sum over the section must be
 *   0. Skipped (passes) when the section's compensation word is 0xFFFFFFFF.
 * summary:
 *   VERIFIED: passes if the word via 0x105a8028[section] is 0xFFFFFFFF; else 32-bit word sum
 *   over the range via 0x105a8030/0x105a8038[section] must be 0
 * @end */
uint32_t fwupdater_check_wordsum(FwUpdater *self,int arg2)
{
  int iv1;
  int *piv2;
  uint uv3;
  uint32_t uv4;
  int iv5;
  
  iv5 = arg2 * 4;
  if (*(int *)(*(int *)(DAT_105a8028/*ROM*/ + iv5) * 2 + _DAT_800042c0/*SDRAM*/) == -1) {
    uv4 = 1;
  }
  else {
    uv3 = 0;
    piv2 = (int *)(*(int *)(DAT_105a8030/*ROM*/ + iv5) * 2 + _DAT_800042c0/*SDRAM*/);
    iv1 = 0;
    if (*(uint *)(DAT_105a8038/*ROM*/ + iv5) != 0) {
      do {
        iv1 = *piv2 + iv1;
        uv3 = uv3 + 1;
        piv2 = piv2 + 1;
      } while (uv3 < *(uint *)(DAT_105a8038/*ROM*/ + iv5));
    }
    if (iv1 == 0) {
      uv4 = 1;
    }
    else {
      uv4 = 0;
    }
  }
  return uv4;
}

/* @k10d fwupdater_check_version @ 0x104686f2
 * name: verified (structural evidence: section 0: obj+0x258 <= image word +0x1c (version word); section 1 always passes)
 * unit: 147_sram_integrity_check (unit names are model-proposed)
 * purpose:
 *   Downgrade guard: for the main section (param_2 = 0) the value at obj+0x258 (current
 *   version) must be <= the image version word at +0x1c. The control-CPU section
 *   (param_2 = 1) has no guard.
 * summary:
 *   VERIFIED: section 0: obj+0x258 <= image word +0x1c (version word); section 1 always
 *   passes
 * @end */
uint32_t fwupdater_check_version(FwUpdater *self,int arg2)
{
#ifdef K10D_CUSTOM_LVGL_LUA
  /* Custom firmware allows flashing any valid K10D image (including downgrade back to Stock 1.31);
   * model ID, image size, and 32-bit checksum guards still run unmodified. */
  (void)self;
  return (arg2 == 0 || arg2 == 1) ? 1u : 0u;
#else
  uint32_t uv1;
  
  uv1 = 0;
  if (arg2 == 0) {
    const volatile ushort *cur_p = (const volatile ushort *)&self->current_fw_version_hi;
    const volatile ushort *img_p = (const volatile ushort *)(_DAT_800042c0/*SDRAM*/ + 0x1c);
    uint cur_ver = ((uint)cur_p[0] << 16) | (uint)cur_p[1];
    uint img_ver = ((uint)img_p[0] << 16) | (uint)img_p[1];
    if (cur_ver <= img_ver) {
      uv1 = 1;
    }
  }
  else if (arg2 == 1) {
    uv1 = 1;
  }
  return uv1;
#endif
}

/* @k10d fwupdater_verify_companion_ram @ 0x1046872c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 147_sram_integrity_check (unit names are model-proposed)
 * @end */
uint32_t fwupdater_verify_companion_ram(void)
{
  int iv1;
  uint uv2;
  
  uv2 = 0;
  iv1 = 0;
  do {
    if (*(int *)(iv1 + _DAT_800042c0/*SDRAM*/ + 0x800000) != *(int *)(iv1 + _DAT_800042c0/*SDRAM*/ + 0x840000)) {
      return 0;
    }
    uv2 = uv2 + 1;
    iv1 = iv1 + 4;
  } while (uv2 < 0x10000);
  return 1;
}

/* @k10d fwupdater_confirm_prompt @ 0x10468764
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 147_sram_integrity_check (unit names are model-proposed)
 * purpose:
 *   Initializes an object, then polls its state in a loop until a specific condition is met
 *   or a timeout occurs.
 * summary:
 *   The function calls three initialization routines on param_1, then conditionally calls a
 *   setup routine based on param_2. It enters a loop that repeatedly calls
 *   fwupdater_poll_switch_info until it returns non-zero. Inside the loop, it checks
 *   several state bits at offset 0x210 of param_1 using helper functions. If the state
 *   changes, it updates the object via fwupdater_draw_yes_no. The loop exits
 *   when a specific state bit is set, returning the final state value.
 * @end */
int fwupdater_confirm_prompt(FwUpdater *self,int arg2)
{
  int iv1;
  int iv2;
  int iv3;
  int iv4;
  
  iv4 = 0;
  fwupdater_clear_screen(self);
  fwupdater_draw_title(self);
  fwupdater_draw_yes_no(self,0);
  iv3 = 0;
  if ((arg2 == 2) || (arg2 == 0)) {
    fwupdater_draw_dsp_versions(self,7,(uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1),0);
  }
  else if (arg2 == 1) {
    fwupdater_draw_cpu_versions(self,7,(uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1),0);
  }
  while( true ) {
    do {
      iv1 = fwupdater_poll_switch_info(self);
    } while (iv1 == 0);
    iv2 = (int)(uintptr_t)&self->cpucom_rx_ring;
    iv1 = cpucom_ring_test_cancel_key((CpucomRing *)(uintptr_t)iv2);
    if (iv1 != 0) break;
    iv1 = cpucom_ring_test_ok_edge((CpucomRing *)(uintptr_t)iv2);
    if (iv1 != 0) goto LAB_1046884e;
    iv1 = cpucom_ring_test_up_edge((CpucomRing *)(uintptr_t)iv2);
    if (iv1 == 0) {
      iv2 = cpucom_ring_test_down_edge((CpucomRing *)(uintptr_t)iv2);
      iv1 = iv3;
      if (iv2 != 0) {
        iv1 = 1;
        iv4 = iv3;
      }
    }
    else {
      iv1 = 0;
      iv4 = iv3;
    }
    iv3 = iv1;
    if (iv1 != iv4) {
      fwupdater_draw_yes_no(self,iv1);
    }
  }
  iv3 = 0;
LAB_1046884e:
  if (iv3 != 0) {
    fwupdater_clear_screen(self);
  }
  return iv3;
}

/* @k10d fwupdater_reset_spi_hw @ 0x10468866
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 147_sram_integrity_check (unit names are model-proposed)
 * purpose:
 *   Calls two helper functions on the objects stored at offsets 0x240 and 0x244 of the
 *   given structure.
 * summary:
 *   The function takes a single pointer argument and dereferences two fields at offsets
 *   0x240 and 0x244. It passes each dereferenced pointer to a separate callee
 *   (cpucom_spi_driver_reset_hw and cpucom_poll_timeout_reset_hw). The pattern
 *   suggests releasing, stopping, or deinitializing two sub-objects or resources held by
 *   the parent structure. The specific subsystem is not identifiable from the available
 *   information.
 * @end */
void fwupdater_reset_spi_hw(FwUpdater *self)
{
  cpucom_spi_driver_reset_hw((CpucomSpiDriver *)(uintptr_t)(*(void **)((int)(int)self + 0x240)));
  cpucom_poll_timeout_reset_hw((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)(int)self + 0x244)));
  return;
}

/* @k10d fwupdater_shutdown_spi_hw @ 0x1046888e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 147_sram_integrity_check (unit names are model-proposed)
 * purpose:
 *   Reads a 32-bit value from offset 0x240 of the object in param_1 and passes it to
 *   cpucom_spi_driver_shutdown_hw.
 * summary:
 *   This is a one-line wrapper that extracts a field at offset 0x240 from the structure
 *   pointed to by param_1 and forwards it as the sole argument to
 *   cpucom_spi_driver_shutdown_hw. No other side effects or state changes are visible in
 *   this function. The role of the field and the callee is not determinable from the
 *   provided information.
 * @end */
void fwupdater_shutdown_spi_hw(FwUpdater *self)
{
  cpucom_spi_driver_shutdown_hw((CpucomSpiDriver *)self->cpucom_ctx);
  return;
}

/* @k10d fwupdater_configure_spi_hw @ 0x104688a2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 147_sram_integrity_check (unit names are model-proposed)
 * purpose:
 *   Passes the pointer at offset 0x240 of param_1 to cpucom_spi_driver_configure_hw with a
 *   zero argument.
 * summary:
 *   The function dereferences param_1 at offset 0x240 and calls cpucom_spi_driver_configure_hw
 *   with that value and 0. It acts as a thin wrapper around cpucom_spi_driver_configure_hw for
 *   a specific object field. No other side effects are visible in the pseudocode.
 * @end */
void fwupdater_configure_spi_hw(FwUpdater *self)
{
  cpucom_spi_driver_configure_hw((CpucomSpiDriver *)(uintptr_t)(*(void **)((int)(int)self + 0x240)), 0);
  return;
}

/* @k10d fwupdater_poll_cpu_info @ 0x104688b8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Polls a counter until zero, then queries an object state and conditionally updates a
 *   field.
 * summary:
 *   The function first calls cpucom_spi_req_is_low in a loop until it returns 0,
 *   effectively waiting for a condition or draining a queue. It then constructs a local
 *   structure with pointers to the input object and stack variables, and calls
 *   cpucom_spi_transaction with the object's field at offset 0x240. If the return value
 *   matches a specific constant and a local flag is 'N', it calls copy_bytes_unaligned to
 *   write data to the object at offset 0x205. The function returns 1 if this conditional
 *   update occurs, otherwise 0.
 * @end */
uint32_t fwupdater_poll_cpu_info(FwUpdater *self)
{
  int iv1;
  uint32_t status;
  uint32_t uv2;
  int *piv3;
  /* stock frame offsets 0x28..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_28[3];
    uint8_t pad_0_[12];
    uint32_t uStack_10;
    uint8_t pad_1_[3];
    char cStack_9;
  } frame_;
  piv3 = (int *)frame_.auStack_28;
  iv1 = cpucom_spi_req_is_low((CpucomSpiDriver *)self->cpucom_ctx);
  uv2 = 0;
  while (iv1 != 0) {
    iv1 = cpucom_spi_req_is_low((CpucomSpiDriver *)self->cpucom_ctx);
  }
  frame_.cStack_9 = '\0';
  frame_.uStack_10 = 0;
  iv1 = *(int *)((int)(int)self + 0x240);
  *piv3 = (int)&frame_.cStack_9;
  piv3[1] = (int)(uintptr_t)self->cpucom_rx_buf;
  piv3[2] = (int)&frame_.uStack_10;
  status = cpucom_spi_transaction((CpucomSpiDriver *)(uintptr_t)(iv1), 0, self->cpucom_tx_buf, 0, (uint8_t *)*piv3, (uint8_t *)(uintptr_t)(piv3[1]), (uint *)piv3[2]);
  if ((status == _DAT_105a7ce8/*ROM*/) && (frame_.cStack_9 == 'N')) {
    uv2 = 1;
    copy_bytes_unaligned(&self->fw_version, (const void *)self->cpucom_rx_buf, 0x4e, frame_.uStack_10);
  }
  return uv2;
}

/* @k10d fwupdater_poll_switch_info @ 0x1046894c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Polls a queue until empty, then processes a single character event and conditionally
 *   updates state.
 * summary:
 *   The function first calls cpucom_spi_req_is_low in a loop to drain a queue or buffer
 *   associated with param_1+0x240. It then sets up a local structure with pointers to a
 *   character flag and a counter, and calls cpucom_spi_transaction with this structure and
 *   other parameters from param_1. If cpucom_spi_transaction returns a specific value
 *   (DAT_105a7ce8) and the character flag is set to 'A', it calls copy_bytes_to_ring_slot
 *   to update state at param_1+0x210 and returns 1, otherwise it returns 0.
 * @end */
uint32_t fwupdater_poll_switch_info(FwUpdater *self)
{
  int iv1;
  uint32_t status;
  uint32_t uv2;
  int *piv3;
  /* stock frame offsets 0x28..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_28[3];
    uint8_t pad_0_[12];
    uint32_t uStack_10;
    uint8_t pad_1_[3];
    char cStack_9;
  } frame_;
  piv3 = (int *)frame_.auStack_28;
  iv1 = cpucom_spi_req_is_low((CpucomSpiDriver *)self->cpucom_ctx);
  uv2 = 0;
  while (iv1 != 0) {
    iv1 = cpucom_spi_req_is_low((CpucomSpiDriver *)self->cpucom_ctx);
  }
  frame_.cStack_9 = '\0';
  frame_.uStack_10 = 0;
  iv1 = *(int *)((int)(int)self + 0x240);
  *piv3 = (int)&frame_.cStack_9;
  piv3[1] = (int)(uintptr_t)self->cpucom_rx_buf;
  piv3[2] = (int)&frame_.uStack_10;
  status = cpucom_spi_transaction((CpucomSpiDriver *)(uintptr_t)(iv1), 0, self->cpucom_tx_buf, 0, (uint8_t *)*piv3, (uint8_t *)(uintptr_t)(piv3[1]), (uint *)piv3[2]);
  if ((status == _DAT_105a7ce8/*ROM*/) && (frame_.cStack_9 == 'A')) {
    uv2 = 1;
    cpucom_ring_push(&self->cpucom_rx_ring, (const void *)self->cpucom_rx_buf, 0x41, frame_.uStack_10);
  }
  return uv2;
}

/* @k10d fwupdater_write_companion_blocks @ 0x104689e0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Iterates up to 32 times, calling a write helper with an incrementing offset and
 *   checking the result.
 * summary:
 *   The function loops 0x20 times, calling fwupdater_draw_progress_step with an
 *   incrementing index and param_2. It then calls cpucom_poll_timeout_rst_high and drains
 *   a queue via cpucom_poll_timeout_rdy_is_low. It calls cpucom_spi_write_block with a
 *   base pointer from param_1+0x240, a constant 0xf0, a running offset starting at
 *   _DAT_800042c0+0x800000, and length 0x2000. If the result does not match _DAT_105a7ce8,
 *   it returns 0. Otherwise it calls cpucom_poll_timeout_rst_low, drains another queue via
 *   cpucom_poll_timeout_rdy_is_high, and increments the offset by 0x2000. Returns 1 on
 *   success.
 * @end */
int fwupdater_write_companion_blocks(FwUpdater *self,int arg2)
{
  int iv1;
  uint uv2;
  int iv3;
  int iv4;
  
  iv3 = 1;
  iv4 = _DAT_800042c0/*SDRAM*/ + 0x800000;
  uv2 = 0;
  do {
    fwupdater_draw_progress_step(self,uv2,arg2);
    cpucom_poll_timeout_rst_high((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)(int)self + 0x244)));
    iv1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)self->release_obj);
    while (iv1 != 0) {
      iv1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)self->release_obj);
    }
    iv1 = cpucom_spi_write_block((CpucomSpiDriver *)self->cpucom_ctx, 0xf0, (const uint8_t *)(uintptr_t)(iv4), 0x2000);
    if (iv1 != (int)_DAT_105a7ce8/*ROM*/) {
      iv3 = 0;
    }
    cpucom_poll_timeout_rst_low((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)(int)self + 0x244)));
    if (iv3 != 0) {
      iv1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)self->release_obj);
      while (iv1 != 0) {
        iv1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)self->release_obj);
      }
      iv4 = iv4 + 0x2000;
    }
    uv2 = uv2 + 1;
  } while ((uv2 < 0x20) && (iv3 != 0));
  return iv3;
}

/* @k10d fwupdater_read_companion_verify @ 0x10468aba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * @end */
bool fwupdater_read_companion_verify(FwUpdater *self)
{
  int iv1;
  
  iv1 = cpucom_spi_req_is_low((CpucomSpiDriver *)self->cpucom_ctx);
  while (iv1 != 0) {
    iv1 = cpucom_spi_req_is_low((CpucomSpiDriver *)self->cpucom_ctx);
  }
  iv1 = cpucom_spi_read_block((CpucomSpiDriver *)self->cpucom_ctx, 0xf0, (uint8_t *)(uintptr_t)(_DAT_800042c0/*SDRAM*/ + 0x840000), 0x40000);
  return iv1 == (int)_DAT_105a7ce8/*ROM*/;
}

/* @k10d fwupdater_isp_enter_wait @ 0x10468b26
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Deactivates an object by calling conditional and unconditional helpers on its fields,
 *   then waits for a status field to clear.
 * summary:
 *   The function takes an object pointer and a flag. If the flag is zero, it calls
 *   cpucom_spi_hw_op_18_a on the object's field at offset 0x240; otherwise
 *   it calls cpucom_spi_hw_op_18_b on the same field. It then
 *   unconditionally calls cpucom_spi_cs_assert on that field and
 *   cpucom_poll_timeout_rst_high on the field at offset 0x244. Finally, it enters a busy-
 *   wait loop calling cpucom_poll_timeout_rdy_is_low on the 0x244 field until it returns
 *   zero. The specific subsystem is not identifiable from the available information.
 * @end */
void fwupdater_isp_enter_wait(FwUpdater *self,int arg2)
{
  int iv1;
  
  if (arg2 == 0) {
    cpucom_spi_hw_op_18_a((CpucomSpiDriver *)self->cpucom_ctx);
  }
  else {
    cpucom_spi_hw_op_18_b((CpucomSpiDriver *)self->cpucom_ctx);
  }
  cpucom_spi_cs_assert((CpucomSpiDriver *)self->cpucom_ctx);
  cpucom_poll_timeout_rst_high((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)(int)self + 0x244)));
  iv1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)self->release_obj);
  while (iv1 != 0) {
    iv1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)self->release_obj);
  }
  return;
}

/* @k10d fwupdater_isp_enter_timeout @ 0x10468b8e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Deactivates an object by calling conditional and unconditional helpers, then waits for
 *   a status flag to clear.
 * summary:
 *   The function branches on param_2 to call either cpucom_spi_hw_op_18_a or
 *   cpucom_spi_hw_op_18_b on a pointer at offset 0x240 of param_1. It then
 *   calls cpucom_spi_cs_assert, cpucom_poll_timeout_rst_high, and
 *   fwupdater_timer_start_ms. A loop follows that repeatedly checks a value from
 *   cpucom_poll_timeout_rdy_is_low and calls fwupdater_timer_expired until the
 *   condition is met, finally calling fwupdater_timer_stop. The specific
 *   subsystem is not identifiable from the provided callees.
 * @end */
void fwupdater_isp_enter_timeout(FwUpdater *self,int arg2)
{
  int iv1;
  
  if (arg2 == 0) {
    cpucom_spi_hw_op_18_a((CpucomSpiDriver *)self->cpucom_ctx);
  }
  else {
    cpucom_spi_hw_op_18_b((CpucomSpiDriver *)self->cpucom_ctx);
  }
  cpucom_spi_cs_assert((CpucomSpiDriver *)self->cpucom_ctx);
  cpucom_poll_timeout_rst_high((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)(int)self + 0x244)));
  fwupdater_timer_start_ms(self,10);
  iv1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)self->release_obj);
  while ((iv1 != 0 && (iv1 = fwupdater_timer_expired(self), iv1 == 0))) {
    iv1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)self->release_obj);
  }
  fwupdater_timer_stop(self);
  return;
}

/* @k10d fwupdater_isp_exit_wait @ 0x10468c1a
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Releases two sub-objects at offsets 0x240 and 0x244, waiting for the second to become
 *   idle before finalizing.
 * summary:
 *   The function calls cpucom_spi_cs_deassert on the pointer at param_1+0x240, then
 *   conditionally calls cpucom_spi_hw_op_18_a or
 *   cpucom_spi_hw_op_18_b based on param_2. It then calls
 *   cpucom_poll_timeout_rst_low on the pointer at param_1+0x244 and loops calling
 *   cpucom_poll_timeout_rdy_is_high until it returns 0, suggesting a wait-for-idle or drain
 *   operation. Finally, it calls cpucom_spi_hw_op_18_a again on the first
 *   sub-object. The pattern suggests a cleanup or deactivation sequence for a composite
 *   object with two components.
 * @end */
void fwupdater_isp_exit_wait(FwUpdater *self,int arg2)
{
  int iv1;
  
  cpucom_spi_cs_deassert((CpucomSpiDriver *)(uintptr_t)(*(void **)((int)self + 0x240)));
  if (arg2 == 1) {
    cpucom_spi_hw_op_18_a((CpucomSpiDriver *)self->cpucom_ctx);
  }
  else {
    cpucom_spi_hw_op_18_b((CpucomSpiDriver *)self->cpucom_ctx);
  }
  cpucom_poll_timeout_rst_low((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)self + 0x244)));
  iv1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)self->release_obj);
  while (iv1 != 0) {
    iv1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)self->release_obj);
  }
  cpucom_spi_hw_op_18_a((CpucomSpiDriver *)self->cpucom_ctx);
  return;
}

/* @k10d fwupdater_isp_exit_timeout @ 0x10468c92
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Performs a state transition on an object by calling a sequence of helper functions on
 *   its sub-objects and polling a status field.
 * summary:
 *   The function takes an object pointer (param_1) and a mode flag (param_2). It calls
 *   cpucom_spi_cs_deassert on the sub-object at offset 0x240, then conditionally calls
 *   cpucom_spi_hw_op_18_a or cpucom_spi_hw_op_18_b based on
 *   param_2. It then calls cpucom_poll_timeout_rst_low on the sub-object at offset 0x244,
 *   followed by fwupdater_timer_start_ms with a constant argument. It enters a
 *   loop polling cpucom_poll_timeout_rdy_is_high on the 0x244 sub-object until a condition
 *   is met, calling fwupdater_timer_expired in the loop body. Finally, it calls
 *   fwupdater_timer_stop and cpucom_spi_hw_op_18_a before
 *   returning. The specific camera subsystem is not identifiable from the available
 *   information.
 * @end */
void fwupdater_isp_exit_timeout(FwUpdater *self,int arg2)
{
  int iv1;
  
  cpucom_spi_cs_deassert((CpucomSpiDriver *)(uintptr_t)(*(void **)((int)self + 0x240)));
  if (arg2 == 1) {
    cpucom_spi_hw_op_18_a((CpucomSpiDriver *)self->cpucom_ctx);
  }
  else {
    cpucom_spi_hw_op_18_b((CpucomSpiDriver *)self->cpucom_ctx);
  }
  cpucom_poll_timeout_rst_low((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)self + 0x244)));
  fwupdater_timer_start_ms(self,10);
  iv1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)self->release_obj);
  while ((iv1 != 0 && (iv1 = fwupdater_timer_expired(self), iv1 == 0))) {
    iv1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)self->release_obj);
  }
  fwupdater_timer_stop(self);
  cpucom_spi_hw_op_18_a((CpucomSpiDriver *)self->cpucom_ctx);
  return;
}

/* @k10d fwupdater_wait_rdy_high_a @ 0x10468d2e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper on a pointer at offset 0x244, then polls another helper until it returns
 *   zero.
 * summary:
 *   The function dereferences param_1 + 0x244 and passes that pointer to
 *   cpucom_poll_timeout_rst_high. It then enters a loop calling
 *   cpucom_poll_timeout_rdy_is_low on the same pointer until the return value is 0. The
 *   specific roles of the callees and the data at offset 0x244 are unknown, so the
 *   operation is described mechanically as a wait/poll loop on a derived pointer.
 * @end */
void fwupdater_wait_rdy_high_a(FwUpdater *self)
{
  int iv1;
  
  cpucom_poll_timeout_rst_high((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)(int)self + 0x244)));
  iv1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)self->release_obj);
  while (iv1 != 0) {
    iv1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)self->release_obj);
  }
  return;
}

/* @k10d fwupdater_wait_rdy_high_timeout @ 0x10468d6c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Resets a sub-object, waits in a loop until a status check reports completion, then
 *   finalizes the parent object.
 * summary:
 *   The function operates on an object passed in param_1. It first calls
 *   cpucom_poll_timeout_rst_high on a pointer stored at offset 0x244 of the object, then
 *   calls fwupdater_timer_start_ms with the object and the constant 10. It
 *   enters a loop that repeatedly calls cpucom_poll_timeout_rdy_is_low on the 0x244 sub-
 *   object and fwupdater_timer_expired on the main object until a condition is met.
 *   Finally, it calls fwupdater_timer_stop on the object. The specific subsystem
 *   is not identifiable from the available callee names.
 * @end */
void fwupdater_wait_rdy_high_timeout(FwUpdater *self)
{
  int iv1;
  
  cpucom_poll_timeout_rst_high((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)(int)self + 0x244)));
  fwupdater_timer_start_ms(self,10);
  iv1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)self->release_obj);
  while ((iv1 != 0 && (iv1 = fwupdater_timer_expired(self), iv1 == 0))) {
    iv1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)self->release_obj);
  }
  fwupdater_timer_stop(self);
  return;
}

/* @k10d fwupdater_wait_rdy_low_a @ 0x10468dce
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls a reset helper on a sub-object then polls a getter until it returns zero.
 * summary:
 *   The function takes a parent object pointer, dereferences the field at offset 0x244 to
 *   get a sub-object, and passes it to cpucom_poll_timeout_rst_low. It then enters a loop
 *   calling cpucom_poll_timeout_rdy_is_high on the same sub-object until the return value
 *   is 0. The specific roles of the sub-object and the two helper functions are unknown,
 *   but the pattern is a standard wait-for-condition loop.
 * @end */
void fwupdater_wait_rdy_low_a(FwUpdater *self)
{
  int iv1;
  
  cpucom_poll_timeout_rst_low((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)(int)self + 0x244)));
  iv1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)self->release_obj);
  while (iv1 != 0) {
    iv1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)self->release_obj);
  }
  return;
}

/* @k10d fwupdater_wait_rdy_low_timeout @ 0x10468e0c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Resets a sub-object, waits in a loop for a status flag to clear, then finalizes the
 *   parent object.
 * summary:
 *   The function takes a parent object pointer and operates on a sub-object located at
 *   offset 0x244. It first calls cpucom_poll_timeout_rst_low on the sub-object, then calls
 *   fwupdater_timer_start_ms on the parent with argument 10. It enters a loop
 *   checking a status value from cpucom_poll_timeout_rdy_is_high on the sub-object; if the
 *   status is non-zero, it calls fwupdater_timer_expired on the parent and re-
 *   checks the status until it becomes zero. Finally, it calls
 *   fwupdater_timer_stop on the parent. The specific subsystem is not
 *   identifiable from the available information.
 * @end */
void fwupdater_wait_rdy_low_timeout(FwUpdater *self)
{
  int iv1;
  
  cpucom_poll_timeout_rst_low((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)(int)self + 0x244)));
  fwupdater_timer_start_ms(self,10);
  iv1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)self->release_obj);
  while ((iv1 != 0 && (iv1 = fwupdater_timer_expired(self), iv1 == 0))) {
    iv1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)self->release_obj);
  }
  fwupdater_timer_stop(self);
  return;
}

/* @k10d fwupdater_isp_assert_wait @ 0x10468e6e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls four helper functions on fields at offsets 0x240 and 0x244 of the object passed
 *   in param_1.
 * summary:
 *   The function takes a pointer to an object and invokes
 *   cpucom_spi_hw_op_18_a and cpucom_spi_cs_assert on the integer at
 *   offset 0x240. It then calls cpucom_poll_timeout_rst_high on the pointer at offset
 *   0x244, followed by a loop that repeatedly calls cpucom_poll_timeout_rdy_is_low on the
 *   same pointer until it returns zero. The callees are not named, so the specific
 *   subsystem or resource being managed is not determinable from the provided information.
 * @end */
void fwupdater_isp_assert_wait(FwUpdater *self)
{
  int iv1;
  
  cpucom_spi_hw_op_18_a((CpucomSpiDriver *)self->cpucom_ctx);
  cpucom_spi_cs_assert((CpucomSpiDriver *)self->cpucom_ctx);
  cpucom_poll_timeout_rst_high((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)(int)self + 0x244)));
  iv1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)self->release_obj);
  while (iv1 != 0) {
    iv1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)self->release_obj);
  }
  return;
}

/* @k10d fwupdater_isp_assert_timeout @ 0x10468ec8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Initializes object fields, calls a helper with constant 10, and waits in a loop until a
 *   status check returns non-zero.
 * summary:
 *   The function takes a pointer to an object and calls three initialization or setup
 *   functions on fields at offsets 0x240 and 0x244. It then calls
 *   fwupdater_timer_start_ms with the object and the integer 10. A while loop
 *   repeatedly calls cpucom_poll_timeout_rdy_is_low on the field at 0x244 and
 *   fwupdater_timer_expired on the object, continuing as long as the result of
 *   cpucom_poll_timeout_rdy_is_low is non-zero and fwupdater_timer_expired returns
 *   zero. Finally, it calls fwupdater_timer_stop on the object. The specific
 *   subsystem is not identifiable from the provided callees.
 * @end */
void fwupdater_isp_assert_timeout(FwUpdater *self)
{
  int iv1;
  
  cpucom_spi_hw_op_18_a((CpucomSpiDriver *)self->cpucom_ctx);
  cpucom_spi_cs_assert((CpucomSpiDriver *)self->cpucom_ctx);
  cpucom_poll_timeout_rst_high((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)(int)self + 0x244)));
  fwupdater_timer_start_ms(self,10);
  iv1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)self->release_obj);
  while ((iv1 != 0 && (iv1 = fwupdater_timer_expired(self), iv1 == 0))) {
    iv1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)self->release_obj);
  }
  fwupdater_timer_stop(self);
  return;
}

/* @k10d fwupdater_isp_pulse_rst @ 0x10468f46
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls a sequence of six helper functions on the sub-object pointer stored at offset
 *   0x240 of the input object.
 * summary:
 *   The function takes a pointer to a parent object and extracts two sub-object pointers
 *   from offsets 0x240 and 0x244. It calls cpucom_spi_hw_op_18_a and
 *   cpucom_spi_cs_deassert on the first sub-object, then calls
 *   cpucom_poll_timeout_rst_high on the second. It then enters two polling loops,
 *   repeatedly calling cpucom_poll_timeout_rdy_is_low and cpucom_poll_timeout_rdy_is_high
 *   on the second sub-object until they return zero. Finally, it calls
 *   cpucom_poll_timeout_rst_low on the second sub-object. The pattern suggests a shutdown or
 *   cleanup sequence for a hardware module or driver state, possibly waiting for operations
 *   to complete before finalizing.
 * @end */
void fwupdater_isp_pulse_rst(FwUpdater *self)
{
  int iv1;
  
  cpucom_spi_hw_op_18_a((CpucomSpiDriver *)self->cpucom_ctx);
  cpucom_spi_cs_deassert((CpucomSpiDriver *)(uintptr_t)(*(void **)((int)(int)self + 0x240)));
  cpucom_poll_timeout_rst_high((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)(int)self + 0x244)));
  iv1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)self->release_obj);
  while (iv1 != 0) {
    iv1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)self->release_obj);
  }
  cpucom_poll_timeout_rst_low((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)(int)self + 0x244)));
  iv1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)self->release_obj);
  while (iv1 != 0) {
    iv1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)self->release_obj);
  }
  return;
}

/* @k10d fwupdater_isp_reset_cycle @ 0x10468fd2
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Resets two sub-objects at offsets 0x240 and 0x244 of a parent structure by calling
 *   their init and drain helpers.
 * summary:
 *   The function takes a parent object pointer and a flag. It calls a sequence of helper
 *   functions on the sub-object at offset 0x240, then calls a helper on the sub-object at
 *   offset 0x244 and loops calling another helper until it returns zero. It repeats a
 *   similar pattern for the second sub-object. The flag param_2 controls whether an
 *   additional helper is called on the first sub-object. All callees are unknown, so the
 *   specific subsystem is not identifiable.
 * @end */
void fwupdater_isp_reset_cycle(FwUpdater *self,int arg2)
{
  int iv1;
  
  cpucom_spi_hw_op_18_b((CpucomSpiDriver *)self->cpucom_ctx);
  cpucom_spi_cs_assert((CpucomSpiDriver *)self->cpucom_ctx);
  cpucom_poll_timeout_rst_high((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)(int)self + 0x244)));
  iv1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)self->release_obj);
  while (iv1 != 0) {
    iv1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)self->release_obj);
  }
  cpucom_spi_cs_deassert((CpucomSpiDriver *)(uintptr_t)(*(void **)((int)(int)self + 0x240)));
  if (arg2 == 1) {
    cpucom_spi_hw_op_18_a((CpucomSpiDriver *)self->cpucom_ctx);
  }
  cpucom_poll_timeout_rst_low((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)(int)self + 0x244)));
  iv1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)self->release_obj);
  while (iv1 != 0) {
    iv1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)self->release_obj);
  }
  cpucom_spi_hw_op_18_a((CpucomSpiDriver *)self->cpucom_ctx);
  return;
}

/* @k10d fwupdater_wait_rdy_high_b @ 0x1046908e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper on a pointer field, then polls another helper until it returns zero.
 * summary:
 *   The function takes an object pointer, dereferences the field at offset 0x244, and
 *   passes it to cpucom_poll_timeout_rst_high. It then enters a loop calling
 *   cpucom_poll_timeout_rdy_is_low on the same field until the return value is zero. The
 *   specific roles of the callees and the field are unknown, so the operation is described
 *   mechanically as a wait/poll loop on a derived value.
 * @end */
void fwupdater_wait_rdy_high_b(FwUpdater *self)
{
  int iv1;
  
  cpucom_poll_timeout_rst_high((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)(int)self + 0x244)));
  iv1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)self->release_obj);
  while (iv1 != 0) {
    iv1 = cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)self->release_obj);
  }
  return;
}

/* @k10d fwupdater_wait_rdy_low_b @ 0x104690cc
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls a reset helper on the object at offset 0x244, then loops calling a pop helper
 *   until it returns zero.
 * summary:
 *   The function takes an object pointer in param_1 and operates on the pointer stored at
 *   offset 0x244. It first calls cpucom_poll_timeout_rst_low with that pointer, then
 *   repeatedly calls cpucom_poll_timeout_rdy_is_high with the same pointer until the return
 *   value is zero. This pattern is consistent with resetting a queue or list and then
 *   draining all remaining entries. The specific subsystem is not identifiable from the
 *   available information.
 * @end */
void fwupdater_wait_rdy_low_b(FwUpdater *self)
{
  int iv1;
  
  cpucom_poll_timeout_rst_low((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)self + 0x244)));
  iv1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)self->release_obj);
  while (iv1 != 0) {
    iv1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)self->release_obj);
  }
  return;
}

/* @k10d fwupdater_isp_release_lines @ 0x1046910a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Initializes a subsystem, waits for a status flag to clear, then performs cleanup.
 * summary:
 *   The function takes a pointer to a state structure and accesses fields at offsets 0x240
 *   and 0x244. It calls cpucom_spi_cs_assert and cpucom_poll_timeout_rst_low on these
 *   fields, then polls cpucom_poll_timeout_rdy_is_high in a loop until it returns zero.
 *   Finally, it calls cpucom_spi_cs_deassert and cpucom_spi_hw_op_18_a,
 *   likely to release or finalize the subsystem state.
 * @end */
void fwupdater_isp_release_lines(FwUpdater *self)
{
  int iv1;
  
  cpucom_spi_cs_assert((CpucomSpiDriver *)self->cpucom_ctx);
  cpucom_poll_timeout_rst_low((CpucomPollTimeout *)(uintptr_t)(*(void **)((int)(int)self + 0x244)));
  iv1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)self->release_obj);
  while (iv1 != 0) {
    iv1 = cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)self->release_obj);
  }
  cpucom_spi_cs_deassert((CpucomSpiDriver *)(uintptr_t)(*(void **)((int)(int)self + 0x240)));
  cpucom_spi_hw_op_18_a((CpucomSpiDriver *)self->cpucom_ctx);
  return;
}

/* @k10d fwupdater_draw_title @ 0x10469172
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper passing param_1, zero, an incremented global, a code pointer, and 7.
 * summary:
 *   The function is a thin wrapper that invokes fwupdater_draw_text_default with five
 *   arguments. The third argument is the value of global DAT_800042d0 incremented by one
 *   and cast to uint. The fourth argument is the address 0x105a808c, likely a function
 *   pointer or data structure in ROM. The fifth argument is the constant 7. No other
 *   operations are performed.
 * @end */
void fwupdater_draw_title(FwUpdater *self)
{
  fwupdater_draw_text_default(self,0,(uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1),&DAT_105a808c/*ROM*/,7);
  return;
}

/* @k10d fwupdater_draw_yes_no @ 0x1046919e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * @end */
void fwupdater_draw_yes_no(FwUpdater *self,int arg2)
{
  short sv1;
  uint16_t uv2;
  uint16_t uv3;
  uint16_t *puh4;
  uint32_t auStackY_1c[2];   /* grown: written through an alias up to +8 */
  
  
  puh4 = (uint16_t *)auStackY_1c;
  if (arg2 == 0) {
    uv2 = 0xff;
    uv3 = 2;
  }
  else {
    uv2 = 2;
    uv3 = 0xff;
  }
  fwupdater_draw_text_color(self,3,(uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 3),(void *)&DAT_105a809c/*ROM*/,7,uv2);
  sv1 = _DAT_800042d0/*SDRAM*/;
  puh4[1] = 7;
  puh4[3] = uv3;
  fwupdater_draw_text_color(self,4,(uint)(ushort)(sv1 + 3),(void *)&DAT_105a80a4/*ROM*/,puh4[1],
               puh4[3]);
  return;
}

/* @k10d fwupdater_draw_dsp_versions @ 0x10469204
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Writes multiple parameter blocks to a target object using two helper functions based on
 *   a mode flag.
 * summary:
 *   The function branches on param_4. If 1, it calls fwupdater_draw_text_default and
 *   fwupdater_draw_formatted_text multiple times with specific offsets from param_3
 *   and values from param_1 and global DAT_800042c0. If not 1, it performs a similar
 *   sequence with different offsets and lengths. It appears to be configuring a set of
 *   parameters, possibly related to exposure or sensor settings given the context of the
 *   K10D firmware, but the specific subsystem is not definitively identified by the callees
 *   alone.
 * @end */
void fwupdater_draw_dsp_versions(FwUpdater *self,int arg2,int arg3,int arg4)
{
  ushort uv1;
  uint16_t uv2;
  uint uv3;
  uint uv4;
  uint uv5;
  uint uv6;
  uint uv7;
  uint uv8;
  uint32_t *puv9;
  uint32_t *puv10;
  uint32_t auStackY_44[2];   /* grown: written through an alias up to +8 */
  
  puv9 = (uint32_t *)auStackY_44;
  puv10 = (uint32_t *)auStackY_44;
  uv3 = (uint)*(ushort *)(_DAT_800042c0/*SDRAM*/ + 0x1c);
  if (arg4 == 1) {
    fwupdater_draw_text_default(self,arg2,arg3,&DAT_105a80ac/*ROM*/,3);
    *(uint16_t *)((int)puv9 + 2) = 2;
    fwupdater_draw_text_default(self,arg2,arg3 + 9U & 0xffff,&DAT_105a80b8/*ROM*/,
                 *(uint16_t *)((int)puv9 + 2));
    uv4 = arg3 + 0xcU & 0xffff;
    *(uint16_t *)((int)puv9 + 2) = 3;
    fwupdater_draw_text_default(self,arg2,uv4,&DAT_105a80bc/*ROM*/,*(uint16_t *)((int)puv9 + 2));
    uv8 = arg2 + 1U & 0xffff;
    *(uint16_t *)((int)puv9 + 2) = 2;
    fwupdater_draw_text_default(self,uv8,arg3,&DAT_105a80c8/*ROM*/,*(uint16_t *)((int)puv9 + 2));
    uv1 = self->current_fw_version_hi;
    *puv9 = (uintptr_t)(&DAT_105a80d8/*ROM*/);
    *(uint16_t *)((int)puv9 + 6) = 2;
    fwupdater_draw_formatted_text(self,uv8,uv4,(void *)((int)(uint)uv1 >> 8),(char *)*puv9,
                 *(uint16_t *)((int)puv9 + 6));
    uv5 = arg3 + 0xeU & 0xffff;
    uv2 = self->current_fw_version_hi;
    *puv9 = (uintptr_t)(&DAT_105a80dc/*ROM*/);
    *(uint16_t *)((int)puv9 + 6) = 2;
    fwupdater_draw_formatted_text(self,uv8,uv5,(void *)(uint)(byte)uv2,(char *)*puv9,
                 *(uint16_t *)((int)puv9 + 6));
    uv6 = arg3 + 0x11U & 0xffff;
    uv1 = self->current_fw_version_lo;
    *puv9 = (uintptr_t)(&DAT_105a80e4/*ROM*/);
    *(uint16_t *)((int)puv9 + 6) = 2;
    fwupdater_draw_formatted_text(self,uv8,uv6,(void *)((int)(uint)uv1 >> 8),(char *)*puv9,
                 *(uint16_t *)((int)puv9 + 6));
    uv7 = arg3 + 0x14U & 0xffff;
    uv2 = self->current_fw_version_lo;
    *puv9 = (uintptr_t)(&DAT_105a80ec/*ROM*/);
    *(uint16_t *)((int)puv9 + 6) = 2;
    fwupdater_draw_formatted_text(self,uv8,uv7,(void *)(uint)(byte)uv2,(char *)*puv9,
                 *(uint16_t *)((int)puv9 + 6));
    uv8 = arg2 + 2U & 0xffff;
    *(uint16_t *)((int)puv9 + 2) = 2;
    fwupdater_draw_text_default(self,uv8,arg3,&DAT_105a80f4/*ROM*/,*(uint16_t *)((int)puv9 + 2));
    *puv9 = (uintptr_t)(&DAT_105a8104/*ROM*/);
    *(uint16_t *)((int)puv9 + 6) = 2;
    fwupdater_draw_formatted_text(self,uv8,uv4,(void *)((int)uv3 >> 8),(char *)*puv9,
                 *(uint16_t *)((int)puv9 + 6));
    *puv9 = (uintptr_t)(&DAT_105a8108/*ROM*/);
    *(uint16_t *)((int)puv9 + 6) = 2;
    fwupdater_draw_formatted_text(self,uv8,uv5,(void *)(uv3 & 0xff),(char *)*puv9,
                 *(uint16_t *)((int)puv9 + 6));
    uv1 = *(ushort *)(_DAT_800042c0/*SDRAM*/ + 0x1e);
    *puv9 = (uintptr_t)(&DAT_105a8110/*ROM*/);
    *(uint16_t *)((int)puv9 + 6) = 2;
    fwupdater_draw_formatted_text(self,uv8,uv6,(void *)((int)(uint)uv1 >> 8),(char *)*puv9,
                 *(uint16_t *)((int)puv9 + 6));
    *puv9 = (uintptr_t)(&DAT_105a8118/*ROM*/);
    *(uint16_t *)((int)puv9 + 6) = 2;
    fwupdater_draw_formatted_text(self,uv8,uv7,(void *)(uv1 & 0xff),(char *)*puv9,
                 *(uint16_t *)((int)puv9 + 6));
    _DAT_800042cc/*SDRAM*/ = *(uint16_t *)(_DAT_800042c0/*SDRAM*/ + 0x1c);
    _DAT_800042ce/*SDRAM*/ = *(uint16_t *)(_DAT_800042c0/*SDRAM*/ + 0x1e);
  }
  else {
    fwupdater_draw_text_default(self,arg2,arg3,&DAT_105a8120/*ROM*/,7);
    uv4 = arg3 + 0x10U & 0xffff;
    uv1 = self->current_fw_version_hi;
    *puv10 = (uintptr_t)(&DAT_105a8134/*ROM*/);
    *(uint16_t *)((int)puv10 + 6) = 7;
    fwupdater_draw_formatted_text(self,arg2,uv4,(void *)((int)(uint)uv1 >> 8),(char *)*puv10,
                 *(uint16_t *)((int)puv10 + 6));
    uv5 = arg3 + 0x12U & 0xffff;
    uv2 = self->current_fw_version_hi;
    *puv10 = (uintptr_t)(&DAT_105a8138/*ROM*/);
    *(uint16_t *)((int)puv10 + 6) = 7;
    fwupdater_draw_formatted_text(self,arg2,uv5,(void *)(uint)(byte)uv2,(char *)*puv10,
                 *(uint16_t *)((int)puv10 + 6));
    uv6 = arg2 + 1U & 0xffff;
    *(uint16_t *)((int)puv10 + 2) = 7;
    fwupdater_draw_text_default(self,uv6,arg3,&DAT_105a8140/*ROM*/,*(uint16_t *)((int)puv10 + 2));
    *puv10 = (uintptr_t)(&DAT_105a8154/*ROM*/);
    *(uint16_t *)((int)puv10 + 6) = 7;
    fwupdater_draw_formatted_text(self,uv6,uv4,(void *)((int)uv3 >> 8),(char *)*puv10,
                 *(uint16_t *)((int)puv10 + 6));
    *puv10 = (uintptr_t)(&DAT_105a8158/*ROM*/);
    *(uint16_t *)((int)puv10 + 6) = 7;
    fwupdater_draw_formatted_text(self,uv6,uv5,(void *)(uv3 & 0xff),(char *)*puv10,
                 *(uint16_t *)((int)puv10 + 6));
  }
  return;
}

/* @k10d fwupdater_draw_cpu_versions @ 0x104694cc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Writes a sequence of data entries to a target using helper functions, branching on a
 *   mode parameter.
 * summary:
 *   The function branches on param_4 to select between two sets of entries. It repeatedly
 *   calls fwupdater_draw_text_default and fwupdater_draw_formatted_text,
 *   passing pointers to static data (likely strings or labels) and values derived from
 *   param_2, param_3, and memory at 0x800042c0. It also calls call_helper_with_zero_and_ff,
 *   call_helper_with_fixed_args_1046774a, call_helper_with_two_and_ff, and
 *   call_helper_with_three_args_10467786 to retrieve values from an object at param_1 +
 *   0x205. The pattern suggests populating a structured buffer or log with multiple fields.
 * @end */
void fwupdater_draw_cpu_versions(FwUpdater *self,int arg2,int arg3,int arg4)
{
  uint uv1;
  uint uv2;
  int iv3;
  uint uv4;
  uint uv5;
  uint uv6;
  void *pvv7;
  uint uv8;
  uint32_t *puv9;
  uint32_t *puv10;
  uint32_t auStackY_48[2];   /* grown: written through an alias up to +8 */
  
  puv9 = (uint32_t *)auStackY_48;
  puv10 = (uint32_t *)auStackY_48;
  uv1 = (uint)*(ushort *)(_DAT_800042c0/*SDRAM*/ + 0x83fbf8);
  if (arg4 == 1) {
    fwupdater_draw_text_default(self,arg2,arg3,&DAT_105a8160/*ROM*/,3);
    *(uint16_t *)((int)puv9 + 2) = 2;
    fwupdater_draw_text_default(self,arg2,arg3 + 9U & 0xffff,&DAT_105a816c/*ROM*/,
                 *(uint16_t *)((int)puv9 + 2));
    uv2 = arg3 + 0xcU & 0xffff;
    *(uint16_t *)((int)puv9 + 2) = 3;
    fwupdater_draw_text_default(self,arg2,uv2,&DAT_105a8170/*ROM*/,*(uint16_t *)((int)puv9 + 2));
    uv8 = arg2 + 1U & 0xffff;
    *(uint16_t *)((int)puv9 + 2) = 2;
    fwupdater_draw_text_default(self,uv8,arg3,&DAT_105a817c/*ROM*/,*(uint16_t *)((int)puv9 + 2));
    iv3 = (int)(uintptr_t)&self->fw_version;
    pvv7 = (void *)fwver_get_major((const FwVersion *)(uintptr_t)iv3);
    *puv9 = (uintptr_t)(&DAT_105a818c/*ROM*/);
    *(uint16_t *)((int)puv9 + 6) = 2;
    fwupdater_draw_formatted_text(self,uv8,uv2,pvv7,(char *)*puv9,*(uint16_t *)((int)puv9 + 6));
    uv4 = arg3 + 0xeU & 0xffff;
    pvv7 = (void *)fwver_get_minor((const FwVersion *)(uintptr_t)iv3);
    *puv9 = (uintptr_t)(&DAT_105a8190/*ROM*/);
    *(uint16_t *)((int)puv9 + 6) = 2;
    fwupdater_draw_formatted_text(self,uv8,uv4,pvv7,(char *)*puv9,*(uint16_t *)((int)puv9 + 6));
    uv5 = arg3 + 0x11U & 0xffff;
    pvv7 = (void *)fwver_get_rev((const FwVersion *)(uintptr_t)iv3);
    *puv9 = (uintptr_t)(&DAT_105a8198/*ROM*/);
    *(uint16_t *)((int)puv9 + 6) = 2;
    fwupdater_draw_formatted_text(self,uv8,uv5,pvv7,(char *)*puv9,*(uint16_t *)((int)puv9 + 6));
    uv6 = arg3 + 0x14U & 0xffff;
    pvv7 = (void *)fwver_get_build((const FwVersion *)(uintptr_t)iv3);
    *puv9 = (uintptr_t)(&DAT_105a81a0/*ROM*/);
    *(uint16_t *)((int)puv9 + 6) = 2;
    fwupdater_draw_formatted_text(self,uv8,uv6,pvv7,(char *)*puv9,*(uint16_t *)((int)puv9 + 6));
    uv8 = arg2 + 2U & 0xffff;
    *(uint16_t *)((int)puv9 + 2) = 2;
    fwupdater_draw_text_default(self,uv8,arg3,&DAT_105a81a8/*ROM*/,*(uint16_t *)((int)puv9 + 2));
    *puv9 = (uintptr_t)(&DAT_105a81b8/*ROM*/);
    *(uint16_t *)((int)puv9 + 6) = 2;
    fwupdater_draw_formatted_text(self,uv8,uv2,(void *)((int)uv1 >> 8),(char *)*puv9,
                 *(uint16_t *)((int)puv9 + 6));
    *puv9 = (uintptr_t)(&DAT_105a81bc/*ROM*/);
    *(uint16_t *)((int)puv9 + 6) = 2;
    fwupdater_draw_formatted_text(self,uv8,uv4,(void *)(uv1 & 0xff),(char *)*puv9,
                 *(uint16_t *)((int)puv9 + 6));
    uv1 = (uint)*(ushort *)(_DAT_800042c0/*SDRAM*/ + 0x83fbfa);
    *puv9 = (uintptr_t)(&DAT_105a81c4/*ROM*/);
    *(uint16_t *)((int)puv9 + 6) = 2;
    fwupdater_draw_formatted_text(self,uv8,uv5,(void *)((int)uv1 >> 8),(char *)*puv9,
                 *(uint16_t *)((int)puv9 + 6));
    *puv9 = (uintptr_t)(&DAT_105a81cc/*ROM*/);
    *(uint16_t *)((int)puv9 + 6) = 2;
    puv10 = puv9;
  }
  else {
    fwupdater_draw_text_default(self,arg2,arg3,&DAT_105a81d4/*ROM*/,7);
    uv2 = arg3 + 0x10U & 0xffff;
    pvv7 = (void *)fwver_get_major(&self->fw_version);
    *puv10 = (uintptr_t)(&DAT_105a81e8/*ROM*/);
    *(uint16_t *)((int)puv10 + 6) = 7;
    fwupdater_draw_formatted_text(self,arg2,uv2,pvv7,(char *)*puv10,*(uint16_t *)((int)puv10 + 6));
    uv6 = arg3 + 0x12U & 0xffff;
    pvv7 = (void *)fwver_get_minor(&self->fw_version);
    *puv10 = (uintptr_t)(&DAT_105a81ec/*ROM*/);
    *(uint16_t *)((int)puv10 + 6) = 7;
    fwupdater_draw_formatted_text(self,arg2,uv6,pvv7,(char *)*puv10,*(uint16_t *)((int)puv10 + 6));
    uv8 = arg2 + 1U & 0xffff;
    *(uint16_t *)((int)puv10 + 2) = 7;
    fwupdater_draw_text_default(self,uv8,arg3,&DAT_105a81f4/*ROM*/,*(uint16_t *)((int)puv10 + 2));
    *puv10 = (uintptr_t)(&DAT_105a8208/*ROM*/);
    *(uint16_t *)((int)puv10 + 6) = 7;
    fwupdater_draw_formatted_text(self,uv8,uv2,(void *)((int)uv1 >> 8),(char *)*puv10,
                 *(uint16_t *)((int)puv10 + 6));
    *puv10 = (uintptr_t)(&DAT_105a820c/*ROM*/);
    *(uint16_t *)((int)puv10 + 6) = 7;
  }
  fwupdater_draw_formatted_text(self,uv8,uv6,(void *)(uv1 & 0xff),(char *)*puv10,
               *(uint16_t *)((int)puv10 + 6));
  return;
}

/* @k10d fwupdater_draw_updating_banner @ 0x1046979a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * @end */
void fwupdater_draw_updating_banner(FwUpdater *self,void *arg2,int arg3,int arg4)
{
  uint32_t stk_frame[7];   /* frame slots Ghidra left untyped (stack0xffffffe4..) */
  short sv1;
  ushort uv2;
  uint8_t *puv3;
  uint8_t *puv4;
  uint8_t *puv5;
  
  puv5 = ((uint8_t *)stk_frame + 0x0);
  puv4 = ((uint8_t *)stk_frame + 0x0);
  puv3 = ((uint8_t *)stk_frame + 0x0);
  if (arg4 == 1) {
    if (arg2 == 0) {
      fwupdater_clear_screen(self);
      uv2 = _DAT_800042d0/*SDRAM*/ + 1;
      *(uint16_t *)(puv3 + 2) = 2;
      fwupdater_draw_text_default(self,1,(uint)uv2,(byte *)0x800042d2/*SDRAM*/,*(uint16_t *)(puv3 + 2));
      uv2 = _DAT_800042d0/*SDRAM*/ + 1;
      *(uint16_t *)(puv3 + 2) = 3;
      fwupdater_draw_text_default(self,2,(uint)uv2,&DAT_105a8214/*ROM*/,*(uint16_t *)(puv3 + 2));
      sv1 = _DAT_800042d0/*SDRAM*/;
      *(uint16_t *)(puv3 + 2) = 0;
      *(uint16_t *)(puv3 + 6) = 7;
      fwupdater_draw_text_color(self,5,(uint)(ushort)(sv1 + 1),&DAT_105a822c/*ROM*/,*(uint16_t *)(puv3 + 2),
                   *(uint16_t *)(puv3 + 6));
      uv2 = _DAT_800042d0/*SDRAM*/ + 1;
      *(uint16_t *)(puv3 + 2) = 4;
      fwupdater_draw_text_default(self,7,(uint)uv2,&DAT_105a8240/*ROM*/,*(uint16_t *)(puv3 + 2));
    }
    else {
      fwupdater_draw_formatted_text(self,3,(uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1),arg2,&DAT_105a8250/*ROM*/,6);
      sv1 = _DAT_800042d0/*SDRAM*/;
      *(uint16_t *)(puv4 + 2) = 0;
      *(uint16_t *)(puv4 + 6) = 7;
      fwupdater_draw_text_color(self,5,(uint)(ushort)(sv1 + 1),&DAT_105a825c/*ROM*/,*(uint16_t *)(puv4 + 2),
                   *(uint16_t *)(puv4 + 6));
    }
  }
  else {
    fwupdater_draw_text_default(self,0,(uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1),&DAT_105a8270/*ROM*/,7);
    if (arg3 == 2) {
      uv2 = _DAT_800042d0/*SDRAM*/ + 5;
      *(uint16_t *)(puv5 + 2) = 7;
      fwupdater_draw_text_default(self,4,(uint)uv2,&DAT_105a827c/*ROM*/,*(uint16_t *)(puv5 + 2));
    }
    *(uint16_t *)(puv5 + 2) = 0;
    *(uint16_t *)(puv5 + 6) = 7;
    fwupdater_draw_text_color(self,5,(uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 5),&DAT_105a8288/*ROM*/,
                 *(uint16_t *)(puv5 + 2),*(uint16_t *)(puv5 + 6));
  }
  return;
}

/* @k10d fwupdater_draw_progress_step @ 0x104698ec
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Sets fields at offsets 0x250 and 0x252 in a struct and conditionally calls a helper
 *   with those values.
 * summary:
 *   If param_2 is 0, writes 5 to offset 0x250 and sets offset 0x252 to either
 *   DAT_800042d0+1 or +5 based on param_3. If param_2 is non-zero and even, calls
 *   fwupdater_draw_text_color with the values at 0x250 and 0x252, then increments
 *   the value at 0x252. The role of the struct and the helper is not determinable from the
 *   provided information.
 * @end */
void fwupdater_draw_progress_step(FwUpdater *self,uint arg2,int arg3)
{
  if (arg2 == 0) {
    self->reserved_250 = 5;
    if (arg3 == 1) {
      self->reserved_252 = _DAT_800042d0/*SDRAM*/ + 1;
    }
    else {
      self->reserved_252 = _DAT_800042d0/*SDRAM*/ + 5;
    }
  }
  if (((arg2 & 1) == 0) && (arg2 != 0)) {
    fwupdater_draw_text_color(self,(uint)self->reserved_250,
                 (uint)self->reserved_252,&DAT_105a829c/*ROM*/,0,3);
    self->reserved_252 = self->reserved_252 + 1;
  }
  return;
}

/* @k10d fwupdater_draw_erase_program @ 0x1046995a
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with specific arguments only when the second parameter equals
 *   1.
 * summary:
 *   The function checks if param_2 is 1. If true, it calls
 *   fwupdater_draw_text_default with param_1, the constant 4, a value derived from
 *   DAT_800042d0, the address of DAT_105a82a0, and the constant 2. If param_2 is not 1, the
 *   function returns without performing any action. The role of the helper function and the
 *   data structures involved is not clear from the provided context.
 * @end */
void fwupdater_draw_erase_program(FwUpdater *self,int arg2)
{
  if (arg2 == 1) {
    fwupdater_draw_text_default(self,4,(uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1),(void *)&DAT_105a82a0/*ROM*/,2);
  }
  return;
}

/* @k10d fwupdater_draw_verify @ 0x1046998a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Invokes fwupdater_draw_text_default with a fixed argument set only when param_2
 *   equals 1.
 * summary:
 *   Checks if the second argument is 1. If so, calls fwupdater_draw_text_default
 *   passing param_1, the constant 4, the value of DAT_800042d0 incremented by 1, the
 *   address of DAT_105a82b4, and the constant 6. Returns void otherwise. The role of the
 *   callee and the data structures involved is not determinable from this snippet alone.
 * @end */
void fwupdater_draw_verify(FwUpdater *self,int arg2)
{
  if (arg2 == 1) {
    fwupdater_draw_text_default(self,4,(uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1),(void*)&DAT_105a82b4/*ROM*/,6);
  }
  return;
}

/* @k10d fwupdater_draw_version_line @ 0x104699ba
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Sends a sequence of command blocks to a peripheral based on state flags and parameters.
 * summary:
 *   The function branches on param_3 to select between two sets of operations. It calls
 *   fwupdater_draw_text_color, fwupdater_draw_text_default, and
 *   fwupdater_draw_formatted_text with various constants and data from SDRAM
 *   (DAT_800042c0/800042d0) to transmit specific data structures. It also calls
 *   fwupdater_delay_500ms, likely to refresh or clear the target state. The specific
 *   data structures are identified by constants in ROM (DAT_105a82xx).
 * @end */
void fwupdater_draw_version_line(FwUpdater *self,int arg2,int arg3)
{
  ushort uv1;
  ushort uv2;
  ushort uv3;
  uint32_t *puv4;
  uint8_t *puv5;
  uint8_t auStackY_28[8];   /* grown: written through an alias up to +8 */
  
  puv4 = (uint32_t *)auStackY_28;
  puv5 = auStackY_28;
  if (arg3 == 1) {
    fwupdater_draw_text_color(self,5,(uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1),&DAT_105a82c8/*ROM*/,0,3);
    fwupdater_delay_500ms(self);
    uv3 = *(ushort *)(_DAT_800042c0/*SDRAM*/ + 0x83fbf8);
    uv1 = *(ushort *)(_DAT_800042c0/*SDRAM*/ + 0x83fbfa);
    uv2 = _DAT_800042d0/*SDRAM*/ + 1;
    *(uint16_t *)((int)puv4 + 2) = 6;
    fwupdater_draw_text_default(self,5,(uint)uv2,&DAT_105a82dc/*ROM*/,*(uint16_t *)((int)puv4 + 2));
    uv2 = _DAT_800042d0/*SDRAM*/ + 9;
    *puv4 = (uintptr_t)(&DAT_105a82e8/*ROM*/);
    *(uint16_t *)((int)puv4 + 6) = 6;
    fwupdater_draw_formatted_text(self,5,(uint)uv2,(void *)((int)(uint)uv3 >> 8),(char *)*puv4,
                 *(uint16_t *)((int)puv4 + 6));
    uv2 = _DAT_800042d0/*SDRAM*/ + 0xb;
    *puv4 = (uintptr_t)(&DAT_105a82ec/*ROM*/);
    *(uint16_t *)((int)puv4 + 6) = 6;
    fwupdater_draw_formatted_text(self,5,(uint)uv2,(void *)(uv3 & 0xff),(char *)*puv4,
                 *(uint16_t *)((int)puv4 + 6));
    uv3 = _DAT_800042d0/*SDRAM*/ + 0xe;
    *puv4 = (uintptr_t)(&DAT_105a82f4/*ROM*/);
    *(uint16_t *)((int)puv4 + 6) = 6;
    fwupdater_draw_formatted_text(self,5,(uint)uv3,(void *)((int)(uint)uv1 >> 8),(char *)*puv4,
                 *(uint16_t *)((int)puv4 + 6));
    uv3 = _DAT_800042d0/*SDRAM*/ + 0x11;
    *puv4 = (uintptr_t)(&DAT_105a82fc/*ROM*/);
    *(uint16_t *)((int)puv4 + 6) = 6;
    fwupdater_draw_formatted_text(self,5,(uint)uv3,(void *)(uv1 & 0xff),(char *)*puv4,
                 *(uint16_t *)((int)puv4 + 6));
    uv3 = _DAT_800042d0/*SDRAM*/ + 1;
    *(uint16_t *)((int)puv4 + 2) = 2;
    fwupdater_draw_text_default(self,4,(uint)uv3,&DAT_105a8304/*ROM*/,*(uint16_t *)((int)puv4 + 2));
    if (arg2 == 1) {
      uv3 = _DAT_800042d0/*SDRAM*/ + 1;
      *(uint16_t *)((int)puv4 + 2) = 5;
      fwupdater_draw_text_default(self,7,(uint)uv3,&DAT_105a8318/*ROM*/,*(uint16_t *)((int)puv4 + 2));
    }
    else {
      fwupdater_delay_500ms(self);
      fwupdater_delay_500ms(self);
    }
  }
  else {
    fwupdater_draw_text_color(self,5,(uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 5),&DAT_105a8328/*ROM*/,0,3);
    if (arg2 == 1) {
      uv3 = _DAT_800042d0/*SDRAM*/ + 1;
      *(uint16_t *)(puv5 + 2) = 7;
      fwupdater_draw_text_default(self,8,(uint)uv3,&DAT_105a833c/*ROM*/,*(uint16_t *)(puv5 + 2));
    }
  }
  return;
}

/* @k10d fwupdater_draw_card_error @ 0x10469b50
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Selects a configuration table and length based on a mode flag, then passes them to a
 *   helper function.
 * summary:
 *   The function branches on param_2. If it is 1, it uses a table at DAT_105a8348, a length
 *   of 4, and a value from offset 0x262 of param_1. Otherwise, it uses a table at
 *   DAT_105a8354, a length of 7, and a zero value. It then calls
 *   fwupdater_draw_text_default with param_1, the selected value, a value derived
 *   from DAT_800042d0, the table pointer, and the length.
 * @end */
void fwupdater_draw_card_error(FwUpdater *self,int arg2)
{
  uint16_t uv1;
  uint uv2;
  byte *pbv3;
  
  if (arg2 == 1) {
    pbv3 = &DAT_105a8348/*ROM*/;
    uv2 = (uint)self->reserved_262;
    uv1 = 4;
  }
  else {
    pbv3 = &DAT_105a8354/*ROM*/;
    uv1 = 7;
    uv2 = 0;
  }
  fwupdater_draw_text_default(self,uv2,(uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1),pbv3,uv1);
  return;
}

/* @k10d fwupdater_draw_fw_data_error @ 0x10469b90
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Selects one of two parameter sets based on param_2 and calls a helper with them.
 * summary:
 *   The function branches on param_2. If param_2 is 1, it uses a pointer to DAT_105a836c,
 *   reads a value from param_1+0x262, and sets a constant to 4. Otherwise, it uses a
 *   pointer to DAT_105a8380, sets the value to 0, and sets the constant to 7. It then calls
 *   fwupdater_draw_text_default with param_1, the selected value, a value derived
 *   from _DAT_800042d0, the selected pointer, and the selected constant.
 * @end */
void fwupdater_draw_fw_data_error(FwUpdater *self,int arg2)
{
  uint16_t uv1;
  uint uv2;
  byte *pbv3;
  
  if (arg2 == 1) {
    pbv3 = &DAT_105a836c/*ROM*/;
    uv2 = (uint)self->reserved_262;
    uv1 = 4;
  }
  else {
    pbv3 = &DAT_105a8380/*ROM*/;
    uv1 = 7;
    uv2 = 0;
  }
  fwupdater_draw_text_default(self,uv2,(uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1),pbv3,uv1);
  return;
}

/* @k10d fwupdater_draw_version_old_error @ 0x10469bd0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Writes three 7-byte entries to param_1 via fwupdater_draw_text_default when
 *   param_2 is not 1.
 * summary:
 *   Checks if param_2 equals 1; if not, calls fwupdater_draw_text_default three times
 *   with indices 0, 1, and 2. Each call passes param_1, the index, a value derived from
 *   _DAT_800042d0 + 1, a pointer to a distinct rodata location (0x105a8398, 0x105a83ac,
 *   0x105a83b4), and the length 7. The function appears to initialize or update a table of
 *   three entries.
 * @end */
void fwupdater_draw_version_old_error(FwUpdater *self,int arg2)
{
  ushort uv1;
  uint16_t *puh2;
  uint32_t auStackY_14[1];   /* grown: written through an alias up to +4 */
  
  
  puh2 = (uint16_t *)auStackY_14;
  if (arg2 != 1) {
    fwupdater_draw_text_default(self,0,(uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1),&DAT_105a8398/*ROM*/,7);
    uv1 = _DAT_800042d0/*SDRAM*/ + 1;
    puh2[1] = 7;
    fwupdater_draw_text_default(self,1,(uint)uv1,&DAT_105a83ac/*ROM*/,puh2[1]);
    uv1 = _DAT_800042d0/*SDRAM*/ + 1;
    puh2[1] = 7;
    fwupdater_draw_text_default(self,2,(uint)uv1,&DAT_105a83b4/*ROM*/,puh2[1]);
  }
  return;
}

/* @k10d fwupdater_draw_cpu_verify_error @ 0x10469c40
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Selects a data pointer and two integer parameters based on param_2, then calls a helper
 *   with them.
 * summary:
 *   The function branches on param_2. If param_2 is 1, it uses a pointer to DAT_105a83c4,
 *   reads a 16-bit value from param_1+0x262, and sets a constant to 4. Otherwise, it uses a
 *   pointer to DAT_105a83dc and sets constants to 7 and 9. It then calls
 *   fwupdater_draw_text_default with param_1, the selected integer, a value derived
 *   from _DAT_800042d0, the selected pointer, and the other constant.
 * @end */
void fwupdater_draw_cpu_verify_error(FwUpdater *self,int arg2)
{
  uint16_t uv1;
  uint uv2;
  byte *pbv3;
  
  if (arg2 == 1) {
    pbv3 = &DAT_105a83c4/*ROM*/;
    uv2 = (uint)self->reserved_262;
    uv1 = 4;
  }
  else {
    pbv3 = &DAT_105a83dc/*ROM*/;
    uv1 = 7;
    uv2 = 9;
  }
  fwupdater_draw_text_default(self,uv2,(uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1),pbv3,uv1);
  return;
}

/* @k10d fwupdater_draw_com_err_switch @ 0x10469c80
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Writes two small configuration blocks to a device via a helper, selecting block content
 *   based on a mode flag.
 * summary:
 *   The function calls fwupdater_draw_text_default twice with param_1 as the first
 *   argument. It uses a global counter at 0x800042d0 (incremented) as the third argument.
 *   If param_2 is 1, it first writes a 4-byte block from 0x105a83e4 using a value from
 *   param_1+0x262, then writes a second block from 0x105a83fc. Otherwise, it writes a
 *   single 9-byte block from 0x105a8408. The exact role of
 *   fwupdater_draw_text_default and the data blocks is unknown.
 * @end */
void fwupdater_draw_com_err_switch(FwUpdater *self,int arg2)
{
  uint uv1;
  uint uv2;
  byte *pbv3;
  uint16_t u5;
  
  uv2 = (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1);
  if (arg2 == 1) {
    fwupdater_draw_text_default(self,(uint)self->reserved_262,uv2,&DAT_105a83e4/*ROM*/,4);
    uv1 = (uint)(ushort)(*(short *)((int)(int)self + 0x262) + 1);
    uv2 = (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1);
    pbv3 = &DAT_105a83fc/*ROM*/;
    u5 = 4;
  }
  else {
    pbv3 = &DAT_105a8408/*ROM*/;
    uv1 = 9;
    u5 = 7; /* stock 0x10469cd8: ldi:8 0x7,r0; sth r0,@(r13,r15) */
  }
  fwupdater_draw_text_default(self,uv1,uv2,pbv3,u5);
  return;
}

/* @k10d fwupdater_draw_com_err_cpu_info @ 0x10469cf0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Writes two 4-byte configuration blocks to a device via a helper function, selecting
 *   block content based on a mode parameter.
 * summary:
 *   The function calls fwupdater_draw_text_default twice with different source
 *   addresses (DAT_105a8410, DAT_105a8428, or DAT_105a8434) and lengths (4 or 9). It uses a
 *   global counter at 0x800042d0 and a field at offset 0x262 of param_1 to determine the
 *   second write's parameters. The first write is conditional on param_2 being 1.
 * @end */
void fwupdater_draw_com_err_cpu_info(FwUpdater *self,int arg2)
{
  uint uv1;
  uint uv2;
  byte *pbv3;
  uint16_t u5;
  
  uv2 = (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1);
  if (arg2 == 1) {
    fwupdater_draw_text_default(self,(uint)self->reserved_262,uv2,&DAT_105a8410/*ROM*/,4);
    uv1 = (uint)(ushort)(*(short *)((int)(int)self + 0x262) + 1);
    uv2 = (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1);
    pbv3 = &DAT_105a8428/*ROM*/;
    u5 = 4;
  }
  else {
    pbv3 = &DAT_105a8434/*ROM*/;
    uv1 = 9;
    u5 = 7; /* stock 0x10469d48: ldi:8 0x7,r0; sth r0,@(r13,r15) */
  }
  fwupdater_draw_text_default(self,uv1,uv2,pbv3,u5);
  return;
}

/* @k10d fwupdater_draw_com_err_verify_data @ 0x10469d60
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Sends two sequential configuration commands to a device via a helper function based on
 *   a mode parameter.
 * summary:
 *   The function calls fwupdater_draw_text_default twice with different parameters.
 *   If param_2 is 1, it first sends a command using a value from param_1+0x262 and a
 *   constant from DAT_105a843c, then increments the value at param_1+0x262 and sends a
 *   second command with a constant from DAT_105a8454. Otherwise, it sends a single command
 *   with a constant from DAT_105a846c. It uses a global counter from DAT_800042d0 as a
 *   parameter for both calls.
 * @end */
void fwupdater_draw_com_err_verify_data(FwUpdater *self,int arg2)
{
  uint uv1;
  uint uv2;
  byte *pbv3;
  uint16_t u5;
  
  uv2 = (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1);
  if (arg2 == 1) {
    fwupdater_draw_text_default(self,(uint)self->reserved_262,uv2,&DAT_105a843c/*ROM*/,4);
    uv1 = (uint)(ushort)(*(short *)((int)(int)self + 0x262) + 1);
    uv2 = (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1);
    pbv3 = &DAT_105a8454/*ROM*/;
    u5 = 4;
  }
  else {
    pbv3 = &DAT_105a846c/*ROM*/;
    uv1 = 9;
    u5 = 7; /* stock 0x10469db8: ldi:8 0x7,r0; sth r0,@(r13,r15) */
  }
  fwupdater_draw_text_default(self,uv1,uv2,pbv3,u5);
  return;
}

/* @k10d fwupdater_draw_com_err_update_data @ 0x10469dca
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Sends two configuration packets to a device via fwupdater_draw_text_default,
 *   selecting packet data based on param_2.
 * summary:
 *   The function calls fwupdater_draw_text_default twice with different parameters.
 *   If param_2 is 1, it first sends a packet using data from param_1+0x262 and a length of
 *   4, then increments the value at param_1+0x262. In both cases, it sends a second packet
 *   using either data from DAT_105a848c (length 4) or DAT_105a84a4 (length 9) depending on
 *   param_2. The value _DAT_800042d0+1 is used as a common parameter in both calls.
 * @end */
void fwupdater_draw_com_err_update_data(FwUpdater *self,int arg2)
{
  uint uv1;
  uint uv2;
  byte *pbv3;
  uint16_t u5;
  
  uv2 = (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1);
  if (arg2 == 1) {
    fwupdater_draw_text_default(self,(uint)self->reserved_262,uv2,&DAT_105a8474/*ROM*/,4);
    uv1 = (uint)(ushort)(*(short *)((int)(int)self + 0x262) + 1);
    uv2 = (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1);
    pbv3 = &DAT_105a848c/*ROM*/;
    u5 = 4;
  }
  else {
    pbv3 = &DAT_105a84a4/*ROM*/;
    uv1 = 9;
    u5 = 7; /* stock 0x10469e1c: ldi:8 0x7,r0; sth r0,@(r13,r15) */
  }
  fwupdater_draw_text_default(self,uv1,uv2,pbv3,u5);
  return;
}

/* @k10d fwupdater_delay_us @ 0x10469e2e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls four virtual methods on an object stored at param_1+0x23c, passing param_2 to the
 *   second call.
 * summary:
 *   The function retrieves a vtable pointer from an object at offset 0x23c of param_1 and
 *   invokes virtual slots at offsets 0x2c, 0x44, and 0x54. The call at slot 0x54 is
 *   repeated in a loop until it returns a non-zero value. The call at slot 0x2c is made
 *   both before and after the loop. No specific camera subsystem behavior is evident from
 *   the pseudocode alone.
 * @end */
void fwupdater_delay_us(FwUpdater *self,uint32_t arg2)
{
  int iv1;
  
  iv1 = *(int *)(self->table_0x8a_val + 4);
  (((vtbl_entry*)(iv1))[5].fn)(self->table_0x8a_val + (int)((vtbl_entry*)(iv1))[5].adj);
  iv1 = *(int *)(self->table_0x8a_val + 4);
  (((vtbl_entry*)(iv1))[8].fn)(self->table_0x8a_val + (int)((vtbl_entry*)(iv1))[8].adj,arg2,0,0)
  ;
  iv1 = *(int *)(self->table_0x8a_val + 4);
  for (iv1 = (((vtbl_entry*)(iv1))[10].fn)
                         (self->table_0x8a_val + (int)((vtbl_entry*)(iv1))[10].adj); iv1 == 0;
      iv1 = (((vtbl_entry*)(iv1))[10].fn)(self->table_0x8a_val + (int)((vtbl_entry*)(iv1))[10].adj)
      ) {
    iv1 = *(int *)(self->table_0x8a_val + 4);
  }
  iv1 = *(int *)(self->table_0x8a_val + 4);
  (((vtbl_entry*)(iv1))[5].fn)(self->table_0x8a_val + (int)((vtbl_entry*)(iv1))[5].adj);
  return;
}

/* @k10d fwupdater_delay_ms @ 0x10469ec0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * @end */
void fwupdater_delay_ms(FwUpdater *self,uint32_t arg2)
{
  int iv1;
  
  iv1 = *(int *)(self->table_0x8a_val + 4);
  (((vtbl_entry*)(iv1))[5].fn)(self->table_0x8a_val + (int)((vtbl_entry*)(iv1))[5].adj);
  iv1 = *(int *)(self->table_0x8a_val + 4);
  (((vtbl_entry*)(iv1))[9].fn)
            (self->table_0x8a_val + (int)((vtbl_entry*)(iv1))[9].adj,arg2,0,0);
  iv1 = *(int *)(self->table_0x8a_val + 4);
  for (iv1 = (((vtbl_entry*)(iv1))[10].fn)
                         (self->table_0x8a_val + (int)((vtbl_entry*)(iv1))[10].adj);
      iv1 == 0;
      iv1 = (((vtbl_entry*)(iv1))[10].fn)
                        (self->table_0x8a_val + (int)((vtbl_entry*)(iv1))[10].adj)) {
    iv1 = *(int *)(self->table_0x8a_val + 4);
  }
  iv1 = *(int *)(self->table_0x8a_val + 4);
  (((vtbl_entry*)(iv1))[5].fn)(self->table_0x8a_val + (int)((vtbl_entry*)(iv1))[5].adj);
  return;
}

/* @k10d fwupdater_delay_200ms @ 0x10469f52
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Invokes fwupdater_delay_ms with param_1 and constant 10 fifteen times
 *   in a loop.
 * summary:
 *   The function executes a do-while loop that iterates three times, calling the callee
 *   fwupdater_delay_ms five times per iteration with the same arguments
 *   (param_1, 10). This results in a total of 15 sequential calls to the helper function.
 *   No other side effects or state modifications are visible in the pseudocode.
 * @end */
void fwupdater_delay_200ms(FwUpdater *self)
{
  int iv1;
  
  iv1 = 3;
  do {
    fwupdater_delay_ms(self,10);
    fwupdater_delay_ms(self,10);
    fwupdater_delay_ms(self,10);
    fwupdater_delay_ms(self,10);
    fwupdater_delay_ms(self,10);
    iv1 = iv1 + -1;
  } while (-1 < iv1);
  return;
}

/* @k10d fwupdater_delay_500ms @ 0x10469f84
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls fwupdater_delay_ms with param_1 and constant 10 in a loop that
 *   executes 45 times.
 * summary:
 *   The function initializes a counter to 9 and loops while the counter is non-negative,
 *   calling fwupdater_delay_ms five times per iteration with the same
 *   arguments (param_1, 10). This results in 45 total calls to the callee. No other side
 *   effects or global state modifications are visible in the pseudocode.
 * @end */
void fwupdater_delay_500ms(FwUpdater *self)
{
  int iv1;
  
  iv1 = 9;
  do {
    fwupdater_delay_ms(self,10);
    fwupdater_delay_ms(self,10);
    fwupdater_delay_ms(self,10);
    fwupdater_delay_ms(self,10);
    fwupdater_delay_ms(self,10);
    iv1 = iv1 + -1;
  } while (-1 < iv1);
  return;
}

/* @k10d fwupdater_timer_start_ms @ 0x10469fb6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * @end */
void fwupdater_timer_start_ms(FwUpdater *self,uint32_t arg2)
{
  int iv1;
  
  iv1 = *(int *)(self->table_0x8a_val + 4);
  (((vtbl_entry*)(iv1))[5].fn)(self->table_0x8a_val + (int)((vtbl_entry*)(iv1))[5].adj);
  iv1 = *(int *)(self->table_0x8a_val + 4);
  (((vtbl_entry*)(iv1))[9].fn)
            (self->table_0x8a_val + (int)((vtbl_entry*)(iv1))[9].adj,arg2,0,0);
  return;
}

/* @k10d fwupdater_timer_stop @ 0x10469ffa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * @end */
void fwupdater_timer_stop(FwUpdater *self)
{
  int iv1;
  
  iv1 = *(int *)(self->table_0x8a_val + 4);
  (((vtbl_entry*)(iv1))[5].fn)(self->table_0x8a_val + (int)((vtbl_entry*)(iv1))[5].adj);
  return;
}

/* @k10d fwupdater_timer_expired @ 0x1046a018
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * @end */
uint32_t fwupdater_timer_expired(FwUpdater *self)
{
  uint32_t uv1;
  int iv2;
  
  iv2 = *(int *)(self->table_0x8a_val + 4);
  uv1 = (((vtbl_entry*)(iv2))[10].fn)(self->table_0x8a_val + (int)((vtbl_entry*)(iv2))[10].adj);
  return uv1;
}

/* @k10d fwupdater_load_kb_file @ 0x1046a036
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Copies static text strings to a stack buffer and renders them to a display layer via
 *   virtual calls.
 * summary:
 *   The function copies three 24-byte strings from ROM into a local buffer. It selects a
 *   specific string and offset based on param_2 (0, 1, or 2). It then calls a virtual
 *   method on an object at param_1+0x248 to prepare the layer, enables the display output,
 *   and calls fwupdater_draw_text_default to write the string data to the display.
 *   Finally, it calls another virtual method to finalize the layer and checks if the
 *   operation succeeded by comparing (*(int *)&auStack_10[1]) to a threshold.
 * @end */
bool fwupdater_load_kb_file(FwUpdater *self,int arg2,int arg3)
{
  bool bv1;
  uint16_t uv2;
  bool bv3;
  ushort uv4;
  byte *pbv5;
  int iv6;
  int iv7;
  uint16_t *puh8;
  /* stock frame offsets 0x7c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_7c[1];
    uint8_t pad_0_[16];
    byte* pbStack_68;
    int iStack_64;
    int iStack_60;
    uint8_t pad_1_[6];
    byte abStack_56[70];
    uint32_t auStack_10[2];
  } frame_;
  puh8 = (uint16_t *)frame_.auStack_7c;
  bv1 = false;
  frame_.auStack_10[0] = 0;
  (*(int *)&frame_.auStack_10[1]) = 0;
  iv6 = 0x17;
  do {
    iv7 = iv6 + -1;
    frame_.abStack_56[iv6] = *(byte *)(iv6 + 0x105a84ab/*ROM*/);
    iv6 = iv7;
  } while (iv7 != 0);
  iv6 = 0x17;
  do {
    iv7 = iv6 + -1;
    frame_.abStack_56[iv6 + 0x17] = *(byte *)(iv6 + 0x105a84c3/*ROM*/);
    iv6 = iv7;
  } while (iv7 != 0);
  iv6 = 0x17;
  do {
    iv7 = iv6 + -1;
    frame_.abStack_56[iv6 + 0x2e] = *(byte *)(iv6 + 0x105a84db/*ROM*/);
    iv6 = iv7;
  } while (iv7 != 0);
  if (arg2 == 0) {
    iv6 = 0x264;
    frame_.pbStack_68 = frame_.abStack_56 + 1;
    frame_.iStack_60 = 0;
    frame_.iStack_64 = 0x800000;
  }
  else if (arg2 == 1) {
    iv6 = 0x274;
    frame_.pbStack_68 = frame_.abStack_56 + 0x18;
    frame_.iStack_60 = 0x400000;
    frame_.iStack_64 = 0x40000;
  }
  else {
    if (arg2 != 2) {
      return false;
    }
    iv6 = 0x284;
    frame_.pbStack_68 = frame_.abStack_56 + 0x2f;
    frame_.iStack_60 = 0;
    frame_.iStack_64 = 0x840000;
  }
  bv3 = fwupdater_stat_kb_file(self,(char *)(iv6 + (int)self),(int *)&frame_.auStack_10[1]);
  if ((bv3) &&
     (iv7 = **(int **)((int)(int)self + 0x248),
     iv6 = (((vtbl_entry*)(iv7))[5].fn)
                       ((int)*(int **)((int)(int)self + 0x248) + (int)((vtbl_entry*)(iv7))[5].adj,
                        (void *)(iv6 + (int)self),1,&frame_.auStack_10[0]), iv6 != 0)) {
    fwupdater_clear_framebuffers((uint32_t)(self));
    osd_display_driver_configure_output((OsdDisplayDriver *)(uintptr_t)(self->sensor_field),_DAT_800042c8/*SDRAM*/,_DAT_800042c4/*SDRAM*/);
    osd_display_driver_enable((OsdDisplayDriver *)(uintptr_t)(self->sensor_field));
    uv4 = _DAT_800042d0/*SDRAM*/ + 1;
    puh8[1] = 3;
    fwupdater_draw_text_default(self,1,(uint)uv4,frame_.pbStack_68,puh8[1]);
    uv4 = _DAT_800042d0/*SDRAM*/ + 1;
    puh8[1] = 3;
    fwupdater_draw_text_default(self,2,(uint)uv4,(void*)(&DAT_105a84f4/*ROM*/),puh8[1]);
    iv6 = **(int **)((int)(int)self + 0x248);
    iv6 = (((vtbl_entry*)(iv6))[7].fn)
                      ((int)*(int **)((int)(int)self + 0x248) + (int)((vtbl_entry*)(iv6))[7].adj,
                       frame_.auStack_10[0],frame_.iStack_60 * 2 + arg3,(*(int *)&frame_.auStack_10[1]));
    uv4 = _DAT_800042d0/*SDRAM*/ + 1;
    if (iv6 == 0) {
      pbv5 = (void*)(&DAT_105a8514/*ROM*/);
      uv2 = 4;
    }
    else {
      pbv5 = (void*)(&DAT_105a8500/*ROM*/);
      uv2 = 6;
    }
    bv1 = iv6 != 0;
    puh8[1] = uv2;
    fwupdater_draw_text_default(self,2,(uint)uv4,pbv5,puh8[1]);
    iv6 = **(int **)((int)(int)self + 0x248);
    (((vtbl_entry*)(iv6))[6].fn)
              ((int)*(int **)((int)(int)self + 0x248) + (int)((vtbl_entry*)(iv6))[6].adj,frame_.auStack_10[0]);
  }
  if (frame_.iStack_64 == (*(int *)&frame_.auStack_10[1])) {
    if (bv1) {
       fwupdater_load_kbchg_override((FwUpdater *)(void *)self);
    }
  }
  else {
    bv1 = false;
  }
  return bv1;
}

/* @k10d fwupdater_stat_kb_file @ 0x1046a20c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Constructs a temporary object, calls a helper with it and a pointer from param_1, and
 *   stores the result if successful.
 * summary:
 *   The function allocates a temporary object on the stack using sd_file_info_new. It then
 *   calls sdfs_locked_stat, passing a pointer derived from param_1 (offset
 *   0x248), param_2, and the temporary object. If the helper returns non-zero, the value at
 *   uStack_18 is written to *param_3. Finally, the temporary object is destroyed and the
 *   success status is returned.
 * @end */
bool fwupdater_stat_kb_file(FwUpdater *self,void *arg2,uint32_t *arg3)
{
  int iv1;
  cls_105ab468 cStack_28;
  
  sd_file_info_new((SdFileInfo *)(uintptr_t)(&cStack_28));
  iv1 = sdfs_locked_stat((SdFsLocked *)(uintptr_t)(self->sd_fs_obj), arg2, &cStack_28);
  if (iv1 != 0) {
    *arg3 = ((const SdFileInfo *)&cStack_28)->file_size;
  }
  sd_file_info_delete((SdFileInfo *)(uintptr_t)(&cStack_28), 2);
  return iv1 != 0;
}

/* @k10d fwupdater_load_kb_main @ 0x1046a260
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls fwupdater_load_kb_file with param_1, 0, and param_2, returning the boolean
 *   result as uint.
 * summary:
 *   This is a thin wrapper that forwards its two arguments to fwupdater_load_kb_file,
 *   inserting a constant 0 as the second parameter. It converts the boolean return value of
 *   the callee to uint. No other side effects or globals are touched. The specific role of
 *   fwupdater_load_kb_file is unknown, so the camera subsystem cannot be determined.
 * @end */
uint fwupdater_load_kb_main(FwUpdater *self,int arg2)
{
  bool bv1;
  
  bv1 = fwupdater_load_kb_file(self,0,arg2);
  return (uint)bv1;
}

/* @k10d fwupdater_stat_kb_main @ 0x1046a26c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * @end */
uint fwupdater_stat_kb_main(FwUpdater *self,void *arg2)
{
  bool bv1;
  
  bv1 = fwupdater_stat_kb_file(self,(char *)self->kb_main_path,arg2);
  return (uint)bv1;
}

/* @k10d fwupdater_load_kb_both @ 0x1046a27c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls fwupdater_load_kb_file with param_1, the constant 2, and param_2, returning
 *   the boolean result.
 * summary:
 *   This is a thin wrapper that forwards its two arguments to fwupdater_load_kb_file,
 *   inserting the literal integer 2 as the second argument. It converts the returned
 *   boolean to an unsigned int. The specific role of fwupdater_load_kb_file is
 *   unknown, so the camera subsystem cannot be determined.
 * @end */
uint fwupdater_load_kb_both(FwUpdater *self,int arg2)
{
  bool bv1;
  
  bv1 = fwupdater_load_kb_file(self,2,arg2);
  return (uint)bv1;
}

/* @k10d fwupdater_stat_kb_both @ 0x1046a288
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * @end */
uint fwupdater_stat_kb_both(FwUpdater *self,void *arg2)
{
  bool bv1;
  
  bv1 = fwupdater_stat_kb_file(self,(char *)self->kb_both_path,arg2);
  return (uint)bv1;
}

/* @k10d fwupdater_load_kb_companion @ 0x1046a298
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls fwupdater_load_kb_file with param_1, constant 1, and param_2, returning the
 *   boolean result as uint.
 * summary:
 *   Thin wrapper that forwards its two arguments to fwupdater_load_kb_file, inserting
 *   the constant 1 as the second argument. The callee's role is unknown, so no subsystem
 *   can be inferred. Returns the callee's boolean result cast to uint.
 * @end */
uint fwupdater_load_kb_companion(FwUpdater *self,int arg2)
{
  bool bv1;
  
  bv1 = fwupdater_load_kb_file(self,1,arg2);
  return (uint)bv1;
}

/* @k10d fwupdater_stat_kb_companion @ 0x1046a2a4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * @end */
uint fwupdater_stat_kb_companion(FwUpdater *self,void *arg2)
{
  bool bv1;
  
  bv1 = fwupdater_stat_kb_file(self,(char *)self->kb_companion_c_path,arg2);
  return (uint)bv1;
}

/* @k10d fwupdater_load_user_file @ 0x1046a2b4
 * name: verified (structural evidence: selects C:\FWDC162D.BIN / C:\FWDC162C.BIN / C:\FWDC162B.BIN (strings 0x105473d0/e0/f0) for param_2 = 3/4/5 with expected sizes 0x800000/0x40000/0x840000)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Load the firmware update file chosen by param_2 from the card: 3 = FWDC162D (main
 *   image only), 4 = FWDC162C (control-CPU image only), 5 = FWDC162B (both). Returns true
 *   only when the read size equals the expected image size.
 * summary:
 *   VERIFIED: selects C:\FWDC162D.BIN / C:\FWDC162C.BIN / C:\FWDC162B.BIN (strings
 *   0x105473d0/e0/f0) for param_2 = 3/4/5 with expected sizes 0x800000/0x40000/0x840000
 * @end */
bool fwupdater_load_user_file(FwUpdater *self,int arg2,int arg3)
{
  bool bv2;
  int iv1;
  ushort uv3;
  char *pcv4;
  int iv5;
  int iv6;
  uint16_t *puh7;
  /* stock frame offsets 0x2c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_2c[1];
    uint8_t pad_0_[19];
    bool bStack_15;
    uint8_t pad_1_[4];
    uint32_t auStack_10[2];
  } frame_;
  puh7 = (uint16_t *)frame_.auStack_2c;
  frame_.auStack_10[0] = 0;
  (*(int *)&frame_.auStack_10[1]) = 0;
  frame_.bStack_15 = false;
  if (arg2 == 3) {
    pcv4 = s_C__FWDC162D_BIN_105473d0;
    iv5 = 0x800000;
  }
  else {
    if (arg2 == 4) {
      pcv4 = s_C__FWDC162C_BIN_105473e0;
      iv1 = 0x400000;
      iv5 = 0x40000;
      goto LAB_1046a310;
    }
    if (arg2 != 5) {
      return false;
    }
    pcv4 = s_C__FWDC162B_BIN_105473f0;
    iv5 = 0x840000;
  }
  iv1 = 0;
LAB_1046a310:
  bv2 = fwupdater_stat_user_file(self,pcv4,(int *)&frame_.auStack_10[1]);
  if ((bv2) &&
     (iv6 = **(int **)((int)(int)self + 0x248),
     iv6 = (((vtbl_entry*)(iv6))[5].fn)
                       ((int)*(int **)((int)(int)self + 0x248) + (int)((vtbl_entry*)(iv6))[5].adj,pcv4,
                        1,&frame_.auStack_10[0]), iv6 != 0)) {
    fwupdater_clear_framebuffers((uint32_t)(self));
    osd_display_driver_configure_output((OsdDisplayDriver *)(uintptr_t)(self->sensor_field),_DAT_800042c8/*SDRAM*/,_DAT_800042c4/*SDRAM*/);
    osd_display_driver_enable((OsdDisplayDriver *)(uintptr_t)(self->sensor_field));
    uv3 = _DAT_800042d0/*SDRAM*/ + 1;
    puh7[1] = 7;
    fwupdater_draw_text_default(self,0,(uint)uv3,(void*)(&DAT_105a8524/*ROM*/),puh7[1]);
    iv6 = **(int **)((int)(int)self + 0x248);
    iv1 = (((vtbl_entry*)(iv6))[7].fn)
                      ((int)*(int **)((int)(int)self + 0x248) + (int)((vtbl_entry*)(iv6))[7].adj,
                       frame_.auStack_10[0],iv1 * 2 + arg3,(*(int *)&frame_.auStack_10[1]));
    frame_.bStack_15 = iv1 != 0;
    iv1 = **(int **)((int)(int)self + 0x248);
    (((vtbl_entry*)(iv1))[6].fn)
              ((int)*(int **)((int)(int)self + 0x248) + (int)((vtbl_entry*)(iv1))[6].adj,frame_.auStack_10[0]);
  }
  if (iv5 != (*(int *)&frame_.auStack_10[1])) {
    frame_.bStack_15 = false;
  }
  return frame_.bStack_15;
}

/* @k10d fwupdater_stat_user_file @ 0x1046a3ea
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a helper with a member pointer and two args, storing the helper's output into a
 *   caller-provided slot on success.
 * summary:
 *   Constructs a temporary object via sd_file_info_new, passes it along with param_2 and a
 *   member at param_1+0x248 to sdfs_locked_stat. If the helper returns non-
 *   zero, the value in uStack_18 is written to *param_3. The temporary object is then
 *   destroyed and the success flag is returned. The specific role of
 *   sdfs_locked_stat is unknown.
 * @end */
bool fwupdater_stat_user_file(FwUpdater *self,void *arg2,uint32_t *arg3)
{
  int iv1;
  cls_105ab468 cStack_28;
  
  sd_file_info_new((SdFileInfo *)(uintptr_t)(&cStack_28));
  iv1 = sdfs_locked_stat((SdFsLocked *)(uintptr_t)(self->sd_fs_obj), arg2, &cStack_28);
  if (iv1 != 0) {
    *arg3 = ((const SdFileInfo *)&cStack_28)->file_size;
  }
  sd_file_info_delete((SdFileInfo *)(uintptr_t)(&cStack_28), 2);
  return iv1 != 0;
}

/* @k10d fwupdater_load_user_main @ 0x1046a43e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls fwupdater_load_user_file with param_1, the constant 3, and param_2,
 *   returning the boolean result.
 * summary:
 *   This is a thin wrapper that forwards its two arguments to
 *   fwupdater_load_user_file, inserting the literal integer 3 as the second
 *   parameter. It converts the callee's boolean return value to a uint. The specific role
 *   of fwupdater_load_user_file is unknown, so the camera subsystem cannot be
 *   determined.
 * @end */
uint fwupdater_load_user_main(FwUpdater *self,int arg2)
{
  bool bv1;
  
  bv1 = fwupdater_load_user_file(self,3,arg2);
  return (uint)bv1;
}

/* @k10d fwupdater_stat_user_main @ 0x1046a44a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper with param_1, a fixed string pointer, and param_2, returning the
 *   helper's boolean result.
 * summary:
 *   This function is a thin wrapper that invokes fwupdater_stat_user_file,
 *   passing param_1, the address of a string in the firmware image
 *   (s_C__FWDC162D_BIN_105473d0), and param_2. It converts the helper's return value to a
 *   boolean and returns it as an unsigned integer. The specific role of the helper and the
 *   string is not determinable from this code alone.
 * @end */
uint fwupdater_stat_user_main(FwUpdater *self,void *arg2)
{
  bool bv1;
  
  bv1 = fwupdater_stat_user_file(self,s_C__FWDC162D_BIN_105473d0,arg2);
  return (uint)bv1;
}

/* @k10d fwupdater_load_user_both @ 0x1046a45a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with a fixed constant of 5 and returns its boolean result.
 * summary:
 *   This function acts as a thin wrapper around fwupdater_load_user_file. It passes
 *   the first argument, the integer constant 5, and the second argument to the callee. It
 *   then converts the boolean return value of the callee to an unsigned integer and returns
 *   it. The specific role of the constant 5 and the callee's behavior are not determinable
 *   from this snippet alone.
 * @end */
uint fwupdater_load_user_both(FwUpdater *self,int arg2)
{
  bool bv1;
  
  bv1 = fwupdater_load_user_file(self,5,arg2);
  return (uint)bv1;
}

/* @k10d fwupdater_stat_user_both @ 0x1046a466
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls fwupdater_stat_user_file with param_1, a fixed string pointer, and
 *   param_2, returning the boolean result.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   fwupdater_stat_user_file, inserting a fixed pointer to a string in the
 *   firmware image (s_C__FWDC162B_BIN_105473f0) as the second argument. It returns the
 *   boolean result of that call. The specific role of fwupdater_stat_user_file
 *   is unknown, so the exact behavior cannot be determined beyond this forwarding pattern.
 * @end */
uint fwupdater_stat_user_both(FwUpdater *self,void *arg2)
{
  bool bv1;
  
  bv1 = fwupdater_stat_user_file(self,s_C__FWDC162B_BIN_105473f0,arg2);
  return (uint)bv1;
}

/* @k10d fwupdater_load_user_companion @ 0x1046a476
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls fwupdater_load_user_file with param_1, constant 4, and param_2, returning
 *   the boolean result.
 * summary:
 *   This is a thin wrapper that forwards its two arguments to
 *   fwupdater_load_user_file, inserting the constant 4 as the second argument. It
 *   converts the callee's boolean return value to an unsigned integer. The specific role of
 *   fwupdater_load_user_file is unknown, so the subsystem cannot be determined.
 * @end */
uint fwupdater_load_user_companion(FwUpdater *self,int arg2)
{
  bool bv1;
  
  bv1 = fwupdater_load_user_file(self,4,arg2);
  return (uint)bv1;
}

/* @k10d fwupdater_stat_user_companion @ 0x1046a482
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper with param_1, a fixed string pointer, and param_2, returning the
 *   helper's boolean result.
 * summary:
 *   This function is a thin wrapper that invokes fwupdater_stat_user_file,
 *   passing param_1, the global string pointer s_C__FWDC162C_BIN_105473e0, and param_2. It
 *   converts the helper's return value to a boolean and returns it as a uint. The specific
 *   role of the helper and the string is unknown.
 * @end */
uint fwupdater_stat_user_companion(FwUpdater *self,void *arg2)
{
  bool bv1;
  
  bv1 = fwupdater_stat_user_file(self,s_C__FWDC162C_BIN_105473e0,arg2);
  return (uint)bv1;
}

/* @k10d fwupdater_prompt_eject_card @ 0x1046a492
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Sends a message with a NOWAIT flag to a queue and then polls for a response.
 * summary:
 *   The function constructs a message object on the stack and attempts to send it to a
 *   queue located at offset 0x248 of the first parameter using a 'NOWAIT' string. If the
 *   send succeeds, it calls an intermediate function with the original parameters and a
 *   timeout value of 6, then enters a loop polling a second function until it returns a
 *   value other than 1. Finally, it cleans up the message object and returns 1.
 * @end */
uint32_t fwupdater_prompt_eject_card(FwUpdater *self,uint32_t arg2,uint32_t arg3)
{
  int iv1;
  uint16_t *puh2;
  uint32_t auStack_3c[1];
  cls_105ab468 cStack_28;
  
  
  puh2 = (uint16_t *)auStack_3c;
  sd_file_info_new((SdFileInfo *)(uintptr_t)(&cStack_28));
  iv1 = sdfs_locked_stat((SdFsLocked *)(uintptr_t)(self->sd_fs_obj), s_C__NOWAIT_10547400, &cStack_28);
  if (iv1 == 0) {
    puh2[1] = 6;
    fwupdater_draw_text_default(self,arg2,arg3,&DAT_105a8530/*ROM*/,puh2[1]);
    iv1 = sdfs_locked_is_mounted((SdFsLocked *)(uintptr_t)(self->sd_fs_obj), &DAT_1054739e/*ROM*/);
    while (iv1 == 1) {
      iv1 = sdfs_locked_is_mounted((SdFsLocked *)(uintptr_t)(self->sd_fs_obj), &DAT_1054739e/*ROM*/);
    }
  }
  sd_file_info_delete((SdFileInfo *)(uintptr_t)(&cStack_28), 2);
  return 1;
}

/* @k10d fwupdater_alloc_mem_pools @ 0x1046a524
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Allocates three large memory blocks from the system heap and stores their pointers in
 *   global variables.
 * summary:
 *   The function calls get_system_heap and mempool_get_block three times to allocate blocks
 *   of sizes 0x880000, 0x96000, and 0x96000. The resulting pointers are stored in globals
 *   _DAT_800042c0, _DAT_800042c4, and _DAT_800042c8. It also writes two 16-bit values from
 *   ROM to offsets 0x260 and 0x262 of param_1, and calls rtos_copy_0x28c3_bytes_to_low_memory.
 * @end */
void fwupdater_alloc_mem_pools(FwUpdater *self)
{
  void *pvv1;
  
  pvv1 = (void *)get_system_heap();
  _DAT_800042c0/*SDRAM*/ = mempool_get_block(pvv1,(void *)0x880000,0);
  pvv1 = (void *)get_system_heap();
  _DAT_800042c4/*SDRAM*/ = mempool_get_block(pvv1,(void *)0x96000,0);
  pvv1 = (void *)get_system_heap();
  _DAT_800042c8/*SDRAM*/ = mempool_get_block(pvv1,(void *)0x96000,0);
  self->block_count = DAT_10547398/*ROM*/;
  self->reserved_262 = DAT_1054739a/*ROM*/;
  _DAT_800042d0/*SDRAM*/ = DAT_1054739c/*ROM*/;
  rtos_copy_0x28c3_bytes_to_low_memory();
  return;
}

/* @k10d fwupdater_draw_text_default @ 0x1046a5be
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Forwards its five arguments to fwupdater_draw_string with two fields
 *   swapped and a fixed 0xff tail.
 * summary:
 *   This is a thin wrapper that calls fwupdater_draw_string, passing param_1,
 *   param_4, the upper half of param_3, the upper half of param_2, the global DAT_800042c8,
 *   param_5, and the constant 0xff. It performs no other logic and returns void. The
 *   specific subsystem role cannot be determined from this code alone.
 * @end */
void fwupdater_draw_text_default(FwUpdater *self,uint32_t arg2,uint32_t arg3,byte *arg4,
                 uint16_t arg5)
{
  fwupdater_draw_string(self,arg4,((uint16_t)arg3),((uint16_t)arg2),_DAT_800042c8/*SDRAM*/,arg5,0xff);
  return;
}

/* @k10d fwupdater_draw_text_color @ 0x1046a5e6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Passes its six arguments to fwupdater_draw_string with the third and fourth
 *   swapped.
 * summary:
 *   This is a thin wrapper that calls fwupdater_draw_string, forwarding
 *   param_1, param_4, the upper half of param_3, the upper half of param_2, the global
 *   _DAT_800042c8, param_5, and param_6. It performs no other computation or side effects.
 *   The role of the underlying operation is not determinable from this code alone.
 * @end */
void fwupdater_draw_text_color(FwUpdater *self,uint32_t arg2,uint32_t arg3,byte *arg4,
                 uint16_t arg5,uint16_t arg6)
{
  fwupdater_draw_string(self,arg4,((uint16_t)arg3),((uint16_t)arg2),_DAT_800042c8/*SDRAM*/,arg5,arg6);
  return;
}

/* @k10d fwupdater_draw_formatted_text @ 0x1046a60e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Constructs a 12-byte parameter block on the stack and passes it to a handler function.
 * summary:
 *   The function initializes a local 12-byte structure (auStack_44) by calling
 *   format_string_to_buffer_10545140 to populate the first 8 bytes from param_5 and
 *   param_4. It then sets the first 4 bytes to the value of _DAT_800042c8, the 6th byte to
 *   param_6, and the 10th byte to 0xff. Finally, it calls fwupdater_draw_string
 *   with param_1, the constructed structure, and the remaining parameters (param_3,
 *   param_2). The specific subsystem is not identifiable from the provided code and
 *   callees.
 * @end */
void fwupdater_draw_formatted_text(FwUpdater *self,uint32_t arg2,uint32_t arg3,void *arg4,char *arg5,
                 uint16_t arg6)
{
  int *piv1;
  /* stock frame offsets 0x44..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_44[3];
    uint8_t pad_0_[16];
    byte abStack_28[32];
  } frame_;
  piv1 = (int *)frame_.auStack_44;
  format_string_to_buffer_10545140(frame_.abStack_28,arg5,arg4,arg4);
  *piv1 = _DAT_800042c8/*SDRAM*/;
  *(uint16_t *)((int)piv1 + 6) = arg6;
  *(uint16_t *)((int)piv1 + 10) = 0xff;
  fwupdater_draw_string(self,frame_.abStack_28,((uint16_t)arg3),((uint16_t)arg2),*piv1,
               *(uint16_t *)((int)piv1 + 6),*(uint16_t *)((int)piv1 + 10));
  return;
}

/* @k10d fwupdater_clear_screen @ 0x1046a65a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Loops four times, sending five identical entries per iteration via a helper function.
 * summary:
 *   The function iterates four times (controlled by iStack_c). In each iteration, it
 *   initializes a local struct with a pointer from _DAT_800042c8 and two 0xff values, then
 *   calls fwupdater_draw_string five times with incrementing indices (0-4, 5-9,
 *   10-14, 15-19). The callee receives param_1, a constant address &DAT_105a8548, zero, the
 *   index, and the struct fields. The total number of calls to
 *   fwupdater_draw_string is 20.
 * @end */
void fwupdater_clear_screen(FwUpdater *self)
{
  short sv1;
  int *piv2;
  /* stock frame offsets 0x2c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_2c[3];
    uint8_t pad_0_[20];
    int iStack_c;
  } frame_;
  piv2 = (int *)frame_.auStack_2c;
  sv1 = 0;
  frame_.iStack_c = 1;
  do {
    *piv2 = _DAT_800042c8/*SDRAM*/;
    *(uint16_t *)((int)piv2 + 6) = 0xff;
    *(uint16_t *)((int)piv2 + 10) = 0xff;
    fwupdater_draw_string(self,&DAT_105a8548/*ROM*/,0,sv1,*piv2,*(uint16_t *)((int)piv2 + 6),
                 *(uint16_t *)((int)piv2 + 10));
    *piv2 = _DAT_800042c8/*SDRAM*/;
    *(uint16_t *)((int)piv2 + 6) = 0xff;
    *(uint16_t *)((int)piv2 + 10) = 0xff;
    fwupdater_draw_string(self,&DAT_105a8548/*ROM*/,0,sv1 + 1,*piv2,*(uint16_t *)((int)piv2 + 6),
                 *(uint16_t *)((int)piv2 + 10));
    *piv2 = _DAT_800042c8/*SDRAM*/;
    *(uint16_t *)((int)piv2 + 6) = 0xff;
    *(uint16_t *)((int)piv2 + 10) = 0xff;
    fwupdater_draw_string(self,&DAT_105a8548/*ROM*/,0,sv1 + 2,*piv2,*(uint16_t *)((int)piv2 + 6),
                 *(uint16_t *)((int)piv2 + 10));
    *piv2 = _DAT_800042c8/*SDRAM*/;
    *(uint16_t *)((int)piv2 + 6) = 0xff;
    *(uint16_t *)((int)piv2 + 10) = 0xff;
    fwupdater_draw_string(self,&DAT_105a8548/*ROM*/,0,sv1 + 3,*piv2,*(uint16_t *)((int)piv2 + 6),
                 *(uint16_t *)((int)piv2 + 10));
    *piv2 = _DAT_800042c8/*SDRAM*/;
    *(uint16_t *)((int)piv2 + 6) = 0xff;
    *(uint16_t *)((int)piv2 + 10) = 0xff;
    fwupdater_draw_string(self,&DAT_105a8548/*ROM*/,0,sv1 + 4,*piv2,*(uint16_t *)((int)piv2 + 6),
                 *(uint16_t *)((int)piv2 + 10));
    frame_.iStack_c = frame_.iStack_c + -1;
    sv1 = sv1 + 5;
  } while (-1 < frame_.iStack_c);
  return;
}

/* @k10d fwupdater_clear_framebuffers @ 0x1046a71a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * @end */
void fwupdater_clear_framebuffers(uint32_t arg0)
{
  uint32_t *puv1;
  uint32_t *puv2;
  int iv3;
  
  iv3 = 0x3bff;
  puv1 = (uint32_t *)(_DAT_800042c4/*SDRAM*/);
  puv2 = (uint32_t *)(_DAT_800042c8/*SDRAM*/);
  do {
    *puv2 = 0;
    *puv1 = 0;
    puv2[1] = 0;
    puv1[1] = 0;
    puv2[2] = 0;
    puv1[2] = 0;
    puv2[3] = 0;
    puv1[3] = 0;
    puv2[4] = 0;
    puv2 = puv2 + 5;
    puv1[4] = 0;
    iv3 = iv3 + -1;
    puv1 = puv1 + 5;
  } while (-1 < iv3);
  iv3 = 0x1dff;
  do {
    *puv2 = 0x80808080/*SDRAM*/;
    *puv1 = 0x80808080/*SDRAM*/;
    puv2[1] = 0x80808080/*SDRAM*/;
    puv1[1] = 0x80808080/*SDRAM*/;
    puv2[2] = 0x80808080/*SDRAM*/;
    puv1[2] = 0x80808080/*SDRAM*/;
    puv2[3] = 0x80808080/*SDRAM*/;
    puv1[3] = 0x80808080/*SDRAM*/;
    puv2[4] = 0x80808080/*SDRAM*/;
    puv2 = puv2 + 5;
    puv1[4] = 0x80808080/*SDRAM*/;
    iv3 = iv3 + -1;
    puv1 = puv1 + 5;
  } while (-1 < iv3);
  return;
}

/* @k10d fwupdater_draw_string @ 0x1046a798
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Loops over a null-terminated byte array, computing offsets and calling a helper for
 *   each entry.
 * summary:
 *   The function iterates through a byte array (param_2) until a zero byte is found. For
 *   each non-zero byte, it calculates an index into a global table (DAT_7fffbfac) and calls
 *   fwupdater_draw_glyph_bitmap with parameters derived from the loop index, the table
 *   value, and the input arguments. The loop index (param_3) and a second parameter
 *   (param_4) are scaled by 0x18 and 0x30 respectively to form offsets passed to the
 *   callee.
 * @end */
void fwupdater_draw_string(FwUpdater *self,byte *arg2,short arg3,short arg4,int arg5, uint16_t arg6,uint16_t arg7)
{
  byte bv1;
  uint uv2;
  int iv3;
  int *piv4;
  int aiStack_2c [3];
  
  piv4 = aiStack_2c;
  uv2 = (uint)(ushort)arg3 * 0x18;
  bv1 = *arg2;
  while (bv1 != 0) {
    iv3 = *(int *)((bv1 - 0x20) * 4 + -0x7fffbfac);
    *piv4 = arg5;
    *(uint16_t *)((int)piv4 + 6) = arg6;
    *(uint16_t *)((int)piv4 + 10) = arg7;
    fwupdater_draw_glyph_bitmap((uint32_t)(self),(byte *)(iv3 + -0x7fffe604),(int)(uv2 & 0xffff), (uint)(ushort)arg4 * 0x30 & 0xffff,(int)(*piv4),(ushort)(*(ushort *)((int)piv4 + 6)), (ushort)(*(ushort *)((int)piv4 + 10)));
    uv2 = (uv2 & 0xffff) + 0x18;
    arg2 = arg2 + 1;
    bv1 = *arg2;
  }
  return;
}

/* @k10d fwupdater_draw_glyph_bitmap @ 0x1046a808
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * @end */
void fwupdater_draw_glyph_bitmap(uint32_t arg1,byte *arg2,int arg3,uint arg4,int arg5,
                 ushort arg6,ushort arg7)
{
  byte bv1;
  uint8_t uv2;
  uint8_t uv3;
  uint8_t uv4;
  uint8_t uv5;
  uint8_t uv6;
  uint8_t uv7;
  byte *pbv8;
  uint8_t *puv9;
  byte *pbv10;
  uint uv11;
  int iv12;
  uint uv13;
  byte bv14;
  ushort uv16;
  uint8_t *puv15;
  int iv17;
  uint uv18;
  uint8_t *puStack_290;
  int iStack_288;
  byte *pbStack_274;
  uint8_t *puStack_270;
  uint8_t *puStack_26c;
  byte local_250 [576];
  uint8_t auStack_10 [4];
  uint8_t auStack_c [4];
  uint8_t auStack_8 [4];
  
  puStack_290 = (uint8_t *)(arg5 + arg3 + (arg4 & 0xffff) * 0x280);
  iv17 = ((int)arg4 >> 1) * 0x140;
  iv12 = arg3 >> 1;
  puStack_26c = (uint8_t *)(arg5 + 0x4b000 + iv17 + iv12);
  puStack_270 = (uint8_t *)(arg5 + 0x5dc00 + iv17 + iv12);
  pbStack_274 = (byte *)(arg5 + 0x70800 + (arg4 & 0xffff) * 0x140 + iv12);
  iv17 = (uint)arg6 * 3;
  uv2 = *(uint8_t *)(iv17 + -0x7fffbe0c);
  uv3 = *(uint8_t *)(iv17 + -0x7fffbe0a);
  uv4 = *(uint8_t *)(iv17 + -0x7fffbe0b);
  if (arg7 == 0xff) {
    uv5 = 0;
    uv7 = 0x80;
    uv6 = 0x80;
  }
  else {
    iv17 = (uint)arg7 * 3;
    uv5 = *(uint8_t *)(iv17 + -0x7fffbe0c);
    uv6 = *(uint8_t *)(iv17 + -0x7fffbe0a);
    uv7 = *(uint8_t *)(iv17 + -0x7fffbe0b);
  }
  for (iv17 = 0; iv17 < (int)sizeof(local_250); iv17++) {
    local_250[iv17] = 0;
  }
  pbv8 = local_250;
  iv17 = 0;
  do {
    uv16 = 0;
    do {
      switch(*arg2) {
      case 3:
        *pbv8 = 0;
        pbv8[1] = 0;
        pbv8[2] = 0;
        pbv8 = pbv8 + 3;
        uv16 = uv16 + 3;
        break;
      case 0xc:
        iv12 = 1;
        do {
          *pbv8 = 0;
          pbv8[1] = 0;
          pbv8[2] = 0;
          iv12 = iv12 + -1;
          pbv8 = pbv8 + 3;
        } while (-1 < iv12);
        uv16 = uv16 + 6;
        break;
      case 0xf:
        iv12 = 2;
        do {
          *pbv8 = 0;
          pbv8[1] = 0;
          pbv8[2] = 0;
          pbv8[3] = 0;
          iv12 = iv12 + -1;
          pbv8 = pbv8 + 4;
        } while (-1 < iv12);
        uv16 = uv16 + 0xc;
        break;
      case 0x33:
        if (pbv8 >= local_250 + 3) {
          *pbv8 = pbv8[-3];
          pbv8[1] = pbv8[-2];
          pbv8[2] = pbv8[-1];
        }
        pbv8 = pbv8 + 3;
        uv16 = uv16 + 3;
        break;
      case 0x3c:
        if (pbv8 >= local_250 + 6) {
          *pbv8 = pbv8[-6];
          pbv8[1] = pbv8[-5];
        }
        pbv8 = pbv8 + 2;
        uv16 = uv16 + 2;
        break;
      case 0x3f:
        if (pbv8 >= local_250 + 6) {
          *pbv8 = pbv8[-6];
          pbv8[1] = pbv8[-5];
          pbv8[2] = pbv8[-4];
        }
        pbv8 = pbv8 + 3;
        uv16 = uv16 + 3;
        break;
      case 0xc0:
        *pbv8 = 0x55;
        pbv8[1] = 0x55;
        pbv8[2] = 0x55;
        pbv8 = pbv8 + 3;
        uv16 = uv16 + 3;
        break;
      case 0xc3:
        if (pbv8 >= local_250 + 6) {
          pbv10 = pbv8 + -6;
          iv12 = 1;
          do {
            *pbv8 = *pbv10;
            pbv8[1] = pbv10[1];
            pbv8[2] = pbv10[2];
            pbv8 = pbv8 + 3;
            iv12 = iv12 + -1;
            pbv10 = pbv10 + 3;
          } while (-1 < iv12);
        } else {
          pbv8 = pbv8 + 6;
        }
        uv16 = uv16 + 6;
        break;
      case 0xcc:
        *pbv8 = 0xaa;
        pbv8[1] = 0xaa;
        pbv8[2] = 0xaa;
        pbv8 = pbv8 + 3;
        uv16 = uv16 + 3;
        break;
      case 0xcf:
        if (pbv8 >= local_250 + 6) {
          pbv10 = pbv8 + -6;
          iv12 = 1;
          do {
            *pbv8 = *pbv10;
            pbv8[1] = pbv10[1];
            pbv8[2] = pbv10[2];
            pbv8 = pbv8 + 3;
            iv12 = iv12 + -1;
            pbv10 = pbv10 + 3;
          } while (-1 < iv12);
        } else {
          pbv8 = pbv8 + 6;
        }
        uv16 = uv16 + 6;
        break;
      case 0xf0:
        *pbv8 = 0;
        pbv8[1] = 0;
        pbv8 = pbv8 + 2;
        uv16 = uv16 + 2;
        break;
      case 0xf3:
        *pbv8 = 0x55;
        pbv8[1] = 0x55;
        pbv8 = pbv8 + 2;
        uv16 = uv16 + 2;
        break;
      case 0xfc:
        *pbv8 = 0xaa;
        pbv8[1] = 0xaa;
        pbv8 = pbv8 + 2;
        uv16 = uv16 + 2;
        break;
      case 0xff:
        if (pbv8 >= local_250 + 6) {
          pbv10 = pbv8 + -6;
          iv12 = 2;
          do {
            *pbv8 = *pbv10;
            pbv8[1] = pbv10[1];
            pbv8[2] = pbv10[2];
            pbv8[3] = pbv10[3];
            pbv8 = pbv8 + 4;
            iv12 = iv12 + -1;
            pbv10 = pbv10 + 4;
          } while (-1 < iv12);
        } else {
          pbv8 = pbv8 + 12;
        }
        uv16 = uv16 + 0xc;
        break;
      default:
      case 4:
      case 5:
      case 6:
      case 7:
      case 8:
      case 9:
      case 10:
      case 0xb:
      case 0xd:
      case 0xe:
      case 0x10:
      case 0x11:
      case 0x12:
      case 0x13:
      case 0x14:
      case 0x15:
      case 0x16:
      case 0x17:
      case 0x18:
      case 0x19:
      case 0x1a:
      case 0x1b:
      case 0x1c:
      case 0x1d:
      case 0x1e:
      case 0x1f:
      case 0x20:
      case 0x21:
      case 0x22:
      case 0x23:
      case 0x24:
      case 0x25:
      case 0x26:
      case 0x27:
      case 0x28:
      case 0x29:
      case 0x2a:
      case 0x2b:
      case 0x2c:
      case 0x2d:
      case 0x2e:
      case 0x2f:
      case 0x30:
      case 0x31:
      case 0x32:
      case 0x34:
      case 0x35:
      case 0x36:
      case 0x37:
      case 0x38:
      case 0x39:
      case 0x3a:
      case 0x3b:
      case 0x3d:
      case 0x3e:
      case 0x40:
      case 0x41:
      case 0x42:
      case 0x43:
      case 0x44:
      case 0x45:
      case 0x46:
      case 0x47:
      case 0x48:
      case 0x49:
      case 0x4a:
      case 0x4b:
      case 0x4c:
      case 0x4d:
      case 0x4e:
      case 0x4f:
      case 0x50:
      case 0x51:
      case 0x52:
      case 0x53:
      case 0x54:
      case 0x55:
      case 0x56:
      case 0x57:
      case 0x58:
      case 0x59:
      case 0x5a:
      case 0x5b:
      case 0x5c:
      case 0x5d:
      case 0x5e:
      case 0x5f:
      case 0x60:
      case 0x61:
      case 0x62:
      case 99:
      case 100:
      case 0x65:
      case 0x66:
      case 0x67:
      case 0x68:
      case 0x69:
      case 0x6a:
      case 0x6b:
      case 0x6c:
      case 0x6d:
      case 0x6e:
      case 0x6f:
      case 0x70:
      case 0x71:
      case 0x72:
      case 0x73:
      case 0x74:
      case 0x75:
      case 0x76:
      case 0x77:
      case 0x78:
      case 0x79:
      case 0x7a:
      case 0x7b:
      case 0x7c:
      case 0x7d:
      case 0x7e:
      case 0x7f:
      case 0x80:
      case 0x81:
      case 0x82:
      case 0x83:
      case 0x84:
      case 0x85:
      case 0x86:
      case 0x87:
      case 0x88:
      case 0x89:
      case 0x8a:
      case 0x8b:
      case 0x8c:
      case 0x8d:
      case 0x8e:
      case 0x8f:
      case 0x90:
      case 0x91:
      case 0x92:
      case 0x93:
      case 0x94:
      case 0x95:
      case 0x96:
      case 0x97:
      case 0x98:
      case 0x99:
      case 0x9a:
      case 0x9b:
      case 0x9c:
      case 0x9d:
      case 0x9e:
      case 0x9f:
      case 0xa0:
      case 0xa1:
      case 0xa2:
      case 0xa3:
      case 0xa4:
      case 0xa5:
      case 0xa6:
      case 0xa7:
      case 0xa8:
      case 0xa9:
      case 0xaa:
      case 0xab:
      case 0xac:
      case 0xad:
      case 0xae:
      case 0xaf:
      case 0xb0:
      case 0xb1:
      case 0xb2:
      case 0xb3:
      case 0xb4:
      case 0xb5:
      case 0xb6:
      case 0xb7:
      case 0xb8:
      case 0xb9:
      case 0xba:
      case 0xbb:
      case 0xbc:
      case 0xbd:
      case 0xbe:
      case 0xbf:
      case 0xc1:
      case 0xc2:
      case 0xc4:
      case 0xc5:
      case 0xc6:
      case 199:
      case 200:
      case 0xc9:
      case 0xca:
      case 0xcb:
      case 0xcd:
      case 0xce:
      case 0xd0:
      case 0xd1:
      case 0xd2:
      case 0xd3:
      case 0xd4:
      case 0xd5:
      case 0xd6:
      case 0xd7:
      case 0xd8:
      case 0xd9:
      case 0xda:
      case 0xdb:
      case 0xdc:
      case 0xdd:
      case 0xde:
      case 0xdf:
      case 0xe0:
      case 0xe1:
      case 0xe2:
      case 0xe3:
      case 0xe4:
      case 0xe5:
      case 0xe6:
      case 0xe7:
      case 0xe8:
      case 0xe9:
      case 0xea:
      case 0xeb:
      case 0xec:
      case 0xed:
      case 0xee:
      case 0xef:
      case 0xf1:
      case 0xf2:
      case 0xf4:
      case 0xf5:
      case 0xf6:
      case 0xf7:
      case 0xf8:
      case 0xf9:
      case 0xfa:
      case 0xfb:
      case 0xfd:
      case 0xfe:
        *pbv8 = *arg2;
        pbv8 = pbv8 + 1;
        uv16 = uv16 + 1;
      }
      arg2 = arg2 + 1;
    } while (uv16 < 6);
    iv17 = iv17 + 1;
  } while (iv17 < 0x30);
  iv17 = 0;
  pbv8 = local_250;
  auStack_10[0] = uv5;
  auStack_10[1] = 0;
  auStack_10[2] = uv2;
  auStack_10[3] = uv2;
  do {
    iv12 = 1;
    puv9 = puStack_290;
    do {
      uv13 = (uint)*pbv8;
      *puv9 = auStack_10[(int)uv13 >> 6];
      puv9[1] = auStack_10[(int)uv13 >> 4 & 3];
      puv9[2] = auStack_10[(int)uv13 >> 2 & 3];
      puv9[3] = auStack_10[uv13 & 3];
      uv13 = (uint)pbv8[1];
      puv9[4] = auStack_10[(int)uv13 >> 6];
      puv9[5] = auStack_10[(int)uv13 >> 4 & 3];
      puv9[6] = auStack_10[(int)uv13 >> 2 & 3];
      puv9[7] = auStack_10[uv13 & 3];
      uv13 = (uint)pbv8[2];
      pbv8 = pbv8 + 3;
      puv9[8] = auStack_10[(int)uv13 >> 6];
      puv9[9] = auStack_10[(int)uv13 >> 4 & 3];
      puv9[10] = auStack_10[(int)uv13 >> 2 & 3];
      puv9[0xb] = auStack_10[uv13 & 3];
      iv12 = iv12 + -1;
      puv9 = puv9 + 0xc;
    } while (-1 < iv12);
    puStack_290 = puStack_290 + 0x280;
    iv17 = iv17 + 1;
  } while (iv17 < 0x30);
  auStack_c[0] = uv6;
  auStack_c[1] = 0x80;
  pbv8 = local_250;
  auStack_c[2] = uv3;
  auStack_c[3] = uv3;
  auStack_8[1] = 0x80;
  auStack_8[0] = uv7;
  uv13 = 0;
  auStack_8[2] = uv4;
  auStack_8[3] = uv4;
  do {
    if ((uv13 & 1) == 0) {
      pbv8 = pbv8 + 6;
    }
    else {
      iv17 = 1;
      puv9 = puStack_26c;
      puv15 = puStack_270;
      do {
        bv14 = *pbv8;
        uv18 = (int)(uint)bv14 >> 4 & 3;
        *puv9 = auStack_c[uv18];
        uv11 = bv14 & 3;
        *puv15 = auStack_8[uv18];
        puv9[1] = auStack_c[uv11];
        puv15[1] = auStack_8[uv11];
        bv14 = pbv8[1];
        uv11 = (int)(uint)bv14 >> 4 & 3;
        puv9[2] = auStack_c[uv11];
        puv15[2] = auStack_8[uv11];
        uv11 = bv14 & 3;
        puv9[3] = auStack_c[uv11];
        puv15[3] = auStack_8[uv11];
        bv14 = pbv8[2];
        pbv8 = pbv8 + 3;
        uv11 = (int)(uint)bv14 >> 4 & 3;
        puv9[4] = auStack_c[uv11];
        puv15[4] = auStack_8[uv11];
        uv11 = bv14 & 3;
        puv9[5] = auStack_c[uv11];
        puv15[5] = auStack_8[uv11];
        puv15 = puv15 + 6;
        iv17 = iv17 + -1;
        puv9 = puv9 + 6;
      } while (-1 < iv17);
      puStack_26c = puStack_26c + 0x140;
      puStack_270 = puStack_270 + 0x140;
    }
    uv13 = uv13 + 1;
  } while ((int)uv13 < 0x30);
  pbv8 = local_250;
  iv17 = 0;
  do {
    iStack_288 = 1;
    pbv10 = pbStack_274;
    do {
      bv1 = *pbv8;
      uv13 = (uint)bv1;
      bv14 = 0;
      if (((int)uv13 >> 6 != 0) || (arg7 != 0xff)) {
        bv14 = 0xe0;
      }
      if ((((int)uv13 >> 4 & 3U) != 0) || (arg7 != 0xff)) {
        bv14 = bv14 | 0xe;
      }
      if ((bv14 == 0xe0) || (bv14 == 0xf0)) {
        bv14 = 0xc0;
LAB_1046ad76:
        if (bv14 == 0xf) goto LAB_1046ad7a;
      }
      else {
        if (bv14 != 0xe) goto LAB_1046ad76;
LAB_1046ad7a:
        bv14 = 0xc;
      }
      *pbv10 = bv14;
      bv14 = 0;
      if ((((int)uv13 >> 2 & 3U) != 0) || (arg7 != 0xff)) {
        bv14 = 0xe0;
      }
      if (((bv1 & 3) != 0) || (arg7 != 0xff)) {
        bv14 = bv14 | 0xe;
      }
      if ((bv14 == 0xe0) || (bv14 == 0xf0)) {
        bv14 = 0xc0;
LAB_1046adba:
        if (bv14 == 0xf) goto LAB_1046adbe;
      }
      else {
        if (bv14 != 0xe) goto LAB_1046adba;
LAB_1046adbe:
        bv14 = 0xc;
      }
      pbv10[1] = bv14;
      bv1 = pbv8[1];
      uv13 = (uint)bv1;
      bv14 = 0;
      if (((int)uv13 >> 6 != 0) || (arg7 != 0xff)) {
        bv14 = 0xe0;
      }
      if ((((int)uv13 >> 4 & 3U) != 0) || (arg7 != 0xff)) {
        bv14 = bv14 | 0xe;
      }
      if ((bv14 == 0xe0) || (bv14 == 0xf0)) {
        bv14 = 0xc0;
LAB_1046ae0a:
        if (bv14 == 0xf) goto LAB_1046ae0e;
      }
      else {
        if (bv14 != 0xe) goto LAB_1046ae0a;
LAB_1046ae0e:
        bv14 = 0xc;
      }
      pbv10[2] = bv14;
      bv14 = 0;
      if ((((int)uv13 >> 2 & 3U) != 0) || (arg7 != 0xff)) {
        bv14 = 0xe0;
      }
      if (((bv1 & 3) != 0) || (arg7 != 0xff)) {
        bv14 = bv14 | 0xe;
      }
      if ((bv14 == 0xe0) || (bv14 == 0xf0)) {
        bv14 = 0xc0;
LAB_1046ae4e:
        if (bv14 == 0xf) goto LAB_1046ae52;
      }
      else {
        if (bv14 != 0xe) goto LAB_1046ae4e;
LAB_1046ae52:
        bv14 = 0xc;
      }
      pbv10[3] = bv14;
      bv1 = pbv8[2];
      uv13 = (uint)bv1;
      pbv8 = pbv8 + 3;
      bv14 = 0;
      if (((int)uv13 >> 6 != 0) || (arg7 != 0xff)) {
        bv14 = 0xe0;
      }
      if ((((int)uv13 >> 4 & 3U) != 0) || (arg7 != 0xff)) {
        bv14 = bv14 | 0xe;
      }
      if ((bv14 == 0xe0) || (bv14 == 0xf0)) {
        bv14 = 0xc0;
LAB_1046aea6:
        if (bv14 == 0xf) goto LAB_1046aeaa;
      }
      else {
        if (bv14 != 0xe) goto LAB_1046aea6;
LAB_1046aeaa:
        bv14 = 0xc;
      }
      pbv10[4] = bv14;
      bv14 = 0;
      if ((((int)uv13 >> 2 & 3U) != 0) || (arg7 != 0xff)) {
        bv14 = 0xe0;
      }
      if (((bv1 & 3) != 0) || (arg7 != 0xff)) {
        bv14 = bv14 | 0xe;
      }
      if ((bv14 == 0xe0) || (bv14 == 0xf0)) {
        bv14 = 0xc0;
LAB_1046aef2:
        if (bv14 == 0xf) goto LAB_1046aef6;
      }
      else {
        if (bv14 != 0xe) goto LAB_1046aef2;
LAB_1046aef6:
        bv14 = 0xc;
      }
      pbv10[5] = bv14;
      pbv10 = pbv10 + 6;
      iStack_288 = iStack_288 + -1;
    } while (-1 < iStack_288);
    pbStack_274 = pbStack_274 + 0x140;
    iv17 = iv17 + 1;
    if (0x2f < iv17) {
      return;
    }
  } while( true );
}
