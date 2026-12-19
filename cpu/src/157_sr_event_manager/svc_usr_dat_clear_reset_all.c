/* @k10d svc_usr_dat_clear_reset_all @ 0x1046d8bc
 * ServiceCtrl: MODSET[4] USR_DAT_CLEAR — clears all 5 debug flags, notifies +0x18 vtable[4](0),
 * resets/saves settings, sends CPUCOM cmd 0x66 via 10462a46 + waits +0x44 bit 1, refreshes working copy & updates +0x3c.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void svc_usr_dat_clear_reset_all(int param_1)

{
  void *pvVar1;
  int iVar2;
  
  debug_flag_writer_0x1c(*(int *)(param_1 + 0x1c),0);
  debug_flag_writer_0x08(*(int *)(param_1 + 0x1c),0);
  debug_flag_writer_0x0c(*(int *)(param_1 + 0x1c),0);
  write_pattern_to_offset_0x10(*(int *)(param_1 + 0x1c),0);
  debug_flag_writer_0x14(*(int *)(param_1 + 0x1c),0);
  iVar2 = **(int **)(param_1 + 0x18);
  (((vtbl_entry*)(iVar2))[4].fn)((int)*(int **)(param_1 + 0x18) + (int)((vtbl_entry*)(iVar2))[4].adj,0);
  invoke_virtual_slot_13_104835f0(*(uint32_t *)(param_1 + 0x14));
  iVar2 = get_or_create_singleton_object_10485138();
  write_structured_data_blocks(*(void **)(iVar2 + 0x24));
  invoke_virtual_slot_6_104836e4(*(void **)(param_1 + 0x14));
  svc_settings_sync_and_save_all(param_1);
  eventflag_clr_flg((uint32_t *)(param_1 + 0x44),1);
  send_cpucom_command_sequence_10462a46((char *)(*(uint32_t *)(param_1 + 0x34)),(char *)(param_1 + 4));
  twai_flg_obj((uint32_t *)(param_1 + 0x44),1,(void *)0x0,_DAT_105a2af0/*ROM*/);
  iVar2 = get_or_create_singleton_object_10485138();
  pvVar1 = *(void **)(iVar2 + 4);
  settings_refresh_working_copy(pvVar1);
  call_helper_with_two_offsets_104b9984(*(int *)(param_1 + 0x3c),pvVar1);
  guarded_call_with_lock_104ba4c0(*(uint32_t *)(param_1 + 0x3c),0,1);
  return;
}
