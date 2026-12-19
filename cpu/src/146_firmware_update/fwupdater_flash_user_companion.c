/* @k10d fwupdater_flash_user_companion @ 0x104682dc
 * name: verified (structural evidence: user-mode flash of companion MCU only, halts on success)
 * unit: 146_firmware_update
 * purpose:
 *   Executes the user-mode firmware update sequence for the companion MCU only:
 *   [1] Probe SD for C:\FWDC162C.BIN (companion image); return 0 if absent.
 *   [2] Allocate SDRAM staging pools, release old slots, notify obj->notify_obj.
 *   [3] Load image from SD into SDRAM (_DAT_800042c0).
 *   [4] Fill model_id + running version, verify header markers (slot 1).
 *   [5] USER mode: enforce 32-bit version downgrade guard (fwupdate_check_version_104686f2)
 *       + LCD YES/NO confirmation (poll_object_state_until_change). FACTORY mode skips both.
 *   [6] Query companion MCU version via CPUCOM 'N' (poll_and_query_object_state),
 *       flash companion blocks (up to DAT_10547394=3 retries).
 *   [7] Call cleanup subroutine, deinit sub-object, __halt().
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_updater.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t fwupdater_flash_user_companion(void *raw_self)
{
  FwUpdater *obj = (FwUpdater *)raw_self;
  uint found;
  int ok;
  uint8_t file_size_buf[4];

  /* [1] Probe SD for C:\FWDC162C.BIN (companion image). */
  found = call_helper_with_string_arg_1046a482(raw_self, file_size_buf);
  if (found == 0) {
    return 0;
  }

  /* [2] Allocate SDRAM staging pools, release old slots, notify. */
  allocate_large_memory_pools(raw_self);
  release_two_object_slots_10468866(raw_self);
  deactivate_object_with_wait(raw_self, RAMFLASH_TARGET_COMPANION);
  set_flag_with_notify(obj->notify_obj);

  /* [3] Load image from SD into SDRAM. */
  ok = call_helper_with_four(raw_self, _DAT_800042c0/*SDRAM*/);
  if (ok == 0) {
    select_and_send_mode_config(raw_self, RAMFLASH_MODE_USER);
  } else {
    /* [4] Fill model_id + running version, verify header markers. */
    fwupdater_fill_model_and_version((int)raw_self);
    ok = fwupdate_check_markers_1046861c(raw_self, FW_SECTION_COMPANION);
    if (ok == 0) {
      select_and_call_two_variants((int)raw_self, RAMFLASH_MODE_USER);
    } else {
      /* [5] USER mode: enforce version downgrade guard + LCD YES/NO confirmation. */
      ok = fwupdate_check_version_104686f2((int)raw_self, FW_SECTION_COMPANION);
      if (ok == 0) {
        write_three_entries_if_flag_not_one(raw_self, RAMFLASH_MODE_USER);
      } else {
        /* Release old object and prepare for flash. */
        release_object_with_wait((int)raw_self, RAMFLASH_MODE_USER);
        clear_field_at_offset_0x240(raw_self);
        wait_for_pointer_flag_clear_10468d2e(raw_self);

        /* [6] Query companion MCU version via CPUCOM 'N'. */
        ok = poll_and_query_object_state(raw_self);
        if (ok == 0) {
          write_two_config_blocks_10469cf0(raw_self, RAMFLASH_MODE_USER);
        } else {
          /* LCD YES/NO confirmation + flash companion blocks. */
          ok = poll_object_state_until_change(raw_self, RAMFLASH_TARGET_COMPANION);
          if (ok != 0) {
            wait_for_subobject_flag_clear_10468dce(raw_self);
            ok = fwupdater_flash_companion_blocks(raw_self, RAMFLASH_TARGET_COMPANION, RAMFLASH_MODE_USER);
            if (ok != 0) {
              /* [7] Call cleanup subroutine, deinit sub-object, halt. */
              call_subroutine_on_struct_field(raw_self);
              deinit_subobject_at_offset_0x240(raw_self);
              __halt();
            }
          }
        }
      }
    }
  }

  /* Final cleanup and halt. */
  wait_and_release_subsystem(raw_self);
  call_subroutine_on_struct_field(raw_self);
  __halt();
}
