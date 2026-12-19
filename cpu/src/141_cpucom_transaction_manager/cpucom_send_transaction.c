/* @k10d cpucom_send_transaction @ 0x1046494a
 * name: verified (ROM-verified: table-driven sender for idx 0..3 -> 0x05/0x1f/0x06/0x2f)
 * unit: 141_cpucom_transaction_manager (CPUCOM Transaction Manager)
 * purpose:
 *   Table-driven CPUCOM transaction sender for cls_105a7a9c. arg3 is the index into
 *   ROM table 0x105a7a3c = {0x05,0x3d}, {0x1f,0x02}, {0x06,0x09}, {0x2f,0xff}.
 *   If len == 0xff (idx 3), reads variable length from 0x105a7a48 and copies payload.
 *   Otherwise uses vtable slot 10 (set_bytes) with fixed length. RTOS evt 0x010a0001.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint32_t cpucom_send_transaction(int *raw_self,int arg2,int arg3,void *arg4,uint arg5)

{
  CpucomSvcChannel *self = (CpucomSvcChannel *)(void *)raw_self;
  bool bval3;
  void *tx_msg;
  uint32_t ret = 0;
  uint len;
  uint var_len;
  uint8_t *tx_buf;
  const uint8_t *src;
  uint j;
  
  bval3 = set_pointer_and_clear_flag(self->lock_obj, (void *)arg2);
  if (bval3) {
    tx_msg = self->tx_msg;
    cpucom_msg_set_cmd(tx_msg, *(uint8_t *)(arg3 * 2 + 0x105a7a3c/*ROM*/));
    len = (uint)(byte)DAT_105a7a3d[arg3 * 2];
    if (len == 0xff) {
      /* Variable-length sub-command (idx 3, cmd 0x2f): read len from 0x105a7a48 */
      var_len = *(uint *)(DAT_105a7a48/*ROM*/ + arg5 * 4) & 0xff;
      len = var_len + 1;
      cpucom_msg_set_byte((CpucomSvcChannel *)(void *)raw_self, 0, arg5 & 0xff, 0xff);
      /* Copy payload into TX buffer */
      tx_buf = (uint8_t *)cpucom_get_tx_buf((CpucomSvcChannel *)(void *)raw_self);
      src = (const uint8_t *)arg4;
      for (j = 0; j < var_len; j++) {
        tx_buf[j + 1] = src[j];
      }
    } else {
      /* Fixed-length command: use vtable slot 10 (set_bytes) */
      cpucom_msg_set_bytes((CpucomSvcChannel *)(void *)raw_self, arg4, len);
    }
    /* NOTE: cpucom_resp_set_insize takes tx_msg (NOT reply_ctx!) */
    cpucom_resp_set_insize(tx_msg, len);
    set_ptr_if_field_is_null(tx_msg, cpucom_get_tx_buf((CpucomSvcChannel *)(void *)raw_self));
    set_object_field_at_offset_0x14(tx_msg, (void *)arg2);
    write_word_at_offset_16(tx_msg, 0x10a0001);
    ret = get_registered_reply_code(raw_self, (uint32_t)tx_msg);
    delete_signal_semaphore(self->lock_obj);
  }
  return ret;
}

