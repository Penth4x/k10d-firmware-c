/* ---------------------------------------------------------------------------
 * fw_updater.c — FwUpdater class (vtable 0x105a8040, 0x294 bytes, 18 methods)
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
#include "cpucom_spi_driver.h"
#include "cpucom_poll_timeout.h"
#include "cpucom_mgr.h"
#include "osd_blitter.h"
#include "fw_version.h"
#include "cpucom_ring.h"
#include "fw_updater.h"
#include "ram_flasher.h"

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
  vptr2 = (void *)get_or_init_sram_buffer_104277bc();
  uval3 = read_table_entry_field(vptr2, 0x4d);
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
    cls_1059e4e0_new((uint32_t *)(void *)self);
    self->vtable = 0x105a8040/*ROM*/;
    heap_alloc_one_byte_1045926e((int)&self->model_info);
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
    heap_free_if_flagged(&self->model_info, 2);
    reset_vtable_and_free_if_flagged_10428264((cls_1059e4e0 *)(void *)self, 0);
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
 *   sd_file_lookup_locked with a member at offset 0x248 and a global pointer, and if
 *   successful, execute a series of four helper functions (call_helper_fifteen_times, and
 *   three others) before finalizing with call_helper_with_lock_10481298. The specific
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
      val2 = sd_file_lookup_locked(self->sd_fs_obj, &DAT_1054739e/*ROM*/);
      if (val2 != 0) {
        call_helper_fifteen_times(self);
        fwupdater_flash_user_both(self);
        fwupdater_flash_user_main(self);
        fwupdater_flash_user_companion(self);
        call_helper_with_lock_10481298((int)self->sd_fs_obj, &DAT_1054739e/*ROM*/);
      }
    }
  }
  else {
    fwupdater_init_kb_paths(self, 0, r6_in, r7_in);
    val2 = sd_file_lookup_locked(self->sd_fs_obj, &DAT_1054739e/*ROM*/);
    if (val2 != 0) {
      call_helper_fifteen_times(self);
      fwupdater_flash_factory_both(self);
      fwupdater_flash_factory_main(self);
      fwupdater_flash_factory_companion(self);
      call_helper_with_lock_10481298((int)self->sd_fs_obj, &DAT_1054739e/*ROM*/);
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
  self->sd_fs_obj = *(void **)(get_or_create_camera_object() + 0xc);

  /* Populate notify_obj and table_0x8a_val from SRAM config table entries 0x7f and 0x8a. */
  self->notify_obj = (void *)read_table_entry_field(get_or_init_sram_buffer_104277bc(), 0x7f);
  self->table_0x8a_val = read_table_entry_field(get_or_init_sram_buffer_104277bc(), 0x8a);

  /* Populate sensor_field from sensor singleton (+4). */
  self->sensor_field = *(uint32_t *)(osd_blitter_get_sensor() + 4);

  /* Clear kb_model_override. */
  self->kb_model_override = 0;

  /* Format model ID into cfg buffer using "%03d" template. */
  format_string_to_buffer_10545140(&cfg_buf.cfg_hi, &DAT_105a8068/*ROM*/,
                                    get_kernel_object_id((int)&self->model_info), cfg);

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
    self->model_id = get_kernel_object_id((int)&self->model_info);
  } else {
    self->model_id = self->kb_model_override;
  }

  /* Store current firmware version words. */
  self->current_fw_version_hi = return_global_word_104592ce();
  self->current_fw_version_lo = return_global_word_104592d8((int)&self->model_info);

  /* Copy "PENTAX K10D" to fixed SDRAM for display. */
  copy_null_terminated_string((void *)0x800042d2/*SDRAM*/,
                               (void *)return_pentax_k10d_string_104592f4((int)&self->model_info));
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
  result = call_helper_with_temp_object((int)self, s_C__KBCHG_BIN_1054740a, (void *)(&frame_.file_size));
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
      forward_params_to_helper_1046a5be(self, 2, (uint)lcd_col, (void *)(&DAT_105a8074/*ROM*/), 4);

      /* Draw "%03d" (model number) on LCD row 2. */
      lcd_col = _DAT_800042d0/*SDRAM*/ + 3;
      build_and_send_param_struct_1046a60e(self, 2, (uint)lcd_col, (void *)self->kb_model_override, (char *)(&DAT_105a8078/*ROM*/), 4);

      /* Draw " DETECT.   " on LCD row 2. */
      lcd_col = _DAT_800042d0/*SDRAM*/ + 6;
      forward_params_to_helper_1046a5be(self, 2, (uint)lcd_col, (void *)(&DAT_105a8080/*ROM*/), 4);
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
  ok = call_helper_with_offset_arg_1046a26c((int)self, file_size_buf);
  if (ok != 0) {
    /* [2] Allocate SDRAM staging pools, release old slots, notify. */
    allocate_large_memory_pools(self);
    release_two_object_slots_10468866(self);
    deactivate_object_with_wait_loop(self, RAMFLASH_TARGET_MAIN);
    set_flag_with_notify(self->notify_obj);

    /* [3] Load image from SD into SDRAM. */
    ok = call_helper_with_zero_arg_1046a260(self, _DAT_800042c0/*SDRAM*/);
    if (ok == 0) {
      select_and_send_mode_config(self, RAMFLASH_MODE_FACTORY);
    } else {
      /* [4] Fill model_id + running version, verify header markers. */
      fwupdater_fill_model_and_version(self);
      ok = fwupdate_check_markers_1046861c(self, FW_SECTION_MAIN);
      if (ok == 0) {
        select_and_call_two_variants((int)self, RAMFLASH_MODE_FACTORY);
      } else {
        /* [5] FACTORY mode: NO version guard, NO LCD confirmation. */
        process_object_state_transition_10468c92((int)self, RAMFLASH_MODE_FACTORY);
        poll_subobject_until_idle_10468d6c(self);

        /* [6] Write exposure param blocks, copy SRAM NOR flasher + rodata, jump to ramflash. */
        write_exposure_param_blocks(self, (uint)(ushort)self->block_count,
                                    (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1), RAMFLASH_MODE_FACTORY);
        send_nowait_message_and_wait(self, (uint)(ushort)((short)self->block_count + 4),
                                     (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1));
        poll_subobject_until_idle_10468e0c(self);
        process_object_with_wait_loop(self);
        copy_564_bytes_to_sram();
        copy_rodata_to_sram_10008114();
        ramflash_8000067e(RAMFLASH_TARGET_MAIN, RAMFLASH_MODE_FACTORY);
      }
    }

    /* Final cleanup and halt. */
    wait_and_release_subsystem(self);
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
 *   [6] Query companion MCU version via CPUCOM 'N' (poll_and_query_object_state),
 *       write sequential data entries + exposure param blocks, flash companion blocks.
 *   [7] Call cleanup subroutine, deinit sub-object, __halt().
 * @end */
uint32_t fwupdater_flash_factory_companion(FwUpdater *self)
{
  int ok;
  uint8_t file_size_buf[4];

  /* [1] Probe SD for self->kb_companion_path (KB421C.BIN). */
  ok = call_helper_with_offset_620((int)self, file_size_buf);
  if (ok == 0) {
    return 0;
  }

  /* [2] Allocate SDRAM staging pools, release old slots, notify. */
  allocate_large_memory_pools(self);
  release_two_object_slots_10468866(self);
  deactivate_object_with_wait(self, RAMFLASH_TARGET_COMPANION);
  set_flag_with_notify(self->notify_obj);

  /* [3] Load image from SD into SDRAM. */
  ok = call_helper_with_flag_one_1046a298(self, _DAT_800042c0/*SDRAM*/);
  if (ok == 0) {
    select_and_send_mode_config(self, RAMFLASH_MODE_FACTORY);
  } else {
    /* [4] Fill model_id + running version, verify header markers. */
    fwupdater_fill_model_and_version(self);
    ok = fwupdate_check_markers_1046861c(self, FW_SECTION_COMPANION);
    if (ok == 0) {
      select_and_call_two_variants((int)self, RAMFLASH_MODE_FACTORY);
    } else {
      /* [5] FACTORY mode: NO version guard, NO LCD confirmation. */
      release_object_with_wait((int)self, RAMFLASH_MODE_FACTORY);
      clear_field_at_offset_0x240(self);
      wait_for_pointer_flag_clear_10468d2e(self);

      /* [6] Query companion MCU version via CPUCOM 'N'. */
      ok = poll_and_query_object_state(self);
      if (ok == 0) {
        write_two_config_blocks_10469cf0(self, RAMFLASH_MODE_FACTORY);
      } else {
        /* Write sequential data entries + exposure param blocks, flash companion. */
        write_sequential_data_entries(self, (uint)(ushort)self->block_count,
                                      (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1), RAMFLASH_MODE_FACTORY);
        send_nowait_message_and_wait(self, (uint)(ushort)((short)self->block_count + 4),
                                     (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1));
        wait_for_subobject_flag_clear_10468dce(self);
        ok = fwupdater_flash_companion_blocks(self, RAMFLASH_TARGET_COMPANION, RAMFLASH_MODE_FACTORY);
        if (ok != 0) {
          /* [7] Call cleanup subroutine, deinit sub-object, halt. */
          call_subroutine_on_struct_field(self);
          deinit_subobject_at_offset_0x240(self);
          __halt();
        }
      }
    }
  }

  /* Final cleanup and halt. */
  wait_and_release_subsystem(self);
  call_subroutine_on_struct_field(self);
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
 *   [6] Query companion MCU version via CPUCOM 'N' (poll_and_query_object_state),
 *       write sequential data entries + exposure param blocks, flash companion blocks.
 *   [7] Copy SRAM NOR flasher + rodata, jump to ramflash_8000067e(RAMFLASH_TARGET_BOTH, RAMFLASH_MODE_FACTORY), __halt().
 * @end */
uint32_t fwupdater_flash_factory_both(FwUpdater *self)
{
  int ok;
  uint32_t file_size_buf;

  file_size_buf = 0;
  /* [1] Probe SD for self->kb_both_path (KB421B.BIN). */
  ok = call_helper_with_offset_0x284((int)self, &file_size_buf);
  if (ok != 0) {
    /* [2] Allocate SDRAM staging pools, release old slots, notify. */
    allocate_large_memory_pools(self);
    release_two_object_slots_10468866(self);
    deactivate_object_with_wait(self, RAMFLASH_TARGET_BOTH);
    set_flag_with_notify(self->notify_obj);

    /* [3] Load image from SD into SDRAM. */
    ok = call_helper_with_constant_two_1046a27c(self, _DAT_800042c0/*SDRAM*/);
    if (ok == 0) {
      select_and_send_mode_config(self, RAMFLASH_MODE_FACTORY);
    } else {
      /* [4] Fill model_id + running version, verify header markers. */
      fwupdater_fill_model_and_version(self);
      ok = fwupdate_check_markers_1046861c(self, FW_SECTION_MAIN);
      if ((ok == 0) || (ok = fwupdate_check_markers_1046861c(self, FW_SECTION_COMPANION), ok == 0)) {
        select_and_call_two_variants((int)self, RAMFLASH_MODE_FACTORY);
      } else {
        /* [5] FACTORY mode: NO version guard, NO LCD confirmation. */
        release_object_with_wait((int)self, RAMFLASH_MODE_FACTORY);
        clear_field_at_offset_0x240(self);
        wait_for_pointer_flag_clear_10468d2e(self);

        /* [6] Query companion MCU version via CPUCOM 'N'. */
        ok = poll_and_query_object_state(self);
        if (ok == 0) {
          write_two_config_blocks_10469cf0(self, RAMFLASH_MODE_FACTORY);
        } else {
          /* Write sequential data entries + exposure param blocks, flash companion. */
          write_sequential_data_entries(self, (uint)(ushort)self->block_count,
                                        (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1), RAMFLASH_MODE_FACTORY);
          write_exposure_param_blocks(self, (uint)(ushort)((short)self->block_count + 3),
                                      (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1), RAMFLASH_MODE_FACTORY);
          send_nowait_message_and_wait(self, (uint)(ushort)((short)self->block_count + 6),
                                       (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1));
          wait_for_subobject_flag_clear_10468dce(self);
          ok = fwupdater_flash_companion_blocks(self, RAMFLASH_TARGET_BOTH, RAMFLASH_MODE_FACTORY);
          if (ok != 0) {
            /* [7] Copy SRAM NOR flasher + rodata, jump to ramflash. */
            call_subroutine_on_struct_field(self);
            teardown_object_at_offset_0x240(self);
            copy_564_bytes_to_sram();
            copy_rodata_to_sram_10008114();
            ramflash_8000067e(RAMFLASH_TARGET_BOTH, RAMFLASH_MODE_FACTORY);
          }
        }
      }
    }

    /* Final cleanup and halt. */
    wait_and_release_subsystem(self);
    call_subroutine_on_struct_field(self);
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
 *   [5] USER mode: enforce 32-bit version downgrade guard (fwupdate_check_version_104686f2)
 *       + LCD YES/NO confirmation (poll_object_state_until_change). FACTORY mode skips both.
 *   [6] Copy SRAM NOR flasher + rodata, jump to ramflash_8000067e(RAMFLASH_TARGET_MAIN, RAMFLASH_MODE_USER), __halt().
 * @end */
uint32_t fwupdater_flash_user_main(FwUpdater *self)
{
  uint found;
  int ok;
  uint8_t file_size_buf[4];

  /* [1] Probe SD for C:\FWDC162D.BIN (main image). */
  found = call_helper_with_string_arg_1046a44a(self, file_size_buf);
  if (found != 0) {
    /* [2] Allocate SDRAM staging pools, release old slots, notify. */
    allocate_large_memory_pools(self);
    release_two_object_slots_10468866(self);
    deactivate_object_with_wait(self, RAMFLASH_TARGET_MAIN);
    set_flag_with_notify(self->notify_obj);

    /* [3] Load image from SD into SDRAM. */
    ok = call_helper_with_constant_three_1046a43e(self, _DAT_800042c0/*SDRAM*/);
    if (ok == 0) {
      select_and_send_mode_config(self, RAMFLASH_MODE_USER);
    } else {
      /* [4] Fill model_id + running version, verify header markers. */
      fwupdater_fill_model_and_version(self);
      ok = fwupdate_check_markers_1046861c(self, FW_SECTION_MAIN);
      if (ok == 0) {
        select_and_call_two_variants((int)self, RAMFLASH_MODE_USER);
      } else {
        /* [5] USER mode: enforce version downgrade guard + LCD YES/NO confirmation. */
        ok = fwupdate_check_version_104686f2((int)self, FW_SECTION_MAIN);
        if (ok == 0) {
          write_three_entries_if_flag_not_one(self, RAMFLASH_MODE_USER);
        } else {
          /* Release old object and prepare for flash. */
          release_object_with_wait((int)self, RAMFLASH_MODE_USER);
          clear_field_at_offset_0x240(self);
          wait_for_pointer_flag_clear_10468d2e(self);

          /* [6] LCD YES/NO confirmation + copy SRAM NOR flasher + rodata, jump to ramflash. */
          ok = poll_object_state_until_change(self, RAMFLASH_TARGET_MAIN);
          if (ok != 0) {
            wait_for_subobject_flag_clear_10468dce(self);
            teardown_object_at_offset_0x240(self);
            copy_564_bytes_to_sram();
            copy_rodata_to_sram_10008114();
            ramflash_8000067e(RAMFLASH_TARGET_MAIN, RAMFLASH_MODE_USER);
          }
        }
      }
    }

    /* Final cleanup and halt. */
    wait_and_release_subsystem(self);
    call_subroutine_on_struct_field(self);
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
 *   [5] USER mode: enforce 32-bit version downgrade guard (fwupdate_check_version_104686f2)
 *       + LCD YES/NO confirmation (poll_object_state_until_change). FACTORY mode skips both.
 *   [6] Query companion MCU version via CPUCOM 'N' (poll_and_query_object_state),
 *       flash companion blocks (up to DAT_10547394=3 retries).
 *   [7] Call cleanup subroutine, deinit sub-object, __halt().
 * @end */
uint32_t fwupdater_flash_user_companion(FwUpdater *self)
{
  uint found;
  int ok;
  uint8_t file_size_buf[4];

  /* [1] Probe SD for C:\FWDC162C.BIN (companion image). */
  found = call_helper_with_string_arg_1046a482(self, file_size_buf);
  if (found == 0) {
    return 0;
  }

  /* [2] Allocate SDRAM staging pools, release old slots, notify. */
  allocate_large_memory_pools(self);
  release_two_object_slots_10468866(self);
  deactivate_object_with_wait(self, RAMFLASH_TARGET_COMPANION);
  set_flag_with_notify(self->notify_obj);

  /* [3] Load image from SD into SDRAM. */
  ok = call_helper_with_four(self, _DAT_800042c0/*SDRAM*/);
  if (ok == 0) {
    select_and_send_mode_config(self, RAMFLASH_MODE_USER);
  } else {
    /* [4] Fill model_id + running version, verify header markers. */
    fwupdater_fill_model_and_version(self);
    ok = fwupdate_check_markers_1046861c(self, FW_SECTION_COMPANION);
    if (ok == 0) {
      select_and_call_two_variants((int)self, RAMFLASH_MODE_USER);
    } else {
      /* [5] USER mode: enforce version downgrade guard + LCD YES/NO confirmation. */
      ok = fwupdate_check_version_104686f2((int)self, FW_SECTION_COMPANION);
      if (ok == 0) {
        write_three_entries_if_flag_not_one(self, RAMFLASH_MODE_USER);
      } else {
        /* Release old object and prepare for flash. */
        release_object_with_wait((int)self, RAMFLASH_MODE_USER);
        clear_field_at_offset_0x240(self);
        wait_for_pointer_flag_clear_10468d2e(self);

        /* [6] Query companion MCU version via CPUCOM 'N'. */
        ok = poll_and_query_object_state(self);
        if (ok == 0) {
          write_two_config_blocks_10469cf0(self, RAMFLASH_MODE_USER);
        } else {
          /* LCD YES/NO confirmation + flash companion blocks. */
          ok = poll_object_state_until_change(self, RAMFLASH_TARGET_COMPANION);
          if (ok != 0) {
            wait_for_subobject_flag_clear_10468dce(self);
            ok = fwupdater_flash_companion_blocks(self, RAMFLASH_TARGET_COMPANION, RAMFLASH_MODE_USER);
            if (ok != 0) {
              /* [7] Call cleanup subroutine, deinit sub-object, halt. */
              call_subroutine_on_struct_field(self);
              deinit_subobject_at_offset_0x240(self);
              __halt();
            }
          }
        }
      }
    }
  }

  /* Final cleanup and halt. */
  wait_and_release_subsystem(self);
  call_subroutine_on_struct_field(self);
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
 *   [5] USER mode: enforce 32-bit version downgrade guard (fwupdate_check_version_104686f2)
 *       + LCD YES/NO confirmation (poll_object_state_until_change). FACTORY mode skips both.
 *   [6] Query companion MCU version via CPUCOM 'N' (poll_and_query_object_state),
 *       flash companion blocks (up to DAT_10547394=3 retries).
 *   [7] Copy SRAM NOR flasher + rodata, jump to ramflash_8000067e(RAMFLASH_TARGET_BOTH, RAMFLASH_MODE_USER), __halt().
 * @end */
uint32_t fwupdater_flash_user_both(FwUpdater *self)
{
  uint found;
  int ok;
  uint8_t file_size_buf[4];

  /* [1] Probe SD for C:\FWDC162B.BIN (both image). */
  found = call_helper_with_string_arg_1046a466(self, file_size_buf);
  if (found != 0) {
    /* [2] Allocate SDRAM staging pools, release old slots, notify. */
    allocate_large_memory_pools(self);
    release_two_object_slots_10468866(self);
    deactivate_object_with_wait(self, RAMFLASH_TARGET_BOTH);
    set_flag_with_notify(self->notify_obj);

    /* [3] Load image from SD into SDRAM. */
    ok = call_helper_with_constant_five(self, _DAT_800042c0/*SDRAM*/);
    if (ok == 0) {
      select_and_send_mode_config(self, RAMFLASH_MODE_USER);
    } else {
      /* [4] Fill model_id + running version, verify header markers. */
      fwupdater_fill_model_and_version(self);
      ok = fwupdate_check_markers_1046861c(self, FW_SECTION_MAIN);
      if ((ok == 0) || (ok = fwupdate_check_markers_1046861c(self, FW_SECTION_COMPANION), ok == 0)) {
        select_and_call_two_variants((int)self, RAMFLASH_MODE_USER);
      } else {
        /* [5] USER mode: enforce version downgrade guard + LCD YES/NO confirmation. */
        ok = fwupdate_check_version_104686f2((int)self, FW_SECTION_MAIN);
        if ((ok == 0) || (ok = fwupdate_check_version_104686f2((int)self, FW_SECTION_COMPANION), ok == 0)) {
          write_three_entries_if_flag_not_one(self, RAMFLASH_MODE_USER);
        } else {
          /* Release old object and prepare for flash. */
          release_object_with_wait((int)self, RAMFLASH_MODE_USER);
          clear_field_at_offset_0x240(self);
          wait_for_pointer_flag_clear_10468d2e(self);

          /* [6] Query companion MCU version via CPUCOM 'N'. */
          ok = poll_and_query_object_state(self);
          if (ok == 0) {
            write_two_config_blocks_10469cf0(self, RAMFLASH_MODE_USER);
          } else {
            /* LCD YES/NO confirmation + flash companion blocks. */
            ok = poll_object_state_until_change(self, RAMFLASH_TARGET_BOTH);
            if (ok != 0) {
              wait_for_subobject_flag_clear_10468dce(self);
              ok = fwupdater_flash_companion_blocks(self, RAMFLASH_TARGET_BOTH, RAMFLASH_MODE_USER);
              if (ok != 0) {
                /* [7] Copy SRAM NOR flasher + rodata, jump to ramflash. */
                call_subroutine_on_struct_field(self);
                teardown_object_at_offset_0x240(self);
                copy_564_bytes_to_sram();
                copy_rodata_to_sram_10008114();
                ramflash_8000067e(RAMFLASH_TARGET_BOTH, RAMFLASH_MODE_USER);
              }
            }
          }
        }
      }
    }

    /* Final cleanup and halt. */
    wait_and_release_subsystem(self);
    call_subroutine_on_struct_field(self);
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
      dispatch_mode_config_sequence(self, result, target, mode);
      if (0 < (int)result) {
        call_subroutine_on_struct_field(self);
        reset_two_subobjects(self, mode);
        clear_field_at_offset_0x240(self);
      }
      conditionally_call_helper_with_id(self, mode);

      /* [3] Write 32 blocks. */
      ok = loop_write_32_blocks(self, mode);
      if (ok == 0) {
        send_two_config_packets_10469dca(self, mode);
        return 0;
      }
      call_helper_when_flag_is_one(self, mode);
      wait_for_pointer_flag_clear_1046908e(self);

      /* [4] Copy buffer block. */
      attempt = wait_and_copy_buffer_block(self);
      if (attempt == 0) {
        send_two_config_commands(self, mode);
        return 0;
      }

      /* [5] Compare two SRAM blocks. */
      ok = compare_two_sram_blocks();
      if (ok != 0) {
        drain_queue_at_offset_0x244((int)self);
        send_sequential_command_blocks(self, target, mode);
        return 1;
      }

      /* [6] Mismatch — increment counter and retry. */
      select_and_call_param_based_on_flag(self, mode);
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
  return (uint)test_flag_clear(self->mode_flag_obj);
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
