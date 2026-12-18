/* @k10d fwupdater_flash_factory_companion @ 0x10467f2c
 * name: verified (structural evidence: factory-mode flash of companion MCU only, halts on success)
 * unit: 146_firmware_update
 * purpose:
 *   Executes the factory-mode firmware update sequence for the companion MCU only:
 *   [1] Probe SD for obj->kb_companion_path (KB421C.BIN); return 0 if absent.
 *   [2] Allocate SDRAM staging pools, release old slots, notify obj->notify_obj.
 *   [3] Load image from SD into SDRAM (_DAT_800042c0).
 *   [4] Fill model_id + running version, verify header markers (slot 1).
 *   [5] FACTORY mode: NO version guard, NO LCD confirmation — flash unconditionally.
 *   [6] Query companion MCU version via CPUCOM 'N' (poll_and_query_object_state),
 *       write sequential data entries + exposure param blocks, flash companion blocks.
 *   [7] Call cleanup subroutine, deinit sub-object, __halt().
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_updater.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t fwupdater_flash_factory_companion(void *param_1)
{
  FwUpdater *obj = (FwUpdater *)param_1;
  int ok;
  uint8_t file_size_buf[4];

  /* [1] Probe SD for obj->kb_companion_path (KB421C.BIN). */
  ok = call_helper_with_offset_620((int)param_1, file_size_buf);
  if (ok == 0) {
    return 0;
  }

  /* [2] Allocate SDRAM staging pools, release old slots, notify. */
  allocate_large_memory_pools(param_1);
  release_two_object_slots_10468866(param_1);
  deactivate_object_with_wait(param_1, RAMFLASH_TARGET_COMPANION);
  set_flag_with_notify(obj->notify_obj);

  /* [3] Load image from SD into SDRAM. */
  ok = call_helper_with_flag_one_1046a298(param_1, _DAT_800042c0/*SDRAM*/);
  if (ok == 0) {
    select_and_send_mode_config(param_1, RAMFLASH_MODE_FACTORY);
  } else {
    /* [4] Fill model_id + running version, verify header markers. */
    fwupdater_fill_model_and_version((int)param_1);
    ok = fwupdate_check_markers_1046861c(param_1, FW_SECTION_COMPANION);
    if (ok == 0) {
      select_and_call_two_variants((int)param_1, RAMFLASH_MODE_FACTORY);
    } else {
      /* [5] FACTORY mode: NO version guard, NO LCD confirmation. */
      release_object_with_wait((int)param_1, RAMFLASH_MODE_FACTORY);
      clear_field_at_offset_0x240(param_1);
      wait_for_pointer_flag_clear_10468d2e(param_1);

      /* [6] Query companion MCU version via CPUCOM 'N'. */
      ok = poll_and_query_object_state(param_1);
      if (ok == 0) {
        write_two_config_blocks_10469cf0(param_1, RAMFLASH_MODE_FACTORY);
      } else {
        /* Write sequential data entries + exposure param blocks, flash companion. */
        write_sequential_data_entries(param_1, (uint)(ushort)obj->block_count,
                                      (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1), RAMFLASH_MODE_FACTORY);
        send_nowait_message_and_wait(param_1, (uint)(ushort)((short)obj->block_count + 4),
                                     (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1));
        wait_for_subobject_flag_clear_10468dce(param_1);
        ok = fwupdater_flash_companion_blocks(param_1, RAMFLASH_TARGET_COMPANION, RAMFLASH_MODE_FACTORY);
        if (ok != 0) {
          /* [7] Call cleanup subroutine, deinit sub-object, halt. */
          call_subroutine_on_struct_field(param_1);
          deinit_subobject_at_offset_0x240(param_1);
          __halt();
        }
      }
    }
  }

  /* Final cleanup and halt. */
  wait_and_release_subsystem(param_1);
  call_subroutine_on_struct_field(param_1);
  __halt();
}
