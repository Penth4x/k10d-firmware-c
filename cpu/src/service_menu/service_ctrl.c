/* ---------------------------------------------------------------------------
 * service_ctrl.c — ServiceCtrl — Service-menu controller, EEPROM/ROM SD dumper & diagnostics (Units 157-161)
 *
 * Methods (in ROM address order):
 *   svc_ctrl_on_cpucom_event               @ 0x1046d584
 *   svc_ctrl_on_blink_timer_0x2d           @ 0x1046d60c
 *   svc_set_debug_mode_flag                @ 0x1046d6c8
 *   svc_is_debug_mode_enabled              @ 0x1046d6f8
 *   svc_set_cfdoor_open_flag               @ 0x1046d70a
 *   svc_is_cfdoor_open_enabled             @ 0x1046d73a
 *   svc_set_write_cf_vndr_flag             @ 0x1046d74c
 *   svc_is_write_cf_vndr_enabled           @ 0x1046d77c
 *   svc_set_script_en_mode_flag            @ 0x1046d78e
 *   svc_is_script_en_mode_enabled          @ 0x1046d7be
 *   svc_set_sw_debug_menu_flag             @ 0x1046d7d0
 *   svc_check_sw_debug_menu_flag           @ 0x1046d800
 *   svc_settings_sync_all_entry            @ 0x1046d812
 *   svc_settings_sync_all                  @ 0x1046d81a
 *   svc_settings_save_block0               @ 0x1046d848
 *   svc_settings_sync_and_save_all         @ 0x1046d876
 *   svc_usr_dat_clear_reset_all            @ 0x1046d8bc
 *   svc_cpu_adj_flg_clear                  @ 0x1046d9c0
 *   eeprom_svc_clear_iccd_pint             @ 0x1046da02
 *   eeprom_svc_check_body_integrity        @ 0x1046da54
 *   eeprom_svc_save_body_csv               @ 0x1046da70
 *   eeprom_svc_load_verify_body_csv        @ 0x1046e07c
 *   eeprom_svc_size_code_to_bytes          @ 0x1046e3d8
 *   eeprom_svc_save_lens_csv               @ 0x1046e46e
 *   eeprom_svc_load_verify_lens_csv        @ 0x1046e95c
 *   eeprom_svc_parse_csv_hex               @ 0x1046ec2a
 *   eeprom_svc_read_line                   @ 0x1046ee6c
 *   rom_dump_companion_to_sd               @ 0x1046eea6
 *   rom_dump_main_flash_to_sd              @ 0x1046efa8
 *   svc_transport_read_companion_chunk     @ 0x1046f01e
 *   svc_transport_unpack_be32_words        @ 0x1046f06c
 *   svc_transport_write_companion_chunk    @ 0x1046f1d8
 *   svc_transport_pack_and_write_companion @ 0x1046f226
 *   svc_eeprom_raw_read                    @ 0x1046f362
 *   svc_eeprom_read_body_unpack            @ 0x1046f3b4
 *   svc_eeprom_raw_write                   @ 0x1046f510
 *   svc_eeprom_pack_and_write_body         @ 0x1046f562
 *   svc_eeprom_commit_reload               @ 0x1046f6a0
 *   svc_eeprom_read_lens_unpack            @ 0x1046f6ea
 *   svc_eeprom_pack_and_write_lens         @ 0x1046f846
 *   svc_menu_display_dispatch              @ 0x1046f984
 *   svc_menu_release_aging_loop            @ 0x1046f9e4
 *   svc_set_cancel_flag                    @ 0x1046fd04
 *   svc_diag_set_led_mode_2                @ 0x1046fd0c
 *   svc_diag_set_indicator_a               @ 0x1046fd28
 *   svc_diag_set_superimpose_all_on        @ 0x1046fd44
 *   svc_diag_set_indicator_b_mmio          @ 0x1046fd60
 *   svc_diag_set_indicator_c               @ 0x1046fd9e
 *   svc_lens_comm_check                    @ 0x1046fdba
 *   svc_lens_comm_check_cancel             @ 0x1046fe2a
 *   svc_af_pint_offset_monitor             @ 0x1046fe32
 *   svc_af_pint_monitor_cancel             @ 0x1046ffc2
 *   svc_superimpose_all_on_test            @ 0x1046ffca
 *   svc_superimpose_test_cancel            @ 0x10470040
 *   svc_osd_alloc_and_enable_display       @ 0x10470048
 *   svc_dsp_adj_dat_save_to_sd             @ 0x10470158
 *   svc_dsp_adj_dat_load_from_sd           @ 0x10470228
 *   svc_write_8byte_param_block            @ 0x10470334
 *   svc_sdram_dma_verify_test              @ 0x1047038c
 *   svc_run_blink_ramp_sequence            @ 0x1047059c
 *   svc_diag_ctrl_enter_service_mode       @ 0x104706a0
 *   svc_diag_ctrl_exit_service_mode        @ 0x104706b2
 *   svc_display_mgr_post_event             @ 0x104706c4
 *   svc_lens_fw_set_mode_0_or_1            @ 0x104706d8
 *   svc_lens_fw_set_mode_0_or_2            @ 0x104706f6
 *   svc_vlens_set_ctrl_mode                @ 0x10470714
 *   svc_cpucom_send_cmd_0x0b_sync          @ 0x10470732
 *   svc_lens_fw_poll_ready_and_init        @ 0x10470784
 *   svc_lens_cpu_fw_update                 @ 0x10470808
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_blocks_a.h"
#include "cpucom_dispatch_139.h"
#include "exif_gui_font_ops.h"
#include "dma_channel_driver.h"
#include "nor_flash_ops.h"
#include "camera_model_info.h"
#include "calendar_date.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "img_color_lut_loader.h"
#include "gpio_pin_driver.h"
#include "irq_dispatcher.h"
#include "rtos_heap_pool.h"
#include "cpucom_cam_ctrl_mgr.h"
#include "cpucom_cam_ctrl.h"
#include "camera_settings_store.h"
#include "camera_settings_mgr.h"
#include "nv_settings_mgr.h"
#include "nv_settings_subsystem.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"
#include "osd_display_driver.h"
#include "cpucom_spi_driver.h"
#include "cpucom_poll_timeout.h"
#include "cpucom_mgr.h"
#include "cpucom_channel_mgr.h"
#include "cpucom_cmd02_channel.h"
#include "cpucom_camera_channel.h"
#include "cpucom_pkt_n.h"
#include "cpucom_status_at_pkt.h"
#include "cpucom_pint_shift_pkt.h"
#include "cpucom_af_pint_pkt.h"
#include "cpucom_status_channel.h"
#include "osd_blitter.h"
#include "rtc_clock.h"
#include "rtc_clock_mgr.h"
#include "service_ctrl.h"
#include "cpucom_svc_channel.h"
#include "service_registry.h"
#include "console_uart.h"
#include "reload_timer_channel.h"
#include "camera_mode_ops_b.h"

/* @k10d service_ctrl_new @ 0x1046d362
 * name: verified (structural evidence: heap_alloc(0x58) when NULL; stores vtable 0x105a9068; returns param_1)
 * unit: 156_settings_context_init (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a9068 (vtable 0x105a9068, 0x58 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x58) when NULL; stores vtable 0x105a9068; returns param_1
 * @end */
ServiceCtrl *service_ctrl_new(ServiceCtrl *self)
{
  int mgr;
  void *ptr;
  uint32_t val;

  if ((self != (ServiceCtrl *)0x0) ||
      (self = (ServiceCtrl *)heap_alloc((void *)sizeof(ServiceCtrl)),
       self != (ServiceCtrl *)0x0)) {
    uint32_t *words = (uint32_t *)self;
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(words));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(words + 1));
    irq_source_slot_new((IrqSourceSlot *)(words + 2));
    words[0] = 0x105a9068/*ROM*/;
    words[1] = 0x105a90a0/*ROM*/;
    words[2] = 0x105a90b8/*ROM*/;
    self->cancel_flag = 0;
    self->lens_comm_cancel = 0;
    self->af_pint_cancel = 0;
    self->superimpose_cancel = 0;
    self->settings_store = (int *)0x0;
    self->debug_observer = (int *)0x0;
    self->debug_flags = (void *)0x0;
    self->sr_state_mgr = 0;
    self->osd_buf_a = 0;
    self->osd_buf_b = 0;
    self->diag_ctrl = (int *)0x0;
    self->eeprom_cfg = 0;
    self->cpucom_drv = (void *)0x0;
    self->release_ctx = (void *)0x0;
    self->display_mode_mgr = (void *)0x0;
    self->cpucom_transport = (void *)0x0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)self->done_flg));
    self->blink_timer_state = 0;
    self->blink_counter = 0;
    words[0x15] = 0;

    mgr = nv_settings_subsystem_get_instance();
    ptr = *(void **)(mgr + 4);
    self->settings_store = (int *)ptr;
    val = nv_settings_mgr_get_module(ptr, 3);
    self->debug_observer = (int *)(uintptr_t)val;
    val = return_sram_address_10435ae4();
    self->debug_flags = (void *)(uintptr_t)val;
    mgr = osd_blitter_get_sensor();
    self->sr_state_mgr = *(uint32_t *)(mgr + 4);

    CpucomChannelMgr *ch_mgr = (CpucomChannelMgr *)(uintptr_t)cpucom_channel_mgr_get_instance();
    self->diag_ctrl = (int *)ch_mgr->cam_ch;
    self->eeprom_cfg = (uint32_t)(uintptr_t)ch_mgr->status_ch;
    self->cpucom_drv = (void *)ch_mgr->svc_ch;
    self->cpucom_transport = (void *)ch_mgr->cmd02_ch;

    mgr = (int)(uintptr_t)cpucom_mgr_get_instance();
    self->release_ctx = *(void **)(mgr + 8);
    mgr = cpucom_cam_ctrl_mgr_instance();
    self->display_mode_mgr = *(void **)(mgr + 4);

    ptr = (void *)service_registry_get_instance();
    mgr = service_registry_lookup(ptr, 0x8d);
    self->blink_timer_state = (uint32_t)mgr;
    (((vtbl_entry *)(*(int *)(mgr + 8)))[3].fn)
              (mgr + 8 + (int)((vtbl_entry *)(*(int *)(mgr + 8)))[3].adj, words + 2, 0x2d);
    ptr = (void *)service_registry_get_instance();
    val = service_registry_lookup(ptr, 0x7e);
    words[0x15] = val;
  }
  return self;
}

/* @k10d service_ctrl_delete @ 0x1046d4f2
 * name: verified (structural evidence: stores vtable 0x105a9068 to *this; heap_free(this) under (param_2 & 1))
 * unit: 156_settings_context_init (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a9068 (vtable 0x105a9068): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a9068 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void service_ctrl_delete(ServiceCtrl *self, uint flags)
{
  if (self != (ServiceCtrl *)0x0) {
    uint32_t *words = (uint32_t *)self;
    words[0] = 0x105a9068/*ROM*/;
    words[1] = 0x105a90a0/*ROM*/;
    words[2] = 0x105a90b8/*ROM*/;
    rtos_event_flag_delete((RtosEventFlag *)(void *)((void *)self->done_flg), 2);
    irq_source_slot_delete((IrqSourceSlot *)(words + 2), 0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)((cls_1059e478 *)(words + 1)), 0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d service_ctrl_init @ 0x1046d566
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 156_settings_context_init (unit names are model-proposed)
 * @end */
uint32_t service_ctrl_init(ServiceCtrl *self)
{
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)((char *)self->done_flg), 0);
  return 1;
}

/* @k10d service_ctrl_stub_true @ 0x1046d57e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 156_settings_context_init (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a virtual method (slot 3) of class cls_105a9068 that simply returns 1.
 *   It has no callees and performs no side effects. The specific camera subsystem role
 *   cannot be determined from the code alone.
 * @end */
uint32_t service_ctrl_stub_true(void)
{
  return 1;
}

/* @k10d service_ctrl_stub_noop @ 0x1046d582
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 156_settings_context_init (address-natural: after service_ctrl_stub_true 0x1046d57e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t service_ctrl_stub_noop(uint32_t arg)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return arg;
}

/* @k10d svc_ctrl_on_cpucom_event @ 0x1046d584
 * ServiceCtrl: CPUCOM event handler — signals +0x44 bit 1 for events 0x1050001..0x1050007 & 0x1070001;
 * sets cancel flag +0x10 = 1 for event 0x1140002.
 * @end */
uint32_t svc_ctrl_on_cpucom_event(ServiceCtrl *self, int arg2)

{
  if (arg2 <= 0x1050007) {
    if (arg2 >= 0x1050001) {
      rtos_event_flag_set((RtosEventFlag *)(void *)(self->done_flg), 0x1);
    }
  }
  else if (arg2 == 0x1070001) {
    rtos_event_flag_set((RtosEventFlag *)(void *)(self->done_flg), 0x1);
  }
  else if (arg2 == 0x1140002) {
    self->cancel_flag = 1;
  }
  return 0;
}

/* @k10d svc_ctrl_on_blink_timer_0x2d @ 0x1046d60c
 * ServiceCtrl: event 0x2d — 100-step blink/ramp timer on +0x4c/+0x50/+0x54; signals +0x44 bit 2 at >= 100.
 * @end */
uint32_t svc_ctrl_on_blink_timer_0x2d(ServiceCtrl *self, int arg2)

{
  uint counter;
  int step;
  uint32_t timeout;

  if (arg2 != 0x2d) {
    return 0;
  }
  counter = self->blink_counter;
  if (counter == (counter - ((int)counter >> 0x1f) & 0xfffffffe)) {
    /* Even step: increment ramp */
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->blink_flag);
    step = (int)self->blink_counter;
    if (step < 0x14) {
      timeout = 0x14;
    }
    else if (step < 0x32) {
      timeout = 0x28;
    }
    else {
      if (99 < step) {
        gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->blink_flag);
        rtos_event_flag_set((RtosEventFlag *)(void *)(self->done_flg), 0x2);
        goto done;
      }
      timeout = 100;
    }
  }
  else {
    /* Odd step: decrement ramp */
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)self->blink_flag);
    step = (int)self->blink_counter;
    if (step < 0x14) {
      timeout = 10;
    }
    else if (step < 0x32) {
      timeout = 0x14;
    }
    else {
      if (99 < step) {
        gpio_pin_driver_set_data((GpioPinDriver *)(void *)self->blink_flag);
        rtos_event_flag_set((RtosEventFlag *)(void *)(self->done_flg), 0x2);
        goto done;
      }
      timeout = 0x28;
    }
  }
  reload_timer_channel_set_reload_us((ReloadTimerChannel *)(void *)(uintptr_t)self->blink_timer_state, timeout);
  reload_timer_channel_trigger((ReloadTimerChannel *)(void *)(uintptr_t)self->blink_timer_state);
done:
  self->blink_counter = self->blink_counter + 1;
  return 0;
}

/* @k10d svc_set_debug_mode_flag @ 0x1046d6c8
 * ServiceCtrl: MODSET[0] DEBUG_MODE — writes SRAM +0x1c, notifies +0x18 vtable[4](1).
 * @end */
void svc_set_debug_mode_flag(ServiceCtrl *self, int arg2)

{
  debug_flag_writer_0x1c((int)(uintptr_t)self->debug_flags, arg2);
  svc_ctrl_notify_debug_changed(self, 1);
}

/* @k10d svc_is_debug_mode_enabled @ 0x1046d6f8
 * ServiceCtrl: MODSET[0] DEBUG_MODE — reads SRAM +0x1c via debug_flag_reader_0x08.
 * @end */
uint svc_is_debug_mode_enabled(ServiceCtrl *self)

{
  return (uint)debug_flag_reader_0x08(self->debug_flags);
}

/* @k10d svc_set_cfdoor_open_flag @ 0x1046d70a
 * ServiceCtrl: MODSET[1] CFDOOR_OPEN — writes SRAM +0x08, notifies +0x18 vtable[4](1).
 * @end */
void svc_set_cfdoor_open_flag(ServiceCtrl *self, int arg2)

{
  debug_flag_writer_0x08((int)(uintptr_t)self->debug_flags, arg2);
  svc_ctrl_notify_debug_changed(self, 1);
}

/* @k10d svc_is_cfdoor_open_enabled @ 0x1046d73a
 * ServiceCtrl: MODSET[1] CFDOOR_OPEN — reads SRAM +0x08 via debug_flag_reader_0x0c.
 * @end */
uint svc_is_cfdoor_open_enabled(ServiceCtrl *self)

{
  return (uint)debug_flag_reader_0x0c(self->debug_flags);
}

/* @k10d svc_set_write_cf_vndr_flag @ 0x1046d74c
 * ServiceCtrl: MODSET[2] WRITE_CF_VNDR — writes SRAM +0x0c, notifies +0x18 vtable[4](1).
 * @end */
void svc_set_write_cf_vndr_flag(ServiceCtrl *self, int arg2)

{
  debug_flag_writer_0x0c((int)(uintptr_t)self->debug_flags, arg2);
  svc_ctrl_notify_debug_changed(self, 1);
}

/* @k10d svc_is_write_cf_vndr_enabled @ 0x1046d77c
 * ServiceCtrl: MODSET[2] WRITE_CF_VNDR — reads SRAM +0x0c via check_magic_at_offset_0xc.
 * @end */
uint svc_is_write_cf_vndr_enabled(ServiceCtrl *self)

{
  return (uint)check_magic_at_offset_0xc(self->debug_flags);
}

/* @k10d svc_set_script_en_mode_flag @ 0x1046d78e
 * ServiceCtrl: MODSET[3] SCRIPT_EN_MODE — writes SRAM +0x10, notifies +0x18 vtable[4](1).
 * @end */
void svc_set_script_en_mode_flag(ServiceCtrl *self, int arg2)

{
  write_pattern_to_offset_0x10((int)(uintptr_t)self->debug_flags, arg2);
  svc_ctrl_notify_debug_changed(self, 1);
}

/* @k10d svc_is_script_en_mode_enabled @ 0x1046d7be
 * ServiceCtrl: MODSET[3] SCRIPT_EN_MODE — reads SRAM +0x10 via check_magic_at_offset_0x10.
 * @end */
uint svc_is_script_en_mode_enabled(ServiceCtrl *self)

{
  return (uint)check_magic_at_offset_0x10(self->debug_flags);
}

/* @k10d svc_set_sw_debug_menu_flag @ 0x1046d7d0
 * ServiceCtrl: MODSET[0x16] SW_DEBUG_MENU — writes SRAM +0x18 via debug_flag_writer_0x14, notifies +0x18 vtable[4](1).
 * @end */
void svc_set_sw_debug_menu_flag(ServiceCtrl *self, int arg2)

{
  debug_flag_writer_0x14((int)(uintptr_t)self->debug_flags, arg2);
  svc_ctrl_notify_debug_changed(self, 1);
}

/* @k10d svc_check_sw_debug_menu_flag @ 0x1046d800
 * ServiceCtrl: MODSET[0x16] SW_DEBUG_MENU — calls debug_flag_writer_0x18 which actually READS SRAM +0x18!
 * NOTE: Despite the "writer" name, debug_flag_writer_0x18 is a READER (verified against ROM).
 * Keep exact void signature in funcs.h so ABI is unchanged.
 * @end */
void svc_check_sw_debug_menu_flag(ServiceCtrl *self)

{
  debug_flag_writer_0x18(self->debug_flags);
}

/* @k10d svc_settings_sync_all_entry @ 0x1046d812
 * ServiceCtrl: wrapper -> svc_settings_sync_all.
 * @end */
void svc_settings_sync_all_entry(ServiceCtrl *self)

{
  svc_settings_sync_all(self);
  return;
}

/* @k10d svc_settings_sync_all @ 0x1046d81a
 * ServiceCtrl: wraps nv_settings_mgr_save_modules(settings_store) between svc_ctrl_post_display_event 1/0.
 * @end */
void svc_settings_sync_all(ServiceCtrl *self)

{
  svc_ctrl_post_display_event((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 1);
  nv_settings_mgr_save_modules((NvSettingsMgr *)self->settings_store);
  svc_ctrl_post_display_event((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 0);
}

/* @k10d svc_settings_save_block0 @ 0x1046d848
 * ServiceCtrl: wraps nv_settings_mgr_save_block0 between svc_ctrl_post_display_event 1/0.
 * @end */
void svc_settings_save_block0(ServiceCtrl *self)

{
  svc_ctrl_post_display_event((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 1);
  nv_settings_mgr_save_block0((NvSettingsMgr *)self->settings_store);
  svc_ctrl_post_display_event((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 0);
}

/* @k10d svc_settings_sync_and_save_all @ 0x1046d876
 * ServiceCtrl: wraps sync + save_block0 + save_block1 between svc_ctrl_post_display_event 1/0.
 * @end */
void svc_settings_sync_and_save_all(ServiceCtrl *self)

{
  svc_ctrl_post_display_event((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 1);
  nv_settings_mgr_save_modules((NvSettingsMgr *)self->settings_store);
  nv_settings_mgr_save_block0((NvSettingsMgr *)self->settings_store);
  nv_settings_mgr_save_block1((NvSettingsMgr *)self->settings_store);
  svc_ctrl_post_display_event((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 0);
}

/* @k10d svc_usr_dat_clear_reset_all @ 0x1046d8bc
 * ServiceCtrl: MODSET[4] USR_DAT_CLEAR — clears all 5 debug flags, notifies +0x18 vtable[4](0),
 * resets/saves settings, sends CPUCOM cmd 0x66 via 10462a46 + waits +0x44 bit 1, refreshes working copy & updates +0x3c.
 * @end */
void svc_usr_dat_clear_reset_all(ServiceCtrl *self)

{
  SettingsRootSingleton *settings_root;
  void *working_copy;

  /* Clear all 5 debug flags */
  debug_flag_writer_0x1c((int)(uintptr_t)self->debug_flags, 0);
  debug_flag_writer_0x08((int)(uintptr_t)self->debug_flags, 0);
  debug_flag_writer_0x0c((int)(uintptr_t)self->debug_flags, 0);
  write_pattern_to_offset_0x10((int)(uintptr_t)self->debug_flags, 0);
  debug_flag_writer_0x14((int)(uintptr_t)self->debug_flags, 0);

  /* Notify +0x18 vtable[4](0) */
  svc_ctrl_notify_debug_changed(self, 0);

  /* Reset/sync settings store */
  nv_settings_mgr_reset_block0((NvSettingsMgr *)self->settings_store);
  settings_root = (SettingsRootSingleton *)(void *)camera_settings_mgr_get_instance();
  img_color_lut_loader_upload((ImgColorLutLoader *)settings_root->data_blocks);
  nv_settings_mgr_reset_block1((NvSettingsMgr *)self->settings_store);

  /* Save all settings blocks */
  svc_settings_sync_and_save_all(self);

  /* Clear +0x44 bit 1, send CPUCOM cmd 0x66 via 10462a46, wait +0x44 bit 1 */
  rtos_event_flag_clear((RtosEventFlag *)(void *)(self->done_flg), 1);
  cpucom_svc_cmd_0x66((CpucomSvcChannel *)self->cpucom_drv, (char *)self->listener_cb);
  rtos_event_flag_wait_and((RtosEventFlag *)(void *)(self->done_flg), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);

  /* Refresh working copy & update +0x3c display/mode mgr */
  settings_root = (SettingsRootSingleton *)(void *)camera_settings_mgr_get_instance();
  working_copy = settings_root->working_copy;
  settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(working_copy));
  cpucom_cam_ctrl_build_snapshot((CpucomCamCtrl *)(uintptr_t)((int)(uintptr_t)self->display_mode_mgr), working_copy);
  cpucom_cam_ctrl_disp05_rx((CpucomCamCtrl *)(uintptr_t)((uint32_t)(uintptr_t)self->display_mode_mgr), 0, 1);
}

/* @k10d svc_cpu_adj_flg_clear @ 0x1046d9c0
 * ServiceCtrl: MODSET[8] CPU_ADJ_FLG_CLEAR — clears +0x44 bit 1, sends CPUCOM cmd 0x65 via 10462982, waits +0x44 bit 1.
 * @end */
void svc_cpu_adj_flg_clear(ServiceCtrl *self)

{
  rtos_event_flag_clear((RtosEventFlag *)(void *)(self->done_flg), 1);
  cpucom_svc_cmd_0x65((CpucomSvcChannel *)self->cpucom_drv, (char *)self->listener_cb);
  rtos_event_flag_wait_and((RtosEventFlag *)(void *)(self->done_flg), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
}

/* @k10d eeprom_svc_clear_iccd_pint @ 0x1046da02
 * name: verified (ROM-verified: Clear I-CCD PINT offset)
 * unit: 158_sr_dma_control (Service-Menu ROM/EEPROM SD-Card Dumper & Flasher)
 * purpose:
 *   Clears the I-CCD PINT offset via OSD draw + 1000ms sleep.
 * @end */
void eeprom_svc_clear_iccd_pint(ServiceCtrl *self)

{
  svc_display_mgr_post_event(self,1);
  svc_ctrl_set_mode_flag_0d((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),1);
  svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),3,1,&DAT_105a90e0/*ROM*/,3,0xff);
  check_kernel_call_success_10459fea(0x3e8);
}

/* @k10d eeprom_svc_check_body_integrity @ 0x1046da54
 * name: verified (ROM-verified: Check body EEPROM/settings flash integrity)
 * unit: 158_sr_dma_control (Service-Menu ROM/EEPROM SD-Card Dumper & Flasher)
 * purpose:
 *   Checks body EEPROM/settings flash integrity via *(uint32_t*)(self+0x14).
 * @end */
bool eeprom_svc_check_body_integrity(ServiceCtrl *self)

{
  return nv_settings_mgr_verify_flash((NvSettingsMgr *)self->settings_store) != 0;
}

/* @k10d eeprom_svc_save_body_csv @ 0x1046da70
 * name: verified (ROM-verified: BODY 16-bit EEPROM save to CSV, SPI 0x62)
 * unit: 158_sr_dma_control (Service-Menu ROM/EEPROM SD-Card Dumper & Flasher)
 * purpose:
 *   Reads the body 16-bit EEPROM via CPUCOM SPI 0x62, formats as CSV hex
 *   ("; 0000 0001...", "%02X%02X"), and writes to the SD card file.
 * @end */
int eeprom_svc_save_body_csv(ServiceCtrl *self, void *arg2)

{
  EepromTransferReq cfg;
  void *sd_fs;
  char *line_buf;
  uint8_t *cell_buf;
  uint8_t *eeprom_buf;
  int eeprom_size;
  uint32_t handle = 0;
  int ok;
  char *addr_str;
  uint row_count;
  uint row;

  cfg.offset = 0;
  cfg.size = 0;
  cfg.buffer = 0;
  line_buf = (char *)heap_alloc_2(0x400);
  cell_buf = (uint8_t *)heap_alloc_2(0x200);
  sd_fs = sdfs_from_camera();
  sdfs_locked_remove((SdFsLocked *)(uintptr_t)(sd_fs), arg2);
  ok = sdfs_open(sd_fs, arg2, 0, &handle);
  if (ok != 0) {
    eeprom_size = eeprom_svc_size_code_to_bytes(self);
    if ((eeprom_size < 1) || (0x800 < eeprom_size)) {
      ok = 0;
    }
    else {
      eeprom_buf = (uint8_t *)heap_alloc_2(eeprom_size);
      cfg.offset = 0;
      cfg.size = (uint16_t)eeprom_size;
      cfg.buffer = eeprom_buf;
      svc_diag_ctrl_enter_service_mode(self);
      addr_str = (char *)0x0;
      svc_eeprom_raw_read(self,&cfg,0);
      svc_diag_ctrl_exit_service_mode(self);
      row_count = (uint)(eeprom_size / 32);
      if (0 < row_count) {
        for (row = 0; row < row_count; row++) {
          /* Every 16th row: write header line */
          if ((row & 0xf) == 0) {
            format_string_to_buffer_10545140(line_buf,(char *)0x105a90f8/*ROM*/,addr_str,&handle);
            format_string_to_buffer_10545140(cell_buf,(char *)0x105a9174/*ROM*/,addr_str,&handle);
            copy_string_to_buffer(line_buf,cell_buf);
            format_string_to_buffer_10545140(cell_buf,(char *)0x105a91f0/*ROM*/,addr_str,&handle);
            copy_string_to_buffer(line_buf,cell_buf);
            sdfs_write(sd_fs, handle, line_buf, count_string_bytes(line_buf));
          }
          /* Write 16 16-bit words as CSV hex pairs */
          format_string_to_buffer_10545140(line_buf,(char *)0x105a926c/*ROM*/,(void *)(uintptr_t)(row * 0x10),&handle);
          {
            int col;
            for (col = 0; col < 16; col++) {
              format_string_to_buffer_10545140(cell_buf,
                (col == 15) ? (char *)0x105a932c/*ROM: \"%02X%02X\"\r\n*/ : (char *)0x105a9278/*ROM: \"%02X%02X\","*/,
                (void *)(uintptr_t)eeprom_buf[row * 32 + col * 2],
                (void *)(uintptr_t)eeprom_buf[row * 32 + col * 2 + 1]);
              copy_string_to_buffer(line_buf,cell_buf);
            }
          }
          sdfs_write(sd_fs, handle, line_buf, count_string_bytes(line_buf));
        }
      }
      /* Write footer */
      format_string_to_buffer_10545140(line_buf,(char *)0x105a933c/*ROM*/,addr_str,&handle);
      sdfs_write(sd_fs, handle, line_buf, count_string_bytes(line_buf));
      heap_free_2((void *)eeprom_buf);
    }
    sdfs_close(sd_fs, handle);
  }
  heap_free_2((void *)line_buf);
  heap_free_2((void *)cell_buf);
  return ok;
}

/* @k10d eeprom_svc_load_verify_body_csv @ 0x1046e07c
 * name: verified (ROM-verified: BODY 16-bit EEPROM load + verify from CSV)
 * unit: 158_sr_dma_control (Service-Menu ROM/EEPROM SD-Card Dumper & Flasher)
 * purpose:
 *   Loads body 16-bit EEPROM from CSV, writes back via CPUCOM SPI 0x62, re-reads and
 *   compares. Preserves exact stock verify loop `for (i = 0; i < eeprom_size / 2; i++)`
 *   comparing [i] and [i+1]. arg3=show_osd.
 * @end */
int eeprom_svc_load_verify_body_csv(ServiceCtrl *self, int arg2, int show_osd)

{
  EepromTransferReq cfg;
  void *sd_fs;
  uint8_t *csv_buf;
  uint8_t *eeprom_buf;
  uint8_t *verify_buf;
  int eeprom_size = 0;
  uint32_t handle = 0;
  int ok = 0;
  char osd_buf[80];
  SdFileInfo file_info;
  int i;

  cfg.offset = 0;
  cfg.size = 0;
  cfg.buffer = 0;
  sd_fs = sdfs_from_camera();
  if (show_osd != 0) {
    svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),3,5,(void*)(0x105a9340/*ROM: "Wait..."*/),7,0xff);
  }
  sd_file_info_new((SdFileInfo *)(uintptr_t)((cls_105ab468 *)&file_info));
  ok = sdfs_locked_stat((SdFsLocked *)(uintptr_t)(sd_fs), (void *)arg2, (cls_105ab468 *)&file_info);
  if (ok != 0) {
    ok = sdfs_open(sd_fs, (void *)arg2, 1, &handle);
    if (ok != 0) {
      csv_buf = (uint8_t *)heap_alloc_2(file_info.file_size + 1);
      ok = sdfs_read(sd_fs, handle, csv_buf, file_info.file_size);
      sdfs_close(sd_fs, handle);
      eeprom_size = eeprom_svc_size_code_to_bytes(self);
      if ((ok != 0) && (0 < eeprom_size) && (eeprom_size < 0x801)) {
        svc_diag_ctrl_enter_service_mode(self);
        csv_buf[file_info.file_size] = 0;
        eeprom_buf = (uint8_t *)heap_alloc_2(eeprom_size);
        cfg.offset = 0;
        cfg.size = (uint16_t)eeprom_size;
        cfg.buffer = eeprom_buf;
        svc_eeprom_raw_read(self,&cfg,0);
        ok = eeprom_svc_parse_csv_hex(self,(int)eeprom_buf,eeprom_size,(int)csv_buf);
        if (ok == 0) {
          if (show_osd != 0) {
            format_string_to_buffer_10545140(osd_buf,(char *)0x105a938c/*ROM*/,(void *)(uintptr_t)eeprom_size,csv_buf);
            svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),5,3,osd_buf,4,7);
          }
        }
        else {
          /* Write CSV data back to EEPROM */
          cfg.offset = 0;
          cfg.size = (uint16_t)eeprom_size;
          cfg.buffer = eeprom_buf;
          svc_eeprom_raw_write(self,&cfg,0);
          svc_eeprom_commit_reload(self);
          /* Re-read and verify */
          verify_buf = (uint8_t *)heap_alloc_2(eeprom_size);
          cfg.offset = 0;
          cfg.size = (uint16_t)eeprom_size;
          cfg.buffer = verify_buf;
          svc_eeprom_raw_read(self,&cfg,0);
          /* Exact stock verify loop: compare word-by-word */
          for (i = 0; i < eeprom_size / 2; i++) {
            if (show_osd != 0) {
              format_string_to_buffer_10545140(osd_buf,(char *)0x105a9348/*ROM: "Verify Address:%04X"*/,(void *)(uintptr_t)i,eeprom_buf);
              svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),3,1,osd_buf,7,0xff);
            }
            if ((eeprom_buf[i] != verify_buf[i]) || (eeprom_buf[i+1] != verify_buf[i+1])) {
              if (show_osd != 0) {
                format_string_to_buffer_10545140(osd_buf,(char *)0x105a935c/*ROM*/,(void *)(uintptr_t)i,eeprom_buf);
                svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),4,1,osd_buf,7,0xff);
                format_string_to_buffer_10545140(osd_buf,(char *)0x105a9370/*ROM*/,
                  (void *)(uintptr_t)verify_buf[i],(void *)(uintptr_t)verify_buf[i+1],
                  (void *)(uintptr_t)eeprom_buf[i],(void *)(uintptr_t)eeprom_buf[i+1]);
                svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),5,1,osd_buf,7,0xff);
              }
              ok = 0;
              break;
            }
          }
          heap_free_2((void *)verify_buf);
        }
        heap_free_2((void *)eeprom_buf);
        svc_diag_ctrl_exit_service_mode(self);
      }
      heap_free_2((void *)csv_buf);
    }
  }
  if ((ok != 0) && (show_osd != 0)) {
    svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),4,5,(void*)(0x105a93a4/*ROM*/),0,0xff);
  }
  check_kernel_call_success_10459fea(0x7d0);
  if (show_osd != 0) {
    svc_ctrl_clear_osd_fb((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self));
  }
  sd_file_info_delete((SdFileInfo *)(uintptr_t)((cls_105ab468 *)&file_info), 2);
  return ok;
}

/* @k10d eeprom_svc_size_code_to_bytes @ 0x1046e3d8
 * name: verified (ROM-verified: EEPROM size-code to byte-count mapper)
 * unit: 158_sr_dma_control (Service-Menu ROM/EEPROM SD-Card Dumper & Flasher)
 * purpose:
 *   Maps EEPROM size code to byte count: 1->0x80, 2->0x100, 3->0x200, 4->0x400,
 *   5->0x800, 6->0x1000, 7->0x2000, 8->0x4000.
 * @end */
uint32_t eeprom_svc_size_code_to_bytes(ServiceCtrl *self)

{
  uint32_t size_code;
  cls_105a6f84 eeprom_cfg;

  cpucom_pkt_n_new((CpucomPktN *)(uintptr_t)(&eeprom_cfg));
  cpucom_status_get_pkt_n((CpucomStatusChannel *)(uintptr_t)((int)self->eeprom_cfg),&eeprom_cfg);
  size_code = cpucom_pkt_n_get_byte7((CpucomPktN *)(uintptr_t)((void *)&eeprom_cfg));
  cpucom_pkt_n_delete((CpucomPktN *)(uintptr_t)(&eeprom_cfg), 2);

  switch(size_code) {
    case 1:  return 0x80;
    case 2:  return 0x100;
    case 3:  return 0x200;
    case 4:  return 0x400;
    case 5:  return 0x800;
    case 6:  return 0x1000;
    case 7:  return 0x2000;
    case 8:  return 0x4000;
    default: return 0;
  }
}

/* @k10d eeprom_svc_save_lens_csv @ 0x1046e46e
 * name: verified (ROM-verified: LENS 8-bit EEPROM save to CSV, SPI 0x67)
 * unit: 158_sr_dma_control (Service-Menu ROM/EEPROM SD-Card Dumper & Flasher)
 * purpose:
 *   Reads the lens 8-bit EEPROM via CPUCOM SPI 0x67, formats as CSV hex
 *   ("; 00 01...", "%02X"), and writes to the SD card file.
 * @end */
int eeprom_svc_save_lens_csv(ServiceCtrl *self, void *arg2)

{
  EepromTransferReq cfg;
  void *sd_fs;
  char *line_buf;
  uint8_t *cell_buf;
  uint8_t *eeprom_buf;
  int eeprom_size = 0x800;
  uint32_t handle = 0;
  int ok;
  char *addr_str;
  uint row_count;
  uint row;

  cfg.offset = 0;
  cfg.size = 0;
  cfg.buffer = 0;
  line_buf = (char *)heap_alloc_2(0x400);
  cell_buf = (uint8_t *)heap_alloc_2(0x200);
  sd_fs = sdfs_from_camera();
  sdfs_locked_remove((SdFsLocked *)(uintptr_t)(sd_fs), arg2);
  ok = sdfs_open(sd_fs, arg2, 0, &handle);
  if (ok != 0) {
    eeprom_buf = (uint8_t *)heap_alloc_2(eeprom_size);
    cfg.offset = 0;
    cfg.size = (uint16_t)eeprom_size;
    cfg.buffer = eeprom_buf;
    svc_diag_ctrl_enter_service_mode(self);
    addr_str = (char *)0x1;
    svc_eeprom_raw_read(self,&cfg,1);
    svc_diag_ctrl_exit_service_mode(self);
    row_count = (uint)(eeprom_size / 16);
    if (0 < row_count) {
      for (row = 0; row < row_count; row++) {
        /* Every 16th row: write header line */
        if ((row & 0xf) == 0) {
          format_string_to_buffer_10545140(line_buf,(char *)0x105a93b0/*ROM*/,addr_str,&handle);
          format_string_to_buffer_10545140(cell_buf,(char *)0x105a940c/*ROM*/,addr_str,&handle);
          copy_string_to_buffer(line_buf,cell_buf);
          format_string_to_buffer_10545140(cell_buf,(char *)0x105a9468/*ROM*/,addr_str,&handle);
          copy_string_to_buffer(line_buf,cell_buf);
          sdfs_write(sd_fs, handle, line_buf, count_string_bytes(line_buf));
        }
        /* Write 16 8-bit bytes as CSV hex */
        format_string_to_buffer_10545140(line_buf,(char *)0x105a94c4/*ROM*/,(void *)(uintptr_t)(row * 0x10),&handle);
        {
          int col;
          for (col = 0; col < 16; col++) {
            format_string_to_buffer_10545140(cell_buf,
              (col == 15) ? (char *)0x105a9548/*ROM: \"%02X\"\r\n*/ : (char *)0x105a94d0/*ROM: \"%02X\","*/,
              (void *)(uintptr_t)eeprom_buf[row * 16 + col]);
            copy_string_to_buffer(line_buf,cell_buf);
          }
        }
        sdfs_write(sd_fs, handle, line_buf, count_string_bytes(line_buf));
      }
    }
    /* Write footer */
    format_string_to_buffer_10545140(line_buf,(char *)0x105a9554/*ROM*/,addr_str,&handle);
    sdfs_write(sd_fs, handle, line_buf, count_string_bytes(line_buf));
    heap_free_2((void *)eeprom_buf);
    sdfs_close(sd_fs, handle);
  }
  heap_free_2((void *)line_buf);
  heap_free_2((void *)cell_buf);
  return ok;
}

/* @k10d eeprom_svc_load_verify_lens_csv @ 0x1046e95c
 * name: verified (ROM-verified: LENS 8-bit EEPROM load + verify from CSV)
 * unit: 158_sr_dma_control (Service-Menu ROM/EEPROM SD-Card Dumper & Flasher)
 * purpose:
 *   Loads lens 8-bit EEPROM from CSV, writes back via CPUCOM SPI 0x67, re-reads and
 *   compares byte-by-byte. Preserves exact 0x800 byte-compare verify loop.
 * @end */
bool eeprom_svc_load_verify_lens_csv(ServiceCtrl *self, void *arg2)

{
  EepromTransferReq cfg;
  void *sd_fs;
  uint8_t *csv_buf = 0;
  uint8_t *eeprom_buf = 0;
  uint8_t *verify_buf = 0;
  int eeprom_size = 0x800;
  uint32_t handle = 0;
  bool verified = false;
  char osd_buf[80];
  SdFileInfo file_info;
  int i;

  cfg.offset = 0;
  cfg.size = 0;
  cfg.buffer = 0;
  sd_fs = sdfs_from_camera();
  svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),3,5,(void*)(0x105a9558/*ROM*/),7,0xff);
  sd_file_info_new((SdFileInfo *)(uintptr_t)((cls_105ab468 *)&file_info));
  if (sdfs_locked_stat((SdFsLocked *)(uintptr_t)(sd_fs), arg2, (cls_105ab468 *)&file_info) != 0) {
    if (sdfs_open(sd_fs, arg2, 1, &handle) != 0) {
      csv_buf = (uint8_t *)heap_alloc_2(file_info.file_size + 1);
      sdfs_read(sd_fs, handle, csv_buf, file_info.file_size);
      sdfs_close(sd_fs, handle);
      svc_diag_ctrl_enter_service_mode(self);
      csv_buf[file_info.file_size] = 0;
      eeprom_buf = (uint8_t *)heap_alloc_2(eeprom_size);
      cfg.offset = 0;
      cfg.size = (uint16_t)eeprom_size;
      cfg.buffer = eeprom_buf;
      svc_eeprom_raw_read(self,&cfg,1);
      verified = eeprom_svc_parse_csv_hex(self,(int)eeprom_buf,eeprom_size,(int)csv_buf);
      if (verified) {
        /* Write CSV data back to EEPROM */
        cfg.offset = 0;
        cfg.size = (uint16_t)eeprom_size;
        cfg.buffer = eeprom_buf;
        svc_eeprom_raw_write(self,&cfg,1);
        /* Re-read and verify */
        verify_buf = (uint8_t *)heap_alloc_2(eeprom_size);
        cfg.offset = 0;
        cfg.size = (uint16_t)eeprom_size;
        cfg.buffer = verify_buf;
        svc_eeprom_raw_read(self,&cfg,1);
        /* Exact stock verify loop: compare byte-by-byte */
        for (i = 0; i < eeprom_size; i++) {
          format_string_to_buffer_10545140(osd_buf,(char *)0x105a9560/*ROM*/,(void *)(uintptr_t)i,eeprom_buf);
          svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),3,1,osd_buf,7,0xff);
          if (eeprom_buf[i] != verify_buf[i]) {
            format_string_to_buffer_10545140(osd_buf,(char *)0x105a9574/*ROM*/,(void *)(uintptr_t)i,eeprom_buf);
            svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),4,1,osd_buf,7,0xff);
            format_string_to_buffer_10545140(osd_buf,(char *)0x105a9588/*ROM*/,
              (void *)(uintptr_t)verify_buf[i],(void *)(uintptr_t)eeprom_buf[i]);
            svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),5,1,osd_buf,7,0xff);
            verified = false;
            break;
          }
        }
        heap_free_2((void *)verify_buf);
      }
      else {
        format_string_to_buffer_10545140(osd_buf,(char *)0x105a959c/*ROM*/,(void *)(uintptr_t)eeprom_size,csv_buf);
        svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),5,3,osd_buf,4,7);
      }
      heap_free_2((void *)eeprom_buf);
      heap_free_2((void *)csv_buf);
      svc_diag_ctrl_exit_service_mode(self);
    }
  }
  if (verified) {
    svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),4,5,(void*)(0x105a95b4/*ROM*/),0,0xff);
  }
  check_kernel_call_success_10459fea(0x7d0);
  svc_ctrl_clear_osd_fb((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self));
  sd_file_info_delete((SdFileInfo *)(uintptr_t)((cls_105ab468 *)&file_info), 2);
  return verified;
}

/* @k10d eeprom_svc_parse_csv_hex @ 0x1046ec2a
 * name: verified (ROM-verified: CSV hex parser)
 * unit: 158_sr_dma_control (Service-Menu ROM/EEPROM SD-Card Dumper & Flasher)
 * purpose:
 *   Parses quoted hex tokens from CSV: ":XXXX" sets offset, 4-hex-digit token
 *   (vs "****") writes big-endian 16-bit body word, 2-hex-digit token (vs "**")
 *   writes 8-bit lens byte, "!"/";" = comment/terminator.
 * @end */
bool eeprom_svc_parse_csv_hex(ServiceCtrl *self, int out_base, int out_size, int csv_base)

{
  uint8_t *out = (uint8_t *)out_base;
  char *csv = (char *)csv_base;
  char *line_buf;
  char *tok_buf;
  int line_len = 0;
  int pos = 0;
  int addr = 0;
  int width_mode = 0;
  bool error = false;

  line_buf = (char *)heap_alloc_2(0x400);
  tok_buf = (char *)heap_alloc_2(0x80);
  do {
    if ((error) || (eeprom_svc_read_line(self,csv,&line_len,line_buf) == 0)) {
      heap_free_2((void *)line_buf);
      heap_free_2((void *)tok_buf);
      return !error;
    }
    pos = 0;
    if (*line_buf != '\0') {
      do {
        if (line_buf[pos] == '"') {
          char c = line_buf[pos + 1];
          if ((c == ':') && (line_buf[pos + 6] == '"')) {
            /* ":XXXX" — set offset */
            tok_buf[0] = line_buf[pos + 2];
            tok_buf[1] = line_buf[pos + 3];
            tok_buf[2] = line_buf[pos + 4];
            tok_buf[3] = line_buf[pos + 5];
            tok_buf[4] = '\0';
            addr = (int)allocate_buffer_with_status(tok_buf,(uint32_t *)0x0,0x10) & 0xffff;
            pos += 6;
          }
          else if ((line_buf[pos + 5] == '"') && ((line_buf[pos + 3] != '"') && (width_mode != 2))) {
            /* 4-hex-digit token — write big-endian 16-bit body word */
            width_mode = 1;
            tok_buf[0] = c;
            tok_buf[1] = line_buf[pos + 2];
            tok_buf[2] = line_buf[pos + 3];
            tok_buf[3] = line_buf[pos + 4];
            tok_buf[4] = '\0';
            if (compare_null_terminated_strings(tok_buf,&DAT_105a95c0/*ROM: "****"*/) != 0) {
              if (((uint)(out_size / 2) & 0xffffU) <= (uint)addr) {
                error = true;
                break;
              }
              uint val = allocate_buffer_with_status(tok_buf,(uint32_t *)0x0,0x10);
              out[addr * 2] = (char)((val & 0xffff) >> 8);
              out[addr * 2 + 1] = (char)(val & 0xffff);
            }
            addr = (addr + 1) & 0xffff;
            pos += 5;
          }
          else if ((line_buf[pos + 3] == '"') && (width_mode != 1)) {
            /* 2-hex-digit token — write 8-bit lens byte */
            width_mode = 2;
            tok_buf[0] = c;
            tok_buf[1] = line_buf[pos + 2];
            tok_buf[2] = '\0';
            if (compare_null_terminated_strings(tok_buf,&DAT_105a95c8/*ROM: "**"*/) != 0) {
              if (out_size <= addr) {
                error = true;
                break;
              }
              int val = allocate_buffer_with_status(tok_buf,(uint32_t *)0x0,0x10);
              out[addr] = (char)val;
            }
            addr = (addr + 1) & 0xffff;
            pos += 3;
          }
          else if ((c == '!') || (c == ';')) break;
        }
        pos++;
      } while (line_buf[pos] != '\0');
    }
    csv += line_len;
  } while(true);
}

/* @k10d eeprom_svc_read_line @ 0x1046ee6c
 * name: verified (ROM-verified: CRLF line splitter)
 * unit: 158_sr_dma_control (Service-Menu ROM/EEPROM SD-Card Dumper & Flasher)
 * purpose:
 *   Copies a line from source buffer to destination until CRLF is found.
 *   Returns byte count in *arg3, and 1 if line was terminated by CRLF.
 * @end */
uint32_t eeprom_svc_read_line(ServiceCtrl *self, char *src, int *len_out, void *dst)

{
  char *out = (char *)dst;
  int pos = 0;
  uint32_t terminated = 0;

  if (*src != '\0') {
    do {
      if ((src[pos] == '\r') && (src[pos + 1] == '\n')) {
        out[pos] = 0;
        pos += 2;
        terminated = 1;
        break;
      }
      out[pos] = src[pos];
      pos++;
    } while (src[pos] != '\0');
  }
  *len_out = pos;
  return terminated;
}

/* @k10d rom_dump_companion_to_sd @ 0x1046eea6
 * name: verified (ROM-verified: COMPANION 256 KiB ROM dumper to SD)
 * unit: 158_sr_dma_control (Service-Menu ROM/EEPROM SD-Card Dumper & Flasher)
 * purpose:
 *   Dumps 256 KiB of companion ROM to SD card in 16 x 16 KiB chunks
 *   from 0x0C0000..0x0FFFFF -> CPU_ROM_STORE. Service menu item 7.
 * @end */
int rom_dump_companion_to_sd(ServiceCtrl *self, void *arg2)

{
  EepromTransferReq cfg;
  void *sd_fs;
  uint8_t *rom_buf;
  uint32_t handle = 0;
  int ok;
  uint chunk;
  uint rom_addr;

  cfg.offset = 0;
  cfg.size = 0;
  cfg.buffer = 0;
  sd_fs = sdfs_from_camera();
  ok = sdfs_open(sd_fs, arg2, 0, &handle);
  if (ok != 0) {
    svc_diag_ctrl_enter_service_mode(self);
    rom_buf = (uint8_t *)heap_alloc_2(0x4000);
    rom_addr = CPU_ROM_STORE;
    cfg.size = 0x4000;
    cfg.buffer = rom_buf;
    for (chunk = 0; chunk < 16; chunk++) {
      cfg.offset = rom_addr;
      ok = svc_transport_read_companion_chunk(self,&cfg.offset);
      if (ok == 0) break;
      sdfs_write(sd_fs, handle, rom_buf, 0x4000);
      rom_addr += 0x4000;
    }
    sdfs_close(sd_fs, handle);
    heap_free_2((void *)rom_buf);
    svc_diag_ctrl_exit_service_mode(self);
  }
  if (ok == 0) {
    svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),5,3,(void*)(&DAT_105a95cc/*ROM*/),7,0xff);
  }
  return ok;
}

/* @k10d rom_dump_main_flash_to_sd @ 0x1046efa8
 * name: verified (ROM-verified: MAIN 8 MiB FLASH ROM dumper to SD)
 * unit: 158_sr_dma_control (Service-Menu ROM/EEPROM SD-Card Dumper & Flasher)
 * purpose:
 *   Dumps 8 MiB of main flash ROM to SD card: 0x10000000 len 0x800000 -> DSP_ROM_STORE.
 *   Service menu item 8.
 * @end */
int rom_dump_main_flash_to_sd(ServiceCtrl *self, void *arg2)

{
  void *sd_fs;
  uint32_t handle = 0;
  int ok;

  sd_fs = sdfs_from_camera();
  ok = sdfs_open(sd_fs, arg2, 0, &handle);
  if (ok != 0) {
    /* Write 8 MiB of main flash ROM to SD card */
    sdfs_write(sd_fs, handle, (void *)DSP_ROM_STORE, 0x800000);
    sdfs_close(sd_fs, handle);
  }
  return ok;
}

/* @k10d svc_transport_read_companion_chunk @ 0x1046f01e
 * name: verified (ROM-verified: sync read companion memory/ROM chunk)
 * unit: 159_sr_dust_removal (Service-Menu CPUCOM Memory/EEPROM Transport & Release Aging)
 * purpose:
 *   Synchronous read of a companion memory/ROM chunk via CPUCOM. Clears done flag,
 *   reads sensor data, sets done flag on success.
 * @end */
int svc_transport_read_companion_chunk(ServiceCtrl *self, void *arg2)

{
  int ok;

  rtos_event_flag_clear((RtosEventFlag *)self->done_flg,1);
  ok = cpucom_svc_read_companion_chunk((CpucomSvcChannel *)self->cpucom_drv,self->listener_cb,(int *)arg2);
  if (ok != 0) {
    rtos_event_flag_wait_and((RtosEventFlag *)self->done_flg,1,(uint32_t *)0x0,_DAT_105a2af0/*ROM*/);
  }
  return ok;
}

/* @k10d svc_transport_unpack_be32_words @ 0x1046f06c
 * name: verified (ROM-verified: sync read companion memory & unpack BE32 words)
 * unit: 159_sr_dust_removal (Service-Menu CPUCOM Memory/EEPROM Transport & Release Aging)
 * purpose:
 *   Reads companion memory via CPUCOM and unpacks bytes into big-endian 32-bit words.
 *   BE32 format: buf[4*i+0] = w>>24, buf[4*i+1] = w>>16, buf[4*i+2] = w>>8, buf[4*i+3] = w.
 * @end */
int svc_transport_unpack_be32_words(ServiceCtrl *self, uint32_t arg2, int byte_len, int out_base)

{
  EepromTransferReq cfg;
  uint8_t *buf;
  uint32_t *out = (uint32_t *)out_base;
  int word_count;
  int ok;
  int i;

  if (byte_len < 1) {
    return 0;
  }

  /* Round byte_len up to next multiple of 4 */
  word_count = (byte_len + 3) / 4;
  console_trace_enter_noop(0);
  console_trace_exit_noop(0);
  buf = (uint8_t *)heap_alloc_2(word_count * 4);

  /* Zero-initialize buffer */
  for (i = 0; i < word_count * 4; i++) {
    buf[i] = 0;
  }

  cfg.offset = arg2;
  cfg.size = (uint16_t)byte_len;
  cfg.buffer = buf;
  ok = svc_transport_read_companion_chunk(self,&cfg);

  if (word_count > 0) {
    /* Unpack BE32 words: MSB at +0 */
    for (i = 0; i < word_count; i++) {
      out[i] = ((uint32_t)buf[i * 4 + 0] << 0x18) |
               ((uint32_t)buf[i * 4 + 1] << 0x10) |
               ((uint32_t)buf[i * 4 + 2] << 8)    |
               ((uint32_t)buf[i * 4 + 3]);
    }
  }

  heap_free_2((void *)buf);
  return ok;
}

/* @k10d svc_transport_write_companion_chunk @ 0x1046f1d8
 * name: verified (ROM-verified: sync write companion memory chunk)
 * unit: 159_sr_dust_removal (Service-Menu CPUCOM Memory/EEPROM Transport & Release Aging)
 * purpose:
 *   Synchronous write of a companion memory chunk via CPUCOM. Clears done flag,
 *   sends buffer in chunks, sets done flag on success.
 * @end */
int svc_transport_write_companion_chunk(ServiceCtrl *self, void *arg2)

{
  int ok;

  rtos_event_flag_clear((RtosEventFlag *)self->done_flg,1);
  ok = cpucom_svc_write_companion_chunk((CpucomSvcChannel *)self->cpucom_drv,self->listener_cb,arg2);
  if (ok != 0) {
    rtos_event_flag_wait_and((RtosEventFlag *)self->done_flg,1,(uint32_t *)0x0,_DAT_105a2af0/*ROM*/);
  }
  return ok;
}

/* @k10d svc_transport_pack_and_write_companion @ 0x1046f226
 * name: verified (ROM-verified: pack BE32 words & sync write companion memory)
 * unit: 159_sr_dust_removal (Service-Menu CPUCOM Memory/EEPROM Transport & Release Aging)
 * purpose:
 *   Packs big-endian 32-bit words into a byte buffer and writes to companion memory.
 *   BE32 format: buf[4*i+0] = w>>24, buf[4*i+1] = w>>16, buf[4*i+2] = w>>8, buf[4*i+3] = w.
 * @end */
int svc_transport_pack_and_write_companion(ServiceCtrl *self, uint32_t arg2, int byte_len, int in_base)

{
  EepromTransferReq cfg;
  uint8_t *buf;
  uint32_t *in = (uint32_t *)in_base;
  int word_count;
  int ok;
  int i;

  if (byte_len < 1) {
    return 0;
  }

  /* Round byte_len up to next multiple of 4 */
  word_count = (byte_len + 3) / 4;
  buf = (uint8_t *)heap_alloc_2(word_count * 4);

  /* Pack BE32 words: MSB at +0 */
  for (i = 0; i < word_count; i++) {
    uint32_t w = in[i];
    buf[i * 4 + 0] = (uint8_t)(w >> 0x18);
    buf[i * 4 + 1] = (uint8_t)(w >> 0x10);
    buf[i * 4 + 2] = (uint8_t)(w >> 8);
    buf[i * 4 + 3] = (uint8_t)w;
  }

  cfg.offset = arg2;
  cfg.size = (uint16_t)byte_len;
  cfg.buffer = buf;
  ok = svc_transport_write_companion_chunk(self,&cfg);

  heap_free_2((void *)buf);
  return ok;
}

/* @k10d svc_eeprom_raw_read @ 0x1046f362
 * name: verified (ROM-verified: sync raw EEPROM read, dev=0 body SPI 0x62, dev=1 lens SPI 0x67)
 * unit: 159_sr_dust_removal (Service-Menu CPUCOM Memory/EEPROM Transport & Release Aging)
 * purpose:
 *   Synchronous raw EEPROM read via CPUCOM. Clears done flag, reads data in chunks,
 *   sets done flag on success.
 * @end */
int svc_eeprom_raw_read(ServiceCtrl *self, void *arg2, uint32_t arg3)

{
  int ok;

  rtos_event_flag_clear((RtosEventFlag *)self->done_flg,1);
  ok = cpucom_svc_read_eeprom_chunk((CpucomSvcChannel *)self->cpucom_drv,self->listener_cb,(uint *)arg2,(int)arg3);
  if (ok != 0) {
    rtos_event_flag_wait_and((RtosEventFlag *)self->done_flg,1,(uint32_t *)0x0,_DAT_105a2af0/*ROM*/);
  }
  return ok;
}

/* @k10d svc_eeprom_read_body_unpack @ 0x1046f3b4
 * name: verified (ROM-verified: sync read BODY EEPROM (dev=0) & unpack BE32 words)
 * unit: 159_sr_dust_removal (Service-Menu CPUCOM Memory/EEPROM Transport & Release Aging)
 * purpose:
 *   Reads body EEPROM via CPUCOM and unpacks bytes into big-endian 32-bit words.
 *   BE32 format: buf[4*i+0] = w>>24, buf[4*i+1] = w>>16, buf[4*i+2] = w>>8, buf[4*i+3] = w.
 * @end */
int svc_eeprom_read_body_unpack(ServiceCtrl *self, uint32_t arg2, int byte_len, int out_base)

{
  EepromTransferReq cfg;
  uint8_t *buf;
  uint32_t *out = (uint32_t *)out_base;
  int word_count;
  int ok;
  int i;

  if (byte_len < 1) {
    return 0;
  }

  /* Round byte_len up to next multiple of 4 */
  word_count = (byte_len + 3) / 4;
  buf = (uint8_t *)heap_alloc_2(word_count * 4);

  /* Zero-initialize buffer */
  for (i = 0; i < word_count * 4; i++) {
    buf[i] = 0;
  }

  cfg.offset = arg2;
  cfg.size = (uint16_t)byte_len;
  cfg.buffer = buf;
  ok = svc_eeprom_raw_read(self,&cfg,0);

  if (word_count > 0) {
    /* Unpack BE32 words: MSB at +0 */
    for (i = 0; i < word_count; i++) {
      out[i] = ((uint32_t)buf[i * 4 + 0] << 0x18) |
               ((uint32_t)buf[i * 4 + 1] << 0x10) |
               ((uint32_t)buf[i * 4 + 2] << 8)    |
               ((uint32_t)buf[i * 4 + 3]);
    }
  }

  heap_free_2((void *)buf);
  return ok;
}

/* @k10d svc_eeprom_raw_write @ 0x1046f510
 * name: verified (ROM-verified: sync raw EEPROM write, dev=0 body SPI 0x63, dev=1 lens SPI 0x68)
 * unit: 159_sr_dust_removal (Service-Menu CPUCOM Memory/EEPROM Transport & Release Aging)
 * purpose:
 *   Synchronous raw EEPROM write via CPUCOM. Clears done flag, writes data in chunks,
 *   sets done flag on success.
 * @end */
int svc_eeprom_raw_write(ServiceCtrl *self, void *arg2, uint32_t arg3)

{
  int ok;

  rtos_event_flag_clear((RtosEventFlag *)self->done_flg,1);
  ok = cpucom_svc_write_eeprom_chunk((CpucomSvcChannel *)self->cpucom_drv,self->listener_cb,(uint *)arg2,(int)arg3);
  if (ok != 0) {
    rtos_event_flag_wait_and((RtosEventFlag *)self->done_flg,1,(uint32_t *)0x0,_DAT_105a2af0/*ROM*/);
  }
  return ok;
}

/* @k10d svc_eeprom_pack_and_write_body @ 0x1046f562
 * name: verified (ROM-verified: pack BE32 words & sync write BODY EEPROM (dev=0))
 * unit: 159_sr_dust_removal (Service-Menu CPUCOM Memory/EEPROM Transport & Release Aging)
 * purpose:
 *   Packs big-endian 32-bit words into a byte buffer and writes to body EEPROM.
 *   BE32 format: buf[4*i+0] = w>>24, buf[4*i+1] = w>>16, buf[4*i+2] = w>>8, buf[4*i+3] = w.
 * @end */
int svc_eeprom_pack_and_write_body(ServiceCtrl *self, uint32_t arg2, int byte_len, int in_base)

{
  EepromTransferReq cfg;
  uint8_t *buf;
  uint32_t *in = (uint32_t *)in_base;
  int word_count;
  int ok;
  int i;

  if (byte_len < 1) {
    return 0;
  }

  /* Round byte_len up to next multiple of 4 */
  word_count = (byte_len + 3) / 4;
  buf = (uint8_t *)heap_alloc_2(word_count * 4);

  /* Pack BE32 words: MSB at +0 */
  for (i = 0; i < word_count; i++) {
    uint32_t w = in[i];
    buf[i * 4 + 0] = (uint8_t)(w >> 0x18);
    buf[i * 4 + 1] = (uint8_t)(w >> 0x10);
    buf[i * 4 + 2] = (uint8_t)(w >> 8);
    buf[i * 4 + 3] = (uint8_t)w;
  }

  cfg.offset = arg2;
  cfg.size = (uint16_t)byte_len;
  cfg.buffer = buf;
  ok = svc_eeprom_raw_write(self,&cfg,0);

  heap_free_2((void *)buf);
  return ok;
}

/* @k10d svc_eeprom_commit_reload @ 0x1046f6a0
 * name: verified (ROM-verified: sync commit/reload body EEPROM via send_cpucom_command_sequence)
 * unit: 159_sr_dust_removal (Service-Menu CPUCOM Memory/EEPROM Transport & Release Aging)
 * purpose:
 *   Synchronous commit/reload of body EEPROM. Clears done flag, sends CPUCOM command
 *   sequence, sets done flag on success.
 * @end */
int svc_eeprom_commit_reload(ServiceCtrl *self)

{
  int ok;

  rtos_event_flag_clear((RtosEventFlag *)self->done_flg,1);
  ok = cpucom_svc_cmd_0x64((CpucomSvcChannel *)self->cpucom_drv,self->listener_cb);
  if (ok != 0) {
    rtos_event_flag_wait_and((RtosEventFlag *)self->done_flg,1,(uint32_t *)0x0,_DAT_105a2af0/*ROM*/);
  }
  return ok;
}

/* @k10d svc_eeprom_read_lens_unpack @ 0x1046f6ea
 * name: verified (ROM-verified: sync read LENS EEPROM (dev=1) & unpack BE32 words)
 * unit: 159_sr_dust_removal (Service-Menu CPUCOM Memory/EEPROM Transport & Release Aging)
 * purpose:
 *   Reads lens EEPROM via CPUCOM and unpacks bytes into big-endian 32-bit words.
 *   BE32 format: buf[4*i+0] = w>>24, buf[4*i+1] = w>>16, buf[4*i+2] = w>>8, buf[4*i+3] = w.
 * @end */
int svc_eeprom_read_lens_unpack(ServiceCtrl *self, uint32_t arg2, int byte_len, int out_base)

{
  EepromTransferReq cfg;
  uint8_t *buf;
  uint32_t *out = (uint32_t *)out_base;
  int word_count;
  int ok;
  int i;

  if (byte_len < 1) {
    return 0;
  }

  /* Round byte_len up to next multiple of 4 */
  word_count = (byte_len + 3) / 4;
  buf = (uint8_t *)heap_alloc_2(word_count * 4);

  /* Zero-initialize buffer */
  for (i = 0; i < word_count * 4; i++) {
    buf[i] = 0;
  }

  cfg.offset = arg2;
  cfg.size = (uint16_t)byte_len;
  cfg.buffer = buf;
  ok = svc_eeprom_raw_read(self,&cfg,1);

  if (word_count > 0) {
    /* Unpack BE32 words: MSB at +0 */
    for (i = 0; i < word_count; i++) {
      out[i] = ((uint32_t)buf[i * 4 + 0] << 0x18) |
               ((uint32_t)buf[i * 4 + 1] << 0x10) |
               ((uint32_t)buf[i * 4 + 2] << 8)    |
               ((uint32_t)buf[i * 4 + 3]);
    }
  }

  heap_free_2((void *)buf);
  return ok;
}

/* @k10d svc_eeprom_pack_and_write_lens @ 0x1046f846
 * name: verified (ROM-verified: pack BE32 words & sync write LENS EEPROM (dev=1))
 * unit: 159_sr_dust_removal (Service-Menu CPUCOM Memory/EEPROM Transport & Release Aging)
 * purpose:
 *   Packs big-endian 32-bit words into a byte buffer and writes to lens EEPROM.
 *   BE32 format: buf[4*i+0] = w>>24, buf[4*i+1] = w>>16, buf[4*i+2] = w>>8, buf[4*i+3] = w.
 * @end */
int svc_eeprom_pack_and_write_lens(ServiceCtrl *self, uint32_t arg2, int byte_len, int in_base)

{
  EepromTransferReq cfg;
  uint8_t *buf;
  uint32_t *in = (uint32_t *)in_base;
  int word_count;
  int ok;
  int i;

  if (byte_len < 1) {
    return 0;
  }

  /* Round byte_len up to next multiple of 4 */
  word_count = (byte_len + 3) / 4;
  buf = (uint8_t *)heap_alloc_2(word_count * 4);

  /* Pack BE32 words: MSB at +0 */
  for (i = 0; i < word_count; i++) {
    uint32_t w = in[i];
    buf[i * 4 + 0] = (uint8_t)(w >> 0x18);
    buf[i * 4 + 1] = (uint8_t)(w >> 0x10);
    buf[i * 4 + 2] = (uint8_t)(w >> 8);
    buf[i * 4 + 3] = (uint8_t)w;
  }

  cfg.offset = arg2;
  cfg.size = (uint16_t)byte_len;
  cfg.buffer = buf;
  ok = svc_eeprom_raw_write(self,&cfg,1);

  heap_free_2((void *)buf);
  return ok;
}

/* @k10d svc_menu_display_dispatch @ 0x1046f984
 * name: verified (ROM-verified: service-menu display/mode helper dispatcher)
 * unit: 159_sr_dust_removal (Service-Menu CPUCOM Memory/EEPROM Transport & Release Aging)
 * purpose:
 *   Dispatches service-menu display operations based on selector value (0-3).
 *   NOTE: preserves r7_in passthrough on case 3!
 * @end */
void svc_menu_display_dispatch(ServiceCtrl *self, int arg2, uint32_t arg3, uint32_t r7_in)

{
  if (arg2 == 0) {
    svc_ctrl_draw_fw_version((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),arg3);
  }
  else if (arg2 == 1) {
    svc_ctrl_draw_pkt_n_info((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),arg3);
  }
  else if (arg2 == 2) {
    svc_ctrl_draw_fw_version((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),arg3);
    svc_ctrl_draw_pkt_n_info((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),arg3);
  }
  else if (arg2 == 3) {
    /* r7_in passthrough — critical for FRV calling convention */
    svc_ctrl_draw_hw_rev((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),(uint32_t)(3),(uint32_t)(arg3),(void *)(r7_in));
  }
}

/* @k10d svc_menu_release_aging_loop @ 0x1046f9e4
 * name: verified (ROM-verified: service-menu release aging loop)
 * unit: 159_sr_dust_removal (Service-Menu CPUCOM Memory/EEPROM Transport & Release Aging)
 * purpose:
 *   Runs release cycles for dust removal aging. Shows "RELEASE TIMES" progress when
 *   arg3 != 0. Loops arg2 times, or until stopped when arg2 < 1 (aging mode).
 * @end */
void svc_menu_release_aging_loop(ServiceCtrl *self, uint8_t *arg2, int arg3, uint8_t *arg4)

{
  char osd_buf[80];
  int singleton;
  uint32_t dispatcher;
  void *rel_ctx;
  cls_105a6eac cfg;
  int cycle = 0;
  bool finite = (0 < (int)arg2);

  singleton = cpucom_cam_ctrl_mgr_instance();
  dispatcher = *(uint32_t *)(singleton + 4);
  rel_ctx = self->release_ctx;
  self->cancel_flag = 0;
  svc_display_mgr_post_event(self,1);
  cpucom_poll_timeout_rst_low((CpucomPollTimeout *)(uintptr_t)(rel_ctx));
  cpucom_poll_timeout_req_low((CpucomPollTimeout *)(uintptr_t)((uint32_t)rel_ctx));
  svc_ctrl_set_mode_flag_02((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),0);
  cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)(&cfg));

  /* Wait for initial state */
  if (self->cancel_flag == '\0') {
    do {
      cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)((int)self->eeprom_cfg),&cfg);
      if (cpucom_status_at_pkt_has_field((CpucomStatusAtPkt *)(uintptr_t)(&cfg), 4) != 0) break;
      check_kernel_call_success_10459fea(0xa);
    } while (self->cancel_flag == '\0');
  }

  /* Show "RELEASE TIMES" header if requested */
  if (arg3 != 0) {
    svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),2,5,(byte *)(0x105a95d8/*ROM*/),7,0xff);
  }

  /* Main release cycle loop */
  do {
    if (self->cancel_flag != '\0') break;
    cycle++;

    /* Show progress: "n" or "n / m" */
    if (arg3 != 0) {
      osd_buf[0] = '\0';
      if (finite) {
        format_string_to_buffer_10545140(osd_buf,(char *)0x105a95ec/*ROM: "%4d / %4d"*/,(void *)(uintptr_t)cycle,arg2);
      } else {
        format_string_to_buffer_10545140(osd_buf,(char *)0x105a95e8/*ROM: "%4d"*/,(void *)(uintptr_t)cycle,arg2);
      }
      svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),4,7,(byte *)osd_buf,7,0xff);
    }

    /* Release cycle */
    cpucom_poll_timeout_req_low((CpucomPollTimeout *)(uintptr_t)((uint32_t)rel_ctx));
    if (finite) {
      cpucom_cam_ctrl_send_ctrl_78_7a((CpucomCamCtrl *)(uintptr_t)((int)(dispatcher)),(char *)self->listener_cb,0);
    }

    /* Wait for transaction completion */
    while (cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)(uintptr_t)((int)rel_ctx)) != 0 &&
           self->cancel_flag == '\0') {
      check_kernel_call_success_10459fea(0x1);
    }
    cpucom_poll_timeout_rst_high((CpucomPollTimeout *)(uintptr_t)(rel_ctx));

    while (cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)(uintptr_t)((int)rel_ctx)) != 0 &&
           self->cancel_flag == '\0') {
      check_kernel_call_success_10459fea(0x1);
    }
    cpucom_poll_timeout_rst_low((CpucomPollTimeout *)(uintptr_t)(rel_ctx));

    while (cpucom_poll_timeout_rdy_is_low((CpucomPollTimeout *)(uintptr_t)((int)rel_ctx)) != 0 &&
           self->cancel_flag == '\0') {
      check_kernel_call_success_10459fea(0x1);
    }
    cpucom_poll_timeout_rst_high((CpucomPollTimeout *)(uintptr_t)(rel_ctx));

    while (cpucom_poll_timeout_rdy_is_high((CpucomPollTimeout *)(uintptr_t)((int)rel_ctx)) != 0 &&
           self->cancel_flag == '\0') {
      check_kernel_call_success_10459fea(0x1);
    }
    cpucom_poll_timeout_rst_low((CpucomPollTimeout *)(uintptr_t)(rel_ctx));
    cpucom_poll_timeout_req_high((CpucomPollTimeout *)(uintptr_t)(rel_ctx));
    check_kernel_call_success_10459fea(0x64);

  } while (!finite || cycle < (int)arg2);

  /* Teardown */
  svc_ctrl_set_mode_flag_02((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),1);
  cpucom_poll_timeout_req_high((CpucomPollTimeout *)(uintptr_t)(rel_ctx));
  cpucom_poll_timeout_rst_low((CpucomPollTimeout *)(uintptr_t)(rel_ctx));
  svc_display_mgr_post_event(self,0);

  /* Show "END" if requested */
  if (arg3 != 0) {
    svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self),6,8,(byte *)(0x105a95f8/*ROM: "END"*/),2,0xff);
  }

  self->cancel_flag = 0;
  svc_display_mgr_post_event(self,0);
  cpucom_status_at_pkt_delete((CpucomStatusAtPkt *)(uintptr_t)(&cfg), 2);
}

/* @k10d svc_set_cancel_flag @ 0x1046fd04
 * name: verified (ROM-verified: sets cancel/abort flag *(uint8_t*)(self+0x10) = 1)
 * unit: 159_sr_dust_removal (Service-Menu CPUCOM Memory/EEPROM Transport & Release Aging)
 * purpose:
 *   Sets the cancel/abort flag on the ServiceCtrl object.
 * @end */
void svc_set_cancel_flag(ServiceCtrl *self)

{
  self->cancel_flag = 1;
}

/* @k10d svc_diag_set_led_mode_2 @ 0x1046fd0c
 * Service diagnostics: set LED mode via diag_ctrl (passes 2 or 0).
 * @end */
void svc_diag_set_led_mode_2(ServiceCtrl *self, int arg2)

{
  uint32_t mode;

  mode = 2;
  if (arg2 == 0) {
    mode = 0;
  }
  cpucom_cam_cmd_0x83((CpucomCameraChannel *)(uintptr_t)(self->diag_ctrl), mode);
}

/* @k10d svc_diag_set_indicator_a @ 0x1046fd28
 * Service diagnostics: set indicator A via diag_ctrl (passes 1 or 0xff).
 * @end */
void svc_diag_set_indicator_a(ServiceCtrl *self, int arg2)

{
  uint32_t val;

  val = 1;
  if (arg2 == 0) {
    val = 0xff;
  }
  cpucom_cam_cmd_0x85_buf((CpucomCameraChannel *)(uintptr_t)(self->diag_ctrl), val);
}

/* @k10d svc_diag_set_superimpose_all_on @ 0x1046fd44
 * Service diagnostics: set SUPERIMPOSE ALL ON via diag_ctrl (passes 10 or 0xff).
 * @end */
void svc_diag_set_superimpose_all_on(ServiceCtrl *self, int arg2)

{
  uint32_t val;

  val = 10;
  if (arg2 == 0) {
    val = 0xff;
  }
  cpucom_cam_cmd_0x84((CpucomCameraChannel *)(uintptr_t)(self->diag_ctrl), val);
}

/* @k10d svc_diag_set_indicator_b_mmio @ 0x1046fd60
 * Service diagnostics: set indicator B via diag_ctrl (passes 3 or 0xff) + sets MMIO bit 0x7f.
 * @end */
void svc_diag_set_indicator_b_mmio(ServiceCtrl *self, int arg2)

{
  void *sram_buf;
  uint32_t val;

  val = 3;
  if (arg2 == 0) {
    val = 0xff;
  }
  cpucom_cam_cmd_0x84((CpucomCameraChannel *)(uintptr_t)(self->diag_ctrl), val);
  sram_buf = (void *)service_registry_get_instance();
  val = service_registry_lookup(sram_buf, 0x7f);
  gpio_pin_driver_write_data((GpioPinDriver *)(void *)val, arg2);
}

/* @k10d svc_diag_set_indicator_c @ 0x1046fd9e
 * Service diagnostics: set indicator C via diag_ctrl (passes 2 or 0xff).
 * @end */
void svc_diag_set_indicator_c(ServiceCtrl *self, int arg2)

{
  uint32_t val;

  val = 2;
  if (arg2 == 0) {
    val = 0xff;
  }
  cpucom_cam_cmd_0x84((CpucomCameraChannel *)(uintptr_t)(self->diag_ctrl), val);
}

/* @k10d svc_lens_comm_check @ 0x1046fdba
 * Service diagnostics: LENS COMUNICATION CHECK — shows OSD, waits 200ms, runs lens check.
 * ROM string: "LENS COMUNICATION CHECK" (0x105a95fc)
 * @end */
void svc_lens_comm_check(ServiceCtrl *self)

{
  uint16_t *cfg_h;
  uint32_t auStack_14[2];

  cfg_h = (uint16_t *)auStack_14;
  self->lens_comm_cancel = 0;
  svc_display_mgr_post_event(self, 1);
  /* Show "LENS COMUNICATION CHECK" OSD */
  cfg_h[1] = 7;
  cfg_h[3] = 0xff;
  svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 4, 3, (byte *)(0x105a95fc/*ROM*/), cfg_h[1], cfg_h[3]);
  /* Wait 200ms */
  check_kernel_call_success_10459fea(0xc8);
  /* Run lens comm check via diag_ctrl */
  svc_diag_ctrl_enter_service_mode(self);
  cpucom_cam_cmd_0xa3((CpucomCameraChannel *)(uintptr_t)((int *)(self->diag_ctrl)));
  self->lens_comm_cancel = 0;
  svc_display_mgr_post_event(self, 0);
}

/* @k10d svc_lens_comm_check_cancel @ 0x1046fe2a
 * Service diagnostics: cancel LENS COMUNICATION CHECK (sets +0x11 = 1).
 * @end */
void svc_lens_comm_check_cancel(ServiceCtrl *self)

{
  self->lens_comm_cancel = 1;
}

/* @k10d svc_af_pint_offset_monitor @ 0x1046fe32
 * Service diagnostics: AF PINT OFFSET live monitor — shows ICCD/OBJ2M/SHIFT values.
 * ROM strings: "AF PINT OFFSET" (0x105a9614), "ICCD PINT: %4d[UM]" (0x105a9624),
 *              "OBJ 2M : %4d[MM]" (0x105a9638), "PINT SHIFT:%5d[UM]" (0x105a964c)
 * @end */
void svc_af_pint_offset_monitor(ServiceCtrl *self)

{
  void *val;
  uint8_t *osd_buf;
  uint16_t *cfg_h;
  /* stock frame offsets 0xa0..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_a0[2];
    uint8_t pad_0_[48];
    uint8_t auStack_68[80];
  } frame_;
  struct {   /* stock frame layout: SP-0x18 .. SP-0x8 (0x10 bytes) */
    CpucomAfPintPkt cStack_18;  /* +0x00 */
    CpucomPintShiftPkt cStack_10;  /* +0x08 */
    uint8_t tail_[4];
  } _cfg_18;

  cfg_h = (uint16_t *)frame_.auStack_a0;
  self->af_pint_cancel = 0;
  svc_display_mgr_post_event(self, 1);
  cpucom_af_pint_pkt_new(&_cfg_18.cStack_18);
  cpucom_pint_shift_pkt_new(&_cfg_18.cStack_10);
  check_kernel_call_success_10459fea(0x100);
  /* Show "AF PINT OFFSET" header */
  osd_buf = &DAT_105a9614/*ROM*/;
  cfg_h[1] = 3;
  cfg_h[3] = 0xff;
  svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 2, 6, &DAT_105a9614/*ROM*/, cfg_h[1], cfg_h[3]);

  /* Live monitor loop: poll volatile +0x12 cancel flag */
  if (self->af_pint_cancel == 0) {
    do {
      cpucom_status_get_pkt_v((CpucomStatusChannel *)(uintptr_t)((int)self->eeprom_cfg), &_cfg_18.cStack_18);
      cpucom_status_get_pkt_w((CpucomStatusChannel *)(uintptr_t)((int)self->eeprom_cfg), &_cfg_18.cStack_10);

      /* ICCD PINT: %4d[UM] */
      val = (void *)cpucom_af_pint_pkt_get_field(&_cfg_18.cStack_18, 0);
      format_string_to_buffer_10545140(frame_.auStack_68, &DAT_105a9624/*ROM*/, val, osd_buf);
      cfg_h[1] = 7;
      cfg_h[3] = 0xff;
      osd_buf = frame_.auStack_68;
      svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 4, 2, frame_.auStack_68, cfg_h[1], cfg_h[3]);

      /* OBJ 2M : %4d[MM] */
      val = (void *)cpucom_af_pint_pkt_get_field(&_cfg_18.cStack_18, 1);
      format_string_to_buffer_10545140(frame_.auStack_68, &DAT_105a9638/*ROM*/, val, osd_buf);
      cfg_h[1] = 7;
      cfg_h[3] = 0xff;
      osd_buf = frame_.auStack_68;
      svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 5, 2, frame_.auStack_68, cfg_h[1], cfg_h[3]);

      /* PINT SHIFT:%5d[UM] */
      val = (void *)cpucom_pint_shift_pkt_get_field(&_cfg_18.cStack_10);
      format_string_to_buffer_10545140(frame_.auStack_68, &DAT_105a964c/*ROM*/, val, osd_buf);
      cfg_h[1] = 7;
      cfg_h[3] = 0xff;
      osd_buf = frame_.auStack_68;
      svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 7, 2, frame_.auStack_68, cfg_h[1], cfg_h[3]);

      check_kernel_call_success_10459fea(0x80);
    } while (self->af_pint_cancel == 0);
  }

  /* Teardown */
  self->af_pint_cancel = 0;
  svc_display_mgr_post_event(self, 0);
  cpucom_pint_shift_pkt_delete(&_cfg_18.cStack_10, 2);
  cpucom_af_pint_pkt_delete(&_cfg_18.cStack_18, 2);
}

/* @k10d svc_af_pint_monitor_cancel @ 0x1046ffc2
 * Service diagnostics: cancel AF PINT OFFSET monitor (sets +0x12 = 1).
 * @end */
void svc_af_pint_monitor_cancel(ServiceCtrl *self)

{
  self->af_pint_cancel = 1;
}

/* @k10d svc_superimpose_all_on_test @ 0x1046ffca
 * Service diagnostics: SUPERIMPOSE ALL ON test — shows OSD, enables superimpose, polls +0x13.
 * ROM string: " SUPERIMPOSE ALL ON..." (0x105a9660)
 * @end */
void svc_superimpose_all_on_test(ServiceCtrl *self)

{
  char cancel;
  uint16_t *cfg_h;
  uint32_t auStack_14[2];

  cfg_h = (uint16_t *)auStack_14;
  self->superimpose_cancel = 0;
  svc_display_mgr_post_event(self, 1);
  svc_ctrl_set_mode_flag_0a((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 1);
  /* Show " SUPERIMPOSE ALL ON..." OSD */
  cfg_h[1] = 3;
  cfg_h[3] = 0xff;
  svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 3, 1, (byte *)(0x105a9660/*ROM*/), cfg_h[1], cfg_h[3]);
  /* Enable superimpose */
  svc_diag_set_superimpose_all_on(self, 1);

  /* Poll volatile +0x13 cancel flag */
  cancel = self->superimpose_cancel;
  while (cancel == '\0') {
    check_kernel_call_success_10459fea(0x64);
    cancel = self->superimpose_cancel;
  }

  /* Disable superimpose + teardown */
  svc_diag_set_superimpose_all_on(self, 0);
  self->superimpose_cancel = 0;
  svc_display_mgr_post_event(self, 0);
}

/* @k10d svc_superimpose_test_cancel @ 0x10470040
 * Service diagnostics: cancel SUPERIMPOSE ALL ON test (sets +0x13 = 1).
 * @end */
void svc_superimpose_test_cancel(ServiceCtrl *self)

{
  self->superimpose_cancel = 1;
}

/* @k10d svc_osd_alloc_and_enable_display @ 0x10470048
 * ServiceCtrl: allocates two 0x96000-byte OSD buffers, configures display, enables output.
 * @end */
void svc_osd_alloc_and_enable_display(ServiceCtrl *self)

{
  void *heap;
  uint32_t buf_a;
  int buf_b;
  int debug_mode;
  uint32_t display_state;

  heap = (void *)get_system_heap();
  buf_a = mempool_get_block(heap, (void *)0x96000, 0);
  self->osd_buf_a = buf_a;

  heap = (void *)get_system_heap();
  buf_b = mempool_get_block(heap, (void *)0x96000, 0);
  self->osd_buf_b = buf_b;

  if (((int)self->osd_buf_a != 0) && (buf_b != 0)) {
    osd_display_driver_configure_output((OsdDisplayDriver *)(uintptr_t)((int)self->sr_state_mgr), (int)self->osd_buf_a, buf_b);
    osd_display_driver_enable_layers((OsdDisplayDriver *)(uintptr_t)(self->sr_state_mgr), 0x7fff);
    osd_display_driver_clear_fb((OsdDisplayDriver *)(uintptr_t)(self->sr_state_mgr), self->osd_buf_a, 1);
    osd_display_driver_clear_fb((OsdDisplayDriver *)(uintptr_t)(self->sr_state_mgr), self->osd_buf_b, 0);

    debug_mode = svc_is_debug_mode_enabled(self);
    if (debug_mode == 0) {
      display_state = svc_is_debug_mode_enabled(self);
      debug_mode = 0;
    }
    else {
      display_state = svc_is_debug_mode_enabled(self);
      debug_mode = 2;
    }
    svc_menu_display_dispatch(self, debug_mode, display_state, __frv_reg_unset(7));
    osd_display_driver_enable((OsdDisplayDriver *)(uintptr_t)(self->sr_state_mgr));
    check_kernel_call_success_10459fea(0x1388);
    osd_display_driver_disable((OsdDisplayDriver *)(uintptr_t)((int)self->sr_state_mgr));
  }

  heap = (void *)get_system_heap();
  mempool_release_block(heap, (void *)(uintptr_t)self->osd_buf_a);
  heap = (void *)get_system_heap();
  mempool_release_block(heap, (void *)(uintptr_t)self->osd_buf_b);
  self->osd_buf_a = 0;
  self->osd_buf_b = 0;
}

/* @k10d svc_dsp_adj_dat_save_to_sd @ 0x10470158
 * ServiceCtrl: reads DSP adj blocks 3 & 0x85 (0x12000 B) via SRAM table 0xa7, writes to SD.
 * @end */
uint32_t svc_dsp_adj_dat_save_to_sd(ServiceCtrl *self, void *arg2)

{
  void *sram_buf;
  uint32_t adj_table;
  int heap_buf;
  int ok;
  int *sdfs;

  uint32_t result;

  sram_buf = (void *)service_registry_get_instance();
  adj_table = service_registry_lookup(sram_buf, 0xa7);
  result = 0;
  heap_buf = heap_alloc_2(0x12000);
  ok = nor_flash_copy_buffer_with_length_check(adj_table, 3, heap_buf, 0x1000);
  if ((ok == 0) && (ok = nor_flash_copy_buffer_with_length_check(adj_table, 0x85, heap_buf + 0x2000, 0x8000), ok == 0)) {
    sdfs = sdfs_from_camera();
    uint32_t handle = 0;
    if (sdfs_open((void *)sdfs, arg2, 0, &handle) != 0) {
      result = (uint32_t)sdfs_write((void *)sdfs, handle, (void *)(uintptr_t)heap_buf, 0x12000);
      sdfs_close((void *)sdfs, handle);
    }
  }
  heap_free_2((void *)(uintptr_t)(heap_buf));
  return result;
}

/* @k10d svc_dsp_adj_dat_load_from_sd @ 0x10470228
 * ServiceCtrl: reads 0x12000 B from SD via sdfs_*, writes DSP adj blocks 3 & 0x85.
 * @end */
bool svc_dsp_adj_dat_load_from_sd(ServiceCtrl *self, void *arg2)

{
  int *sdfs;
  int handle;
  bool ok;
  struct {   /* stock frame layout: SP-0x2c .. SP-0x8 (0x24 bytes) */
    SdFileInfo file_info;  /* +0x00 */
    uint32_t handle;       /* +0x20 */
  } _cfg_2c;

  sdfs = sdfs_from_camera();
  sd_file_info_new((SdFileInfo *)(uintptr_t)((cls_105ab468 *)&_cfg_2c.file_info));
  handle = sdfs_locked_stat((SdFsLocked *)(uintptr_t)(sdfs), arg2, (cls_105ab468 *)&_cfg_2c.file_info);
  ok = false;
  if ((handle != 0) && (_cfg_2c.file_info.file_size == 0x12000)) {
    _cfg_2c.handle = 0;
    if (sdfs_open((void *)sdfs, arg2, 1, &_cfg_2c.handle) != 0) {
      int heap_buf = heap_alloc_2(0x12000);
      sdfs_read((void *)sdfs, _cfg_2c.handle, (void *)(uintptr_t)heap_buf, 0x12000);
      sdfs_close((void *)sdfs, _cfg_2c.handle);
      void *sram_buf = (void *)service_registry_get_instance();
      uint32_t adj_table = service_registry_lookup(sram_buf, 0xa7);
      nor_flash_copy_buffer_with_clamped_length(adj_table, 3, heap_buf, 0x1000);
      ok = nor_flash_copy_buffer_with_clamped_length(adj_table, 0x85, heap_buf + 0x2000, 0x8000) == 0;
      heap_free_2((cls_105c0074 *)(heap_buf));
    }
  }
  sd_file_info_delete((SdFileInfo *)(uintptr_t)((cls_105ab468 *)&_cfg_2c.file_info), 2);
  return ok;
}

/* @k10d svc_write_8byte_param_block @ 0x10470334
 * ServiceCtrl: copies 8 bytes from source buffer to stack, passes to handler if flag set.
 * @end */
void svc_write_8byte_param_block(ServiceCtrl *self, int arg2, int arg3)

{
  RtcClockMgr *mgr;
  RtcClock *clock;
  uint8_t buf[8];
  int i;

  mgr = rtc_clock_mgr_get_instance();
  clock = mgr->clock;
  if (arg3 != 0) {
    for (i = 0; i < 8; i++) {
      buf[i] = *(uint8_t *)(arg2 + i);
    }
    rtc_clock_hw_read_time(clock, buf);
    calendar_date_delete(buf, 2);
  }
  rtc_clock_hw_write_time(clock, (uint16_t *)(arg2));
}

/* @k10d svc_sdram_dma_verify_test @ 0x1047038c
 * ServiceCtrl: 1 MiB ramp DMA verify test (ROM strings %08X != Dst:%08X / Error / Time:%dmS).
 * @end */
int svc_sdram_dma_verify_test(ServiceCtrl *self)

{
  uint32_t dma_cfg;
  int ramp_val;
  int loop_count;
  void *src_buf;
  uint32_t src_size;
  void *dst_buf;
  void *result_ptr;
  uint8_t *msg_buf;
  uint8_t *err_buf;
  void *elapsed_ptr;
  int compare_ok;
  uint16_t *osd_cfg_h;
  uint32_t auStack_90[2];
  uint8_t auStack_60 [80];
  struct {   /* stock frame layout: the callee reads past auStack_10 */
    uint16_t auStack_10[2];
    uint32_t uStack_c;
  } _cfg_10;

  osd_cfg_h = (uint16_t *)auStack_90;
  dma_cfg = service_registry_lookup((void *)service_registry_get_instance(), 0x9c);
  src_buf = (void *)mempool_get_block((void *)get_system_heap(), (void *)0x100000, 0);
  dst_buf = (void *)mempool_get_block((void *)get_system_heap(), (void *)0x100000, 0);

  /* Fill 1 MiB ramp: src[i] = i/4, dst[i] = 0 */
  ramp_val = 0;
  loop_count = 0xffff;
  int offset = 0;
  do {
    *(int *)(offset + (int)src_buf) = ramp_val;
    *(uint32_t *)(offset + (int)dst_buf) = 0;
    *(int *)(offset + 4 + (int)src_buf) = ramp_val + 1;
    *(uint32_t *)(offset + 4 + (int)dst_buf) = 0;
    *(int *)(offset + 8 + (int)src_buf) = ramp_val + 2;
    *(uint32_t *)(offset + 8 + (int)dst_buf) = 0;
    *(int *)(offset + 0xc + (int)src_buf) = ramp_val + 3;
    *(uint32_t *)(offset + 0xc + (int)dst_buf) = 0;
    ramp_val = ramp_val + 4;
    loop_count = loop_count - 1;
    offset = offset + 0x10;
  } while (-1 < loop_count);

  RtcClockMgr *mgr = rtc_clock_mgr_get_instance();
  RtcClock *clock = mgr->clock;
  _cfg_10.auStack_10[0] = 0;
  _cfg_10.uStack_c = 0;
  rtc_clock_get_sys_ms_fwd(clock, _cfg_10.auStack_10);

  src_size = 0x100000;
  result_ptr = dst_buf;
  compare_ok = dma_channel_memcpy_sync((DmaChannelDriver *)(uintptr_t)dma_cfg, (uint32_t)(uintptr_t)src_buf, (uint32_t)(uintptr_t)dst_buf, 0x100000U);
  elapsed_ptr = (void *)(uintptr_t)rtc_clock_elapsed_ms(clock, _cfg_10.auStack_10);

  if (compare_ok == 0) {
    msg_buf = auStack_60;
    format_string_to_buffer_10545140(msg_buf, (char *)0x105a96b4/*ROM*/, result_ptr, (void *)src_size);
    osd_cfg_h[1] = 7;
    osd_cfg_h[3] = 0xff;
    svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 4, 1, msg_buf, osd_cfg_h[1], osd_cfg_h[3]);
  }
  else {
    err_buf = auStack_60;
    format_string_to_buffer_10545140(err_buf, (char *)0x105a9678/*ROM*/, result_ptr, (void *)src_size);
    osd_cfg_h[1] = 7;
    osd_cfg_h[3] = 0xff;
    svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 3, 1, err_buf, osd_cfg_h[1], osd_cfg_h[3]);

    void *mismatch_ptr = (void *)0x0;
    int mismatch_offset = 0;
    do {
      if (*(int *)(mismatch_offset + (int)src_buf) != *(int *)(mismatch_offset + (int)dst_buf)) {
        msg_buf = auStack_60;
        format_string_to_buffer_10545140(msg_buf, (char *)0x105a9688/*ROM*/, mismatch_ptr, err_buf);
        osd_cfg_h[1] = 7;
        osd_cfg_h[3] = 0xff;
        svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 4, 1, msg_buf, osd_cfg_h[1], osd_cfg_h[3]);
        format_string_to_buffer_10545140(msg_buf, (char *)0x105a969c/*ROM*/,
          *(void **)((int)mismatch_ptr * 4 + (int)src_buf),
          *(void **)((int)mismatch_ptr * 4 + (int)dst_buf));
        osd_cfg_h[1] = 7;
        osd_cfg_h[3] = 0xff;
        svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 5, 1, msg_buf, osd_cfg_h[1], osd_cfg_h[3]);
        compare_ok = 0;
        break;
      }
      mismatch_offset = mismatch_offset + 4;
      mismatch_ptr = (void *)((int)mismatch_ptr + 1);
      msg_buf = err_buf;
    } while (mismatch_offset < 0x100000);
  }

  if (compare_ok != 0) {
    format_string_to_buffer_10545140(auStack_60, (char *)0x105a96bc/*ROM*/, elapsed_ptr, msg_buf);
    osd_cfg_h[1] = 7;
    osd_cfg_h[3] = 0xff;
    svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 4, 3, auStack_60, osd_cfg_h[1], osd_cfg_h[3]);
  }

  mempool_release_block((void *)get_system_heap(), src_buf);
  mempool_release_block((void *)get_system_heap(), dst_buf);
  return compare_ok;
}

/* @k10d svc_run_blink_ramp_sequence @ 0x1047059c
 * ServiceCtrl: drives 100-step blink timer +0x4c/+0x50/+0x54 waiting on +0x44 bit 2.
 * @end */
uint32_t svc_run_blink_ramp_sequence(ServiceCtrl *self)

{
  void *timer_obj_a;
  void *timer_obj_b;

  timer_obj_a = (void *)service_registry_get_instance();
  timer_obj_a = (void *)service_registry_lookup(timer_obj_a, 0x31);
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)timer_obj_a);
  check_kernel_call_success_10459fea(0xa);

  timer_obj_b = (void *)service_registry_get_instance();
  timer_obj_b = (void *)service_registry_lookup(timer_obj_b, 0x32);
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)timer_obj_b);
  check_kernel_call_success_10459fea(0xa);

  gpio_pin_driver_set_output((GpioPinDriver *)(void *)self->blink_flag);
  rtos_event_flag_clear((RtosEventFlag *)self->done_flg, 2);
  self->blink_counter = 0;

  /* Start 100-step ramp: vtable[8](0x14, 1, 0) on blink timer sub-object */
  blink_timer_start_ramp(self, 0x14, 1, 0);

  rtos_event_flag_wait_and((RtosEventFlag *)self->done_flg, 2, (uint32_t *)0x0, _DAT_105a2af0/*ROM*/);

  /* Stop ramp: vtable[5]() on blink timer sub-object */
  blink_timer_stop_ramp(self);

  check_kernel_call_success_10459fea(0x3e8);
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)self->blink_flag);
  check_kernel_call_success_10459fea(0xa);
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)timer_obj_b);
  check_kernel_call_success_10459fea(0xa);
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)timer_obj_a);
  return 1;
}

/* @k10d svc_diag_ctrl_enter_service_mode @ 0x104706a0
 * ServiceCtrl: enters service mode (called by Units 158/160/294).
 * @end */
void svc_diag_ctrl_enter_service_mode(ServiceCtrl *self)

{
  cpucom_cam_cmd_0x80((CpucomCameraChannel *)(uintptr_t)(self->diag_ctrl));
}

/* @k10d svc_diag_ctrl_exit_service_mode @ 0x104706b2
 * ServiceCtrl: exits service mode (called by Units 158/160/294).
 * @end */
void svc_diag_ctrl_exit_service_mode(ServiceCtrl *self)

{
  cpucom_cam_cmd_0x81((CpucomCameraChannel *)(uintptr_t)(self->diag_ctrl));
}

/* @k10d svc_display_mgr_post_event @ 0x104706c4
 * ServiceCtrl: dispatches event to +0x3c display_mode_mgr (called by Units 158/159/160/294).
 * @end */
void svc_display_mgr_post_event(ServiceCtrl *self, uint32_t arg2)

{
  cpucom_cam_ctrl_dispatch_sr_cmd((CpucomCamCtrl *)(uintptr_t)((uint32_t)(uintptr_t)self->display_mode_mgr),arg2,1);
}

/* @k10d svc_lens_fw_set_mode_0_or_1 @ 0x104706d8
 * ServiceCtrl: sets lens FW mode 0 or 1.
 * @end */
void svc_lens_fw_set_mode_0_or_1(ServiceCtrl *self, int arg2)

{
  cpucom_cam_cmd_0xa8((CpucomCameraChannel *)(uintptr_t)(self->diag_ctrl), (uint32_t)(arg2 != 0));
}

/* @k10d svc_lens_fw_set_mode_0_or_2 @ 0x104706f6
 * ServiceCtrl: sets lens FW mode 0 or 2.
 * @end */
void svc_lens_fw_set_mode_0_or_2(ServiceCtrl *self, int arg2)

{
  uint32_t mode;

  if (arg2 == 0) {
    mode = 0;
  }
  else {
    mode = 2;
  }
  cpucom_cam_cmd_0xa8((CpucomCameraChannel *)(uintptr_t)(self->diag_ctrl), mode);
}

/* @k10d svc_vlens_set_ctrl_mode @ 0x10470714
 * ServiceCtrl: sets V-lens control mode based on param.
 * @end */
void svc_vlens_set_ctrl_mode(ServiceCtrl *self, int arg2)

{
  uint32_t mode;

  if (arg2 == 0) {
    mode = 0xff;
  }
  else {
    mode = 0x80;
  }
  cpucom_cam_cmd_0xa8((CpucomCameraChannel *)(uintptr_t)(self->diag_ctrl), mode);
}

/* @k10d svc_cpucom_send_cmd_0x0b_sync @ 0x10470732
 * ServiceCtrl: clears +0x44 bit 1, sends cmd 0x0b via +0x40 & +0x04, waits +0x44 bit 1.
 * @end */
void svc_cpucom_send_cmd_0x0b_sync(ServiceCtrl *self)

{
  rtos_event_flag_clear((RtosEventFlag *)self->done_flg, 1);
  write_byte_to_virtual_object((int *)(uintptr_t)self->cpucom_transport, 0xb, 1);
  cpucom_cmd02_channel_send((CpucomCmd02Channel *)(uintptr_t)((int *)self->cpucom_transport), (char *)self->listener_cb);
  rtos_event_flag_wait_and((RtosEventFlag *)self->done_flg, 1, (uint32_t *)0x0, _DAT_105a2af0/*ROM*/);
}

/* @k10d svc_lens_fw_poll_ready_and_init @ 0x10470784
 * ServiceCtrl: enters diag service mode, polls bit 8 on +0x30 up to 64x16ms, calls 1046312e on +0x2c.
 * @end */
uint32_t svc_lens_fw_poll_ready_and_init(ServiceCtrl *self)

{
  int ready;
  uint32_t result;
  int attempt;
  bool found;
  cls_105a6eac status;

  found = false;
  svc_diag_ctrl_enter_service_mode(self);
  attempt = 0;
  do {
    cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)(&status));
    cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)((int)self->eeprom_cfg), &status);
    ready = cpucom_status_at_pkt_has_field((CpucomStatusAtPkt *)(uintptr_t)(&status), 8);
    if (ready != 0) {
      cpucom_status_at_pkt_delete((CpucomStatusAtPkt *)(uintptr_t)(&status), 2);
      found = true;
      break;
    }
    check_kernel_call_success_10459fea(0x10);
    cpucom_status_at_pkt_delete((CpucomStatusAtPkt *)(uintptr_t)(&status), 2);
    attempt = attempt + 1;
  } while (attempt < 0x40);
  result = 0;
  if (found) {
    result = cpucom_cam_cmd_0xa9((CpucomCameraChannel *)(uintptr_t)(self->diag_ctrl));
  }
  return result;
}

/* @k10d svc_lens_cpu_fw_update @ 0x10470808
 * ServiceCtrl: ===LENS CPU F/W UPDATE=== (ROM strings UPDATING/COMPLETE/VERIFY ERROR/ERROR/POWER OFF).
 * @end */
bool svc_lens_cpu_fw_update(ServiceCtrl *self, int arg2, uint arg3)

{
  int singleton;
  int handler;
  uint16_t *osd_cfg_h;
  bool transfer_ok;
  bool success;
  /* stock frame offsets 0x38..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_38[2];
    uint8_t pad_0_[39];
    char cStack_9;
  } frame_;

  osd_cfg_h = (uint16_t *)frame_.auStack_38;
  success = false;
  frame_.cStack_9 = '\0';
  singleton = (uint32_t)(uintptr_t)cpucom_mgr_get_instance();
  handler = *(int *)(singleton + 0xc);
  cpucom_spi_req_disable_irq((CpucomSpiDriver *)(uintptr_t)(handler));

  /* ===LENS CPU F/W UPDATE=== */
  osd_cfg_h[1] = 6;
  osd_cfg_h[3] = 0xff;
  svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 1, 0, (byte *)(0x105a96c8/*ROM*/), osd_cfg_h[1], osd_cfg_h[3]);

  /* UPDATING */
  osd_cfg_h[1] = 3;
  osd_cfg_h[3] = 0xff;
  svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 4, 8, (byte *)(0x105a96e4/*ROM*/), osd_cfg_h[1], osd_cfg_h[3]);

  void *release_ctx = self->release_ctx;
  cpucom_poll_timeout_rst_high((CpucomPollTimeout *)(uintptr_t)(release_ctx));
  int poll_result = cpucom_wait_line_set((CpucomPollTimeout *)(uintptr_t)(release_ctx), 5000);

  if (poll_result == 0) {
    /* progress dots after UPDATING */
    osd_cfg_h[1] = 3;
    osd_cfg_h[3] = 0xff;
    svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 4, 0x10, (byte *)(0x105a96f0/*ROM*/), osd_cfg_h[1], osd_cfg_h[3]);

    int xfer_result = cpucom_spi_write_block((CpucomSpiDriver *)(uintptr_t)(handler), 0xf1, (const uint8_t *)(uintptr_t)(arg2), arg3);
    transfer_ok = xfer_result == (int)_DAT_105a7ce8/*ROM*/;

    /* progress dots after UPDATING */
    osd_cfg_h[1] = 3;
    osd_cfg_h[3] = 0xff;
    svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 4, 0x11, (byte *)(0x105a96f4/*ROM*/), osd_cfg_h[1], osd_cfg_h[3]);

    success = false;
    if (transfer_ok) {
      int read_result = cpucom_spi_read_block((CpucomSpiDriver *)(uintptr_t)(handler), 0xf1, (uint8_t *)(uintptr_t)((int)&frame_.cStack_9), 1);
      transfer_ok = read_result == (int)_DAT_105a7ce8/*ROM*/;

      /* progress dots after UPDATING */
      osd_cfg_h[1] = 3;
      osd_cfg_h[3] = 0xff;
      svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 4, 0x12, (byte *)(0x105a96f8/*ROM*/), osd_cfg_h[1], osd_cfg_h[3]);

      success = false;
      if (transfer_ok) {
        int wait_result = cpucom_wait_line_clear((CpucomPollTimeout *)(uintptr_t)((char *)release_ctx), 5000);
        success = wait_result == 0;

        osd_cfg_h[1] = 3;
        osd_cfg_h[3] = 0xff;
        svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 4, 0x13, (byte *)(0x105a96fc/*ROM*/), osd_cfg_h[1], osd_cfg_h[3]);
      }
    }
  }

  svc_ctrl_clear_osd_fb((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self));

  if (success == false) {
    /* ERROR */
    osd_cfg_h[1] = 6;
    osd_cfg_h[3] = 0xff;
    svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 3, 10, (byte *)(0x105a971c/*ROM*/), osd_cfg_h[1], osd_cfg_h[3]);
  }
  else {
    if (frame_.cStack_9 == '\x01') {
      /* COMPLETE */
      osd_cfg_h[1] = 1;
      osd_cfg_h[3] = 0xff;
      svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 3, 9, (byte *)(0x105a9700/*ROM*/), osd_cfg_h[1], osd_cfg_h[3]);
      goto LAB_104709a6;
    }
    /* VERIFY ERROR */
    osd_cfg_h[1] = 6;
    osd_cfg_h[3] = 0xff;
    svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 3, 7, (byte *)(0x105a970c/*ROM*/), osd_cfg_h[1], osd_cfg_h[3]);
  }

  success = false;
LAB_104709a6:
  cpucom_poll_timeout_rst_high((CpucomPollTimeout *)(uintptr_t)(release_ctx));
  osd_cfg_h[1] = 4;
  osd_cfg_h[3] = 0xff;
  svc_ctrl_draw_text_line((ServiceCtrl *)(uintptr_t)((int)(uintptr_t)self), 7, 10, (byte *)(0x105a9724/*ROM*/), osd_cfg_h[1], osd_cfg_h[3]);
  cpucom_spi_req_enable_irq((CpucomSpiDriver *)(uintptr_t)(handler));
  return success;
}

/* @k10d svc_ctrl_post_display_event @ 0x104709de
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 162_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Forwards a two-argument event to the sub-object pointer stored at offset 0x3c of the
 *   given structure.
 * summary:
 *   Reads a pointer from param_1 + 0x3c and calls dispatch_context_request with that
 *   pointer, a constant 0, param_2, and a constant 1. The callee's role is unknown, so the
 *   specific event type or subsystem cannot be determined. The function acts as a thin
 *   wrapper around the callee.
 * @end */
void svc_ctrl_post_display_event(ServiceCtrl *self, uint32_t event_id)
{
  cpucom_cam_ctrl_dispatch_ctx_req((CpucomCamCtrl *)(uintptr_t)((uint32_t)(uintptr_t)self->display_mode_mgr), 0, event_id, 1);
  return;
}

/* @k10d svc_ctrl_set_mode_flag_02 @ 0x104709f6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 162_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Initializes or configures a subsystem within an object by calling four helper functions
 *   on its fields.
 * summary:
 *   The function takes an object pointer (param_1) and a flag (param_2). It calls
 *   eventflag_clr_flg on the field at offset 0x44 with argument 1. It calls
 *   write_byte_to_virtual_object with the field at offset 0x40, argument 2, and the boolean
 *   value of param_2. It calls cpucom_cmd02_channel_send with the field at offset 0x40 and the
 *   field at offset 4. Finally, it calls twai_flg_obj on the field at offset 0x44 with
 *   arguments 1, 0, and a global data pointer. The specific roles of the callees are
 *   unknown, but the pattern suggests a multi-step configuration or state transition of an
 *   object's internal components.
 * @end */
void svc_ctrl_set_mode_flag_02(ServiceCtrl *self, int enable)
{
  rtos_event_flag_clear((RtosEventFlag *)self->done_flg, 1);
  write_byte_to_virtual_object((int *)self->cpucom_transport, 2, (uint)(enable != 0));
  cpucom_cmd02_channel_send((CpucomCmd02Channel *)self->cpucom_transport, (char *)self->listener_cb);
  rtos_event_flag_wait_and((RtosEventFlag *)self->done_flg, 1, (uint32_t *)0x0, _DAT_105a2af0/*ROM*/);
  return;
}

/* @k10d svc_ctrl_set_mode_flag_0a @ 0x10470a50
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 162_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Initializes and starts a timer object by setting its period, callback, and enabling it.
 * summary:
 *   The function takes a pointer to a timer object structure (param_1) and a period value
 *   (param_2). It calls eventflag_clr_flg to likely reset or initialize a sub-field at
 *   offset 0x44. It then calls write_byte_to_virtual_object with the object pointer at
 *   offset 0x40, the period param_2, and a boolean flag derived from param_2. Next,
 *   cpucom_cmd02_channel_send is called to set a callback or handler pointer at offset 4 of the
 *   object. Finally, twai_flg_obj is called to enable the timer flag/object. The sequence
 *   suggests a standard timer setup and activation routine.
 * @end */
void svc_ctrl_set_mode_flag_0a(ServiceCtrl *self, int enable)
{
  rtos_event_flag_clear((RtosEventFlag *)self->done_flg, 1);
  write_byte_to_virtual_object((int *)self->cpucom_transport, 10, (uint)(enable != 0));
  cpucom_cmd02_channel_send((CpucomCmd02Channel *)self->cpucom_transport, (char *)self->listener_cb);
  rtos_event_flag_wait_and((RtosEventFlag *)self->done_flg, 1, (uint32_t *)0x0, _DAT_105a2af0/*ROM*/);
  return;
}

/* @k10d svc_ctrl_set_mode_flag_0d @ 0x10470aaa
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 162_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Configures a state object by setting flags, mode, and callback pointers at specific
 *   offsets.
 * summary:
 *   The function takes a base pointer and an integer flag. It calls eventflag_clr_flg to
 *   set a value at offset 0x44, write_byte_to_virtual_object to configure a mode (0xd) and
 *   boolean state at offset 0x40, cpucom_cmd02_channel_send to set a callback or pointer at
 *   offset 0x40, and twai_flg_obj to register a flag object. The specific subsystem is not
 *   identifiable from the provided callees.
 * @end */
void svc_ctrl_set_mode_flag_0d(ServiceCtrl *self, int enable)
{
  rtos_event_flag_clear((RtosEventFlag *)self->done_flg, 1);
  write_byte_to_virtual_object((int *)self->cpucom_transport, 0xd, (uint)(enable != 0));
  cpucom_cmd02_channel_send((CpucomCmd02Channel *)self->cpucom_transport, (char *)self->listener_cb);
  rtos_event_flag_wait_and((RtosEventFlag *)self->done_flg, 1, (uint32_t *)0x0, _DAT_105a2af0/*ROM*/);
  return;
}

/* @k10d svc_ctrl_clear_osd_fb @ 0x10470b04
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 162_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Reads a value from param_1+0x20, transforms it via osd_display_driver_get_layer_b_fb, and
 *   writes the result back to the same location.
 * summary:
 *   The function extracts a 32-bit value from offset 0x20 of the object pointed to by
 *   param_1. It passes this value to osd_display_driver_get_layer_b_fb to compute a new value. It
 *   then calls osd_display_driver_clear_fb with the original field address, the computed value, and the
 *   constant 1, likely to store or update the field. The specific roles of the callees are
 *   unknown, so the operation is described mechanically as a read-transform-write cycle on
 *   a specific struct member.
 * @end */
void svc_ctrl_clear_osd_fb(ServiceCtrl *self)
{
  uint32_t fb_addr;

  fb_addr = osd_display_driver_get_layer_b_fb((OsdDisplayDriver *)(uintptr_t)self->sr_state_mgr);
  osd_display_driver_clear_fb((OsdDisplayDriver *)(uintptr_t)self->sr_state_mgr, (int)fb_addr, 1);
  return;
}

/* @k10d svc_ctrl_draw_text_line @ 0x10470b2c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed build_and_send_dma_command)
 * unit: 162_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Constructs a 20-byte command structure on the stack and passes it to a transmission
 *   function.
 * summary:
 *   The function initializes a local 20-byte buffer with values derived from param_1,
 *   param_5, and param_6, along with fixed constants 0x280 and 0x1e0. It calls
 *   osd_display_driver_get_layer_b_fb and get_or_init_sram_block_105343c4 to obtain additional
 *   parameters, then invokes actuator_drive with the buffer contents and other arguments.
 *   The specific subsystem (e.g., SR actuator) is not verifiable from the provided callee
 *   names.
 * @end */
void svc_ctrl_draw_text_line(ServiceCtrl *self, uint32_t row, uint32_t col, byte *text,
                             uint16_t fg_color, uint16_t bg_color)
{
  uint32_t fb_addr;
  uint32_t renderer;

  fb_addr = osd_display_driver_get_layer_b_fb((OsdDisplayDriver *)(uintptr_t)self->sr_state_mgr);
  renderer = svc_font_blitter_get_instance();
  svc_font_draw_string(renderer, text, (uint16_t)col, (uint16_t)row, fb_addr,
                 0x280, 0x1e0, fg_color, bg_color);
  return;
}

/* @k10d svc_ctrl_draw_pkt_n_info @ 0x10470b86
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Constructs a small packet from two values extracted via helper calls and sends it
 *   through a dispatch routine.
 * summary:
 *   The function allocates a temporary object (cpucom_pkt_n_new), initializes it with a
 *   value from param_1+0x30, and extracts two primary values (pvVar1, pvVar2) using
 *   cpucom_pkt_n_get_byte0 and cpucom_pkt_n_get_byte1. Depending on
 *   param_2, it either uses a default constant or extracts two additional values (uVar3,
 *   uVar4) to form a 4-byte payload. It then calls format_string_to_buffer_10545140 to
 *   process this data into a buffer, sets two 16-bit fields in the buffer to 7 and 0xff,
 *   and finally calls svc_ctrl_draw_text_line to transmit the constructed packet. The temporary
 *   object is deleted at the end.
 * @end */
void svc_ctrl_draw_pkt_n_info(ServiceCtrl *self, int extended)
{
  void *b0;
  void *b1;
  uint32_t b2;
  uint32_t b3;
  char *fmt;
  uint32_t *extra_p;
  uint8_t extra_buf[8];
  uint8_t text_buf[80];
  CpucomPktN pkt;

  extra_p = (uint32_t *)extra_buf;
  cpucom_pkt_n_new(&pkt);
  cpucom_status_get_pkt_n((CpucomStatusChannel *)(uintptr_t)self->eeprom_cfg, &pkt);
  if (extended == 0) {
    b0 = (void *)cpucom_pkt_n_get_byte0(&pkt);
    b1 = (void *)cpucom_pkt_n_get_byte1(&pkt);
    fmt = &DAT_105a974c/*ROM*/;
  }
  else {
    b0 = (void *)cpucom_pkt_n_get_byte0(&pkt);
    b1 = (void *)cpucom_pkt_n_get_byte1(&pkt);
    b2 = cpucom_pkt_n_get_byte2(&pkt);
    b3 = cpucom_pkt_n_get_byte3(&pkt);
    extra_p[0] = b2;
    extra_p[1] = b3;
    fmt = &DAT_105a9730/*ROM*/;
  }
  format_string_to_buffer_10545140(text_buf, fmt, b0, b1);
  svc_ctrl_draw_text_line(self, 5, 5, text_buf, 7, 0xff);
  cpucom_pkt_n_delete(&pkt, 2);
  return;
}

/* @k10d svc_ctrl_draw_fw_version @ 0x10470c54
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Constructs a small payload from two 16-bit values and dispatches it via a helper.
 * summary:
 *   The function initializes a local buffer, reads two 16-bit values (via
 *   return_global_word_104592ce or return_global_word_104592d8 depending on param_2), and
 *   passes them to format_string_to_buffer_10545140 along with a pointer to a static data
 *   block. It then sets two fields in the local buffer (7 and 0xff) and calls
 *   svc_ctrl_draw_text_line with the constructed payload. Finally, it calls heap_free_if_flagged to
 *   clean up or finalize the state.
 * @end */
void svc_ctrl_draw_fw_version(ServiceCtrl *self, int extended)
{
  ushort v_hi;
  ushort v_lo;
  int sub_hi;
  uint sub_lo;
  char *fmt;
  /* stock frame offsets 0x5c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t text_buf[83];
    uint8_t ver_obj;
  } frame_;

  camera_model_info_new((int)&frame_.ver_obj);
  if (extended == 0) {
    v_hi = camera_model_info_get_fw_major();
    v_lo = camera_model_info_get_fw_major();
    fmt = &DAT_105a9778/*ROM*/;
    format_string_to_buffer_10545140(frame_.text_buf, fmt, (int)(uint)v_hi >> 8, (int)(v_lo & 0xff));
  }
  else {
    v_hi = camera_model_info_get_fw_major();
    v_lo = camera_model_info_get_fw_major();
    sub_hi = camera_model_info_get_fw_minor((uint32_t)&frame_.ver_obj);
    sub_lo = camera_model_info_get_fw_minor((uint32_t)&frame_.ver_obj);
    fmt = &DAT_105a975c/*ROM*/;
    format_string_to_buffer_10545140(frame_.text_buf, fmt,
                                     (int)(uint)v_hi >> 8, (int)(v_lo & 0xff),
                                     sub_hi >> 8, (int)(sub_lo & 0xff));
  }
  svc_ctrl_draw_text_line(self, 4, 5, frame_.text_buf, 7, 0xff);
  camera_model_info_delete(&frame_.ver_obj, 2);
  return;
}

/* @k10d svc_ctrl_configure_readout @ 0x10470d22
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Passes the 4-byte field at offset 0x20 of param_1 to osd_blitter_configure_readout with
 *   two zero arguments.
 * summary:
 *   The function dereferences param_1 + 0x20 and forwards that value as the first argument
 *   to osd_blitter_configure_readout, along with two zero arguments. No other operations or
 *   side effects are visible in the pseudocode. The role of osd_blitter_configure_readout
 *   is unknown, so the specific subsystem cannot be determined.
 * @end */
void svc_ctrl_configure_readout(ServiceCtrl *self)
{
  osd_blitter_configure_readout((void *)(uintptr_t)self->sr_state_mgr, 0, 0);
  return;
}

/* @k10d svc_ctrl_draw_hw_rev @ 0x10470d38
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Constructs a small 8-byte buffer with fixed fields and passes it to a helper function.
 * summary:
 *   The function calls read_dat_50000000_upper_nibble to obtain a pointer, then calls
 *   format_string_to_buffer_10545140 to populate an 80-byte stack buffer using that
 *   pointer, a global constant, and param_4. It sets two 16-bit fields in a separate 8-byte
 *   stack buffer to 7 and 0xff, then calls svc_ctrl_draw_text_line with param_1, constants 3 and 5,
 *   the 80-byte buffer, and the two 16-bit values. The specific subsystem is not
 *   identifiable from the provided information.
 * @end */
void svc_ctrl_draw_hw_rev(ServiceCtrl *self, uint32_t unused_2, uint32_t unused_3, void *fmt_extra)
{
  void *hw_rev;
  /* stock frame offsets 0x6c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t arg_words[2];
    uint8_t  pad_0_[12];
    uint8_t  text_buf[80];
  } frame_;

  (void)unused_2;
  (void)unused_3;
  hw_rev = (void *)(uintptr_t)read_dat_50000000_upper_nibble();
  format_string_to_buffer_10545140(frame_.text_buf, &DAT_105a9788/*ROM*/, hw_rev, fmt_extra);
  svc_ctrl_draw_text_line(self, 3, 5, frame_.text_buf, 7, 0xff);
  return;
}
