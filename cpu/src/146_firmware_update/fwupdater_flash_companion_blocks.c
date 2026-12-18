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
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_updater.h"

uint32_t fwupdater_flash_companion_blocks(void *param_1, int param_2, int param_3)
{
  int attempt;
  bool ok;
  void *result;

  result = (void *)0x0;
  if (0 < DAT_10547394/*ROM*/) {
    do {
      /* [2] Dispatch mode config sequence. */
      dispatch_mode_config_sequence(param_1, result, param_2, param_3);
      if (0 < (int)result) {
        call_subroutine_on_struct_field(param_1);
        reset_two_subobjects(param_1, param_3);
        clear_field_at_offset_0x240(param_1);
      }
      conditionally_call_helper_with_id(param_1, param_3);

      /* [3] Write 32 blocks. */
      attempt = loop_write_32_blocks(param_1, param_3);
      if (attempt == 0) {
        send_two_config_packets_10469dca(param_1, param_3);
        return 0;
      }
      call_helper_when_flag_is_one(param_1, param_3);
      wait_for_pointer_flag_clear_1046908e(param_1);

      /* [4] Copy buffer block. */
      ok = wait_and_copy_buffer_block(param_1);
      if (!ok) {
        send_two_config_commands(param_1, param_3);
        return 0;
      }

      /* [5] Compare two SRAM blocks. */
      attempt = compare_two_sram_blocks();
      if (attempt != 0) {
        drain_queue_at_offset_0x244((int)param_1);
        send_sequential_command_blocks(param_1, param_2, param_3);
        return 1;
      }

      /* [6] Mismatch — increment counter and retry. */
      select_and_call_param_based_on_flag(param_1, param_3);
      result = (void *)((int)result + 1);
    } while ((int)result < DAT_10547394/*ROM*/);
  }
  return 0;
}
