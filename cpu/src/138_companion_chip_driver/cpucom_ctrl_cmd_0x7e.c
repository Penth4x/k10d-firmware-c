/* @k10d cpucom_ctrl_cmd_0x7e @ 0x10461b02
 * name: verified (ROM-verified: CPUCOM control command 0x7e, 1B arg, RTOS evt 0x104000f)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Sends CPUCOM control command 0x7e to the companion chip with a 1-byte argument.
 *   Invokes virtual method slot 9 with boolean from arg3, configures command register,
 *   sends command byte, retrieves virtual method result, and transmits status word 0x104000f.
 *   Calls get_registered_reply_code twice (first discards, second returns).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

int cpucom_ctrl_cmd_0x7e(int *raw_self,void *arg2,int arg3)

{
  CpucomSvcChannel *self = (CpucomSvcChannel *)(void *)raw_self;
  bool bval2;
  void *tx_msg;
  int ret;
  
  bval2 = set_pointer_and_clear_flag(self->lock_obj, arg2);
  ret = 0;
  if (bval2) {
    cpucom_msg_set_byte((CpucomSvcChannel *)(void *)raw_self, 0, arg3 != 0, 0xff);
    tx_msg = self->tx_msg;
    cpucom_msg_set_cmd(tx_msg, DAT_105a71f4/*ROM*/);
    cpucom_resp_set_insize(tx_msg, (uint)DAT_105a71f5/*ROM*/);
    set_ptr_if_field_is_null(tx_msg, cpucom_get_tx_buf((CpucomSvcChannel *)(void *)raw_self));
    set_object_field_at_offset_0x14(tx_msg, arg2);
    write_word_at_offset_16(tx_msg, 0x104000f);
    get_registered_reply_code(raw_self, (uint32_t)tx_msg);
    ret = get_registered_reply_code(raw_self, (uint32_t)tx_msg);
    if (ret == 0) {
      delete_signal_semaphore(self->lock_obj);
    }
  }
  return ret;
}
