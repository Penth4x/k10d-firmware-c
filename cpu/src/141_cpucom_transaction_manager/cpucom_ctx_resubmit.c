/* @k10d cpucom_ctx_resubmit @ 0x104644c8
 * name: verified (ROM-verified: re-submits Cmd 0x01 5B status poll, copies into +0x48..+0x4c, clears dirty flag +0x60)
 * unit: 141_cpucom_transaction_manager (CPUCOM Transaction Manager)
 * purpose:
 *   Re-submits the CPUCOM Cmd 0x01 5-byte status poll. Copies the 5-byte response into
 *   the shadow buffer at +0x48..+0x4c, clears dirty flag +0x60. ROM table 0x105a78c0 = {0x01, 0x05}, RTOS evt 0x01090001.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

int cpucom_ctx_resubmit(int *param_1,void *param_2)

{
  bool bVar2;
  void *tx_msg;
  uint8_t *tx_buf;
  uint8_t *shadow;
  int ret = 0;
  uint j;
  
  bVar2 = set_pointer_and_clear_flag(cpucom_get_lock_obj((int)param_1), param_2);
  if (bVar2) {
    tx_msg = cpucom_get_tx_msg((int)param_1);
    cpucom_msg_set_cmd(tx_msg, DAT_105a78c0/*ROM*/);
    /* NOTE: cpucom_resp_set_insize takes tx_msg (NOT reply_ctx!) */
    cpucom_resp_set_insize(tx_msg, (uint)DAT_105a78c1/*ROM*/);
    tx_buf = (uint8_t *)cpucom_get_tx_buf((int)param_1);
    if (tx_buf != 0) {
      free_cpucom_context(param_1);
      shadow = (uint8_t *)cpucom_status_get_shadow_buf((int)param_1);
      /* Copy 5-byte response into shadow buffer at +0x48..+0x4c */
      for (j = 0; j < DAT_105a78c1/*ROM*/; j++) {
        shadow[j] = tx_buf[j];
      }
      cpucom_status_set_dirty((int)param_1, 0);
      free_cpucom_context_ref(param_1);
    }
    set_ptr_if_field_is_null(tx_msg, cpucom_status_get_shadow_buf((int)param_1));
    set_object_field_at_offset_0x14(tx_msg, param_2);
    write_word_at_offset_16(tx_msg, 0x1090001);
    ret = get_registered_reply_code(param_1, (uint32_t)tx_msg);
    if (ret == 0) {
      cpucom_status_set_dirty((int)param_1, 1);
    }
    delete_signal_semaphore(cpucom_get_lock_obj((int)param_1));
  }
  return ret;
}

