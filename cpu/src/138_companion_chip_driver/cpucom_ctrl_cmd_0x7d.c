/* @k10d cpucom_ctrl_cmd_0x7d @ 0x10461a5e
 * name: verified (ROM-verified: CPUCOM control command 0x7d, 1B arg, RTOS evt 0x104000e)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Sends CPUCOM control command 0x7d to the companion chip with a 1-byte argument.
 *   Invokes virtual method slot 9 with boolean from arg3, configures command register,
 *   sends command byte, retrieves virtual method result, and transmits status word 0x104000e.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint32_t cpucom_ctrl_cmd_0x7d(int *raw_self,void *arg2,int arg3)

{
  CpucomSvcChannel *self = (CpucomSvcChannel *)(void *)raw_self;
  void *tx_msg;
  uint32_t ret;
  
  cpucom_msg_set_byte((CpucomSvcChannel *)(void *)raw_self, 0, arg3 != 0, 0xff);
  tx_msg = self->tx_msg;
  cpucom_msg_set_cmd(tx_msg, DAT_105a71f2/*ROM*/);
  cpucom_resp_set_insize(tx_msg, (uint)DAT_105a71f3/*ROM*/);
  set_ptr_if_field_is_null(tx_msg, cpucom_get_tx_buf((CpucomSvcChannel *)(void *)raw_self));
  set_object_field_at_offset_0x14(tx_msg, arg2);
  write_word_at_offset_16(tx_msg, 0x104000e);
  ret = get_registered_reply_code(raw_self, (uint32_t)tx_msg);
  return ret;
}
