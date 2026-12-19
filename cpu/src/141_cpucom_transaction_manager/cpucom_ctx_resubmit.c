/* @k10d cpucom_ctx_resubmit @ 0x10465cc2
 * name: verified (ROM-verified: cls_105a78c0, locks +0x1c, copies 5B shadow +0x48, posts 0x1090001)
 * unit: 141_cpucom_transaction_manager (CPUCOM Transaction Manager)
 * purpose:
 *   Resubmits the periodic CPUCOM Cmd 0x01 status poll (ROM 0x105a78c0 = 0x01, 0x105a78c1 = 0x05).
 *   Copies 5-byte response to shadow buffer (+0x48), posts event 0x1090001, sets dirty flag (+0x60).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

int cpucom_ctx_resubmit(int *raw_self, void *reply_ctx)

{
  CpucomStatusCtx *self = (CpucomStatusCtx *)(void *)raw_self;
  bool acquired;
  void *tx_msg;
  uint8_t *tx_buf;
  int ret = 0;
  uint j;

  acquired = set_pointer_and_clear_flag(self->lock_obj, reply_ctx);
  if (acquired) {
    tx_msg = self->tx_msg;
    cpucom_msg_set_cmd(tx_msg, DAT_105a78c0/*ROM*/);
    /* NOTE: cpucom_resp_set_insize takes tx_msg (NOT reply_ctx!) */
    cpucom_resp_set_insize(tx_msg, (uint)DAT_105a78c1/*ROM*/);
    tx_buf = (uint8_t *)cpucom_get_tx_buf(self);
    if (tx_buf != 0) {
      free_cpucom_context(raw_self);
      /* Copy 5-byte response into shadow buffer at +0x48..+0x4c */
      for (j = 0; j < DAT_105a78c1/*ROM*/; j++) {
        self->shadow_buf[j] = tx_buf[j];
      }
      self->dirty_flag = 0;
      free_cpucom_context_ref(raw_self);
    }
    set_ptr_if_field_is_null(tx_msg, self->shadow_buf);
    set_object_field_at_offset_0x14(tx_msg, reply_ctx);
    write_word_at_offset_16(tx_msg, 0x1090001);
    ret = get_registered_reply_code(raw_self, (uint32_t)tx_msg);
    if (ret == 0) {
      self->dirty_flag = 1;
    }
    delete_signal_semaphore(self->lock_obj);
  }
  return ret;
}
