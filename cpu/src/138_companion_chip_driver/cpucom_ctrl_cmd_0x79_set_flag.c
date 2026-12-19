/* @k10d cpucom_ctrl_cmd_0x79_set_flag @ 0x104617b8
 * name: verified (ROM-verified: CPUCOM control command 0x79, sets flag +0x51, RTOS evt 0x104000a)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Sends CPUCOM control command 0x79 to the companion chip. Sets flag +0x51,
 *   configures command register, sends command byte, retrieves virtual method result,
 *   and transmits status word 0x104000a. Stores reply code in flag +0x51.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint8_t cpucom_ctrl_cmd_0x79_set_flag(int *raw_self,void *arg2)

{
  CpucomSvcChannel *self = (CpucomSvcChannel *)(void *)raw_self;
  bool bval3;
  void *tx_msg;
  uint32_t ret;
  
  bval3 = set_pointer_and_clear_flag(self->lock_obj, arg2);
  if (bval3) {
    tx_msg = self->tx_msg;
    cpucom_msg_set_cmd(tx_msg, uRam105a71ea);
    cpucom_resp_set_insize(tx_msg, (uint)bRam105a71eb);
    set_ptr_if_field_is_null(tx_msg, cpucom_get_tx_buf((CpucomSvcChannel *)(void *)raw_self));
    set_object_field_at_offset_0x14(tx_msg, arg2);
    write_word_at_offset_16(tx_msg, 0x104000a);
    ret = get_registered_reply_code(raw_self, (uint32_t)tx_msg);
    self->flag = ret;
    if (self->flag == '\0') {
      delete_signal_semaphore(self->lock_obj);
    }
  }
  return self->flag;
}
