/* ---------------------------------------------------------------------------
 * cpucom_status_ctx.c — CpucomStatusCtx class (vtable 0x105a78c0, 0x64 bytes, 6 methods)
 *
 * Methods (in ROM address order):
 *   cpucom_status_read_buf          @ 0x10464472
 *   cpucom_ctx_notify_listeners     @ 0x104645e4
 *   cpucom_ctx_mark_reply_done      @ 0x10464698
 *   cpucom_status_update_masked_byte @ 0x104646b0
 *   cpucom_status_write_buf         @ 0x104646f4
 *   cpucom_ctx_resubmit             @ 0x10465cc2
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_status_ctx.h"

/* @k10d cpucom_status_read_buf @ 0x10464472
 * name: verified (ROM-verified: CPUCOM Cmd 0x01 5B Status Poll, copies TX/RX buf from vtable[13] under lock)
 * unit: 141_cpucom_transaction_manager
 * @end */
void cpucom_status_read_buf(CpucomStatusCtx *self, int dst_buf)
{
  bool acquired;
  uint8_t *tx_buf;
  uint8_t *dst;
  uint j;

  acquired = set_pointer_and_clear_flag(self->lock_obj, self->reply_ctx);
  if (acquired) {
    tx_buf = (uint8_t *)cpucom_get_tx_buf(self);
    dst = (uint8_t *)dst_buf;
    for (j = 0; j < DAT_105a78c1/*ROM*/; j++) {
      dst[j] = tx_buf[j];
    }
    delete_signal_semaphore(self->lock_obj);
  }
}

/* @k10d cpucom_ctx_notify_listeners @ 0x104645e4
 * name: verified (ROM-verified: notifies listeners[ch][0..3] at +0x50 with evt 0x0c0001; resubmits if none active)
 * unit: 141_cpucom_transaction_manager
 * @end */
void cpucom_ctx_notify_listeners(CpucomStatusCtx *self, int ch_idx, uint32_t arg)
{
  bool any_active = false;
  int slot;

  for (slot = 0; slot < 4; slot++) {
    int *listener = self->listeners[ch_idx][slot];
    if (listener != NULL && listener_is_active(listener)) {
      listener_on_event(listener, 0x0c0001, arg);
      any_active = true;
    }
  }
  if (!any_active) {
    cpucom_ctx_resubmit(self, self->reply_ctx);
  }
}

/* @k10d cpucom_ctx_mark_reply_done @ 0x10464698
 * name: verified (ROM-verified: signals eventflag +0x34 bit 2)
 * unit: 141_cpucom_transaction_manager
 * @end */
uint32_t cpucom_ctx_mark_reply_done(CpucomStatusCtx *self)
{
  set_flg_obj(self->event_flg, 0x2);
  return 0;
}

/* @k10d cpucom_status_update_masked_byte @ 0x104646b0
 * name: verified (ROM-verified: CPUCOM Cmd 0x01, masked byte write to buf at +0x10, sets dirty +0x60 = 1)
 * unit: 141_cpucom_transaction_manager
 * @end */
void cpucom_status_update_masked_byte(CpucomStatusCtx *self, int offset, byte val, byte mask)
{
  uint8_t *buf_ptr;

  free_cpucom_context(self);
  buf_ptr = self->buf_ptr;
  if (buf_ptr != NULL) {
    buf_ptr[offset] = (buf_ptr[offset] & (byte)(mask ^ 0xff)) | (val & mask);
    self->dirty_flag = 1;
  }
  free_cpucom_context_ref(self);
}

/* @k10d cpucom_status_write_buf @ 0x104646f4
 * name: verified (ROM-verified: CPUCOM Cmd 0x01, bulk byte copy into buf at +0x10, sets dirty +0x60 = 1)
 * unit: 141_cpucom_transaction_manager
 * @end */
void cpucom_status_write_buf(CpucomStatusCtx *self, int src_buf, int len)
{
  uint8_t *buf_ptr;
  const uint8_t *src;
  uint j;

  free_cpucom_context(self);
  buf_ptr = self->buf_ptr;
  if (buf_ptr != NULL) {
    src = (const uint8_t *)src_buf;
    for (j = 0; j < (uint)len; j++) {
      buf_ptr[j] = src[j];
    }
    self->dirty_flag = 1;
  }
  free_cpucom_context_ref(self);
}

/* @k10d cpucom_ctx_resubmit @ 0x10465cc2
 * name: verified (ROM-verified: cls_105a78c0, locks +0x1c, copies 5B shadow +0x48, posts 0x1090001)
 * unit: 141_cpucom_transaction_manager
 * @end */
int cpucom_ctx_resubmit(CpucomStatusCtx *self, void *reply_ctx)
{
  bool acquired;
  void *tx_msg;
  uint8_t *tx_buf;
  int ret = 0;
  uint j;

  acquired = set_pointer_and_clear_flag(self->lock_obj, reply_ctx);
  if (acquired) {
    tx_msg = self->tx_msg;
    cpucom_msg_set_cmd(tx_msg, DAT_105a78c0/*ROM*/);
    cpucom_resp_set_insize(tx_msg, (uint)DAT_105a78c1/*ROM*/);
    tx_buf = (uint8_t *)cpucom_get_tx_buf(self);
    if (tx_buf != NULL) {
      free_cpucom_context(self);
      for (j = 0; j < DAT_105a78c1/*ROM*/; j++) {
        self->shadow_buf[j] = tx_buf[j];
      }
      self->dirty_flag = 0;
      free_cpucom_context_ref(self);
    }
    set_ptr_if_field_is_null(tx_msg, self->shadow_buf);
    set_object_field_at_offset_0x14(tx_msg, reply_ctx);
    write_word_at_offset_16(tx_msg, 0x1090001);
    ret = get_registered_reply_code((int *)(void *)self, (uint32_t)tx_msg);
    if (ret == 0) {
      self->dirty_flag = 1;
    }
    delete_signal_semaphore(self->lock_obj);
  }
  return ret;
}
