/* @k10d svc_usr_dat_clear_reset_all @ 0x1046d8bc
 * ServiceCtrl: MODSET[4] USR_DAT_CLEAR — clears all 5 debug flags, notifies +0x18 vtable[4](0),
 * resets/saves settings, sends CPUCOM cmd 0x66 via 10462a46 + waits +0x44 bit 1, refreshes working copy & updates +0x3c.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void svc_usr_dat_clear_reset_all(int raw_self)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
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
  invoke_virtual_slot_13_104835f0((uint32_t)(uintptr_t)self->settings_store);
  settings_root = (SettingsRootSingleton *)(void *)get_or_create_singleton_object_10485138();
  write_structured_data_blocks(settings_root->data_blocks);
  invoke_virtual_slot_6_104836e4(self->settings_store);

  /* Save all settings blocks */
  svc_settings_sync_and_save_all(raw_self);

  /* Clear +0x44 bit 1, send CPUCOM cmd 0x66 via 10462a46, wait +0x44 bit 1 */
  eventflag_clr_flg(self->done_flg, 1);
  send_cpucom_command_sequence_10462a46((char *)(uintptr_t)self->cpucom_drv, (char *)self->listener_cb);
  twai_flg_obj(self->done_flg, 1, (void *)0x0, _DAT_105a2af0/*ROM*/);

  /* Refresh working copy & update +0x3c display/mode mgr */
  settings_root = (SettingsRootSingleton *)(void *)get_or_create_singleton_object_10485138();
  working_copy = settings_root->working_copy;
  settings_refresh_working_copy(working_copy);
  call_helper_with_two_offsets_104b9984((int)(uintptr_t)self->display_mode_mgr, working_copy);
  guarded_call_with_lock_104ba4c0((uint32_t)(uintptr_t)self->display_mode_mgr, 0, 1);
}
