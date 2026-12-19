/* @k10d svc_usr_dat_clear_reset_all @ 0x1046d8bc
 * ServiceCtrl: MODSET[4] USR_DAT_CLEAR — clears all 5 debug flags, notifies +0x18 vtable[4](0),
 * resets/saves settings, sends CPUCOM cmd 0x66 via 10462a46 + waits +0x44 bit 1, refreshes working copy & updates +0x3c.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void svc_usr_dat_clear_reset_all(int param_1)

{
  void *singleton;
  void *working_copy;

  /* Clear all 5 debug flags */
  debug_flag_writer_0x1c((int)(uintptr_t)svc_ctrl_get_debug_flags(param_1), 0);
  debug_flag_writer_0x08((int)(uintptr_t)svc_ctrl_get_debug_flags(param_1), 0);
  debug_flag_writer_0x0c((int)(uintptr_t)svc_ctrl_get_debug_flags(param_1), 0);
  write_pattern_to_offset_0x10((int)(uintptr_t)svc_ctrl_get_debug_flags(param_1), 0);
  debug_flag_writer_0x14((int)(uintptr_t)svc_ctrl_get_debug_flags(param_1), 0);

  /* Notify +0x18 vtable[4](0) */
  svc_ctrl_notify_debug_changed(param_1, 0);

  /* Reset/sync settings store */
  invoke_virtual_slot_13_104835f0((uint32_t)(uintptr_t)svc_ctrl_get_settings_store(param_1));
  singleton = (void *)get_or_create_singleton_object_10485138();
  write_structured_data_blocks(*(void **)((int)singleton + 0x24));
  invoke_virtual_slot_6_104836e4(svc_ctrl_get_settings_store(param_1));

  /* Save all settings blocks */
  svc_settings_sync_and_save_all(param_1);

  /* Clear +0x44 bit 1, send CPUCOM cmd 0x66 via 10462a46, wait +0x44 bit 1 */
  eventflag_clr_flg(svc_obj_get_done_flg(param_1), 1);
  send_cpucom_command_sequence_10462a46((char *)(uintptr_t)svc_obj_get_cpucom_drv(param_1), (char *)svc_obj_get_listener_cb(param_1));
  twai_flg_obj(svc_obj_get_done_flg(param_1), 1, (void *)0x0, _DAT_105a2af0/*ROM*/);

  /* Refresh working copy & update +0x3c display/mode mgr */
  singleton = (void *)get_or_create_singleton_object_10485138();
  working_copy = *(void **)((int)singleton + 4);
  settings_refresh_working_copy(working_copy);
  call_helper_with_two_offsets_104b9984((int)(uintptr_t)svc_ctrl_get_display_mode_mgr(param_1), working_copy);
  guarded_call_with_lock_104ba4c0((uint32_t)(uintptr_t)svc_ctrl_get_display_mode_mgr(param_1), 0, 1);
}
