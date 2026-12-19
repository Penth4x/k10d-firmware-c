/* @k10d fwupdater_flash_factory_main @ 0x10467e18
 * name: verified (structural evidence: factory-mode flash of main CPU only, halts on success)
 * unit: 146_firmware_update
 * purpose:
 *   Executes the factory-mode firmware update sequence for the main CPU only:
 *   [1] Probe SD for obj->kb_main_path (KB421.BIN); return 0 if absent.
 *   [2] Allocate SDRAM staging pools, release old slots, notify obj->notify_obj.
 *   [3] Load image from SD into SDRAM (_DAT_800042c0).
 *   [4] Fill model_id + running version, verify header markers (slot 0).
 *   [5] FACTORY mode: NO version guard, NO LCD confirmation — flash unconditionally.
 *   [6] Process state transition, poll sub-object, write exposure param blocks,
 *       copy SRAM NOR flasher + rodata, jump to ramflash_8000067e(RAMFLASH_TARGET_MAIN, RAMFLASH_MODE_FACTORY), __halt().
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_updater.h"
#include "ram_flasher.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t fwupdater_flash_factory_main(void *raw_self)
{
  FwUpdater *obj = (FwUpdater *)raw_self;
  int ok;
  uint8_t file_size_buf[4];

  /* [1] Probe SD for obj->kb_main_path (KB421.BIN). */
  ok = call_helper_with_offset_arg_1046a26c((int)raw_self, file_size_buf);
  if (ok != 0) {
    /* [2] Allocate SDRAM staging pools, release old slots, notify. */
    allocate_large_memory_pools(raw_self);
    release_two_object_slots_10468866(raw_self);
    deactivate_object_with_wait_loop(raw_self, RAMFLASH_TARGET_MAIN);
    set_flag_with_notify(obj->notify_obj);

    /* [3] Load image from SD into SDRAM. */
    ok = call_helper_with_zero_arg_1046a260(raw_self, _DAT_800042c0/*SDRAM*/);
    if (ok == 0) {
      select_and_send_mode_config(raw_self, RAMFLASH_MODE_FACTORY);
    } else {
      /* [4] Fill model_id + running version, verify header markers. */
      fwupdater_fill_model_and_version((int)raw_self);
      ok = fwupdate_check_markers_1046861c(raw_self, FW_SECTION_MAIN);
      if (ok == 0) {
        select_and_call_two_variants((int)raw_self, RAMFLASH_MODE_FACTORY);
      } else {
        /* [5] FACTORY mode: NO version guard, NO LCD confirmation. */
        process_object_state_transition_10468c92((int)raw_self, RAMFLASH_MODE_FACTORY);
        poll_subobject_until_idle_10468d6c(raw_self);

        /* [6] Write exposure param blocks, copy SRAM NOR flasher + rodata, jump to ramflash. */
        write_exposure_param_blocks(raw_self, (uint)(ushort)obj->block_count,
                                    (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1), RAMFLASH_MODE_FACTORY);
        send_nowait_message_and_wait(raw_self, (uint)(ushort)((short)obj->block_count + 4),
                                     (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1));
        poll_subobject_until_idle_10468e0c(raw_self);
        process_object_with_wait_loop(raw_self);
        copy_564_bytes_to_sram();
        copy_rodata_to_sram_10008114();
        ramflash_8000067e(RAMFLASH_TARGET_MAIN, RAMFLASH_MODE_FACTORY);
      }
    }

    /* Final cleanup and halt. */
    wait_and_release_subsystem(raw_self);
    __halt();
  }
  return 0;
}
