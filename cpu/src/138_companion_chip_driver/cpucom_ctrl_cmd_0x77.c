/* @k10d cpucom_ctrl_cmd_0x77 @ 0x10461662
 * name: verified (ROM-verified: CPUCOM control command 0x77, RTOS evt 0x1040008)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Sends CPUCOM control command 0x77 to the companion chip. Configures command register,
 *   sends command byte, retrieves virtual method result, and transmits status word 0x1040008.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint32_t cpucom_ctrl_cmd_0x77(int *raw_self,void *arg2)

{
  CpucomSvcChannel *self = (CpucomSvcChannel *)(void *)raw_self;
  bool bval2;
  void *tx_msg;
  uint32_t ret;
  
  bval2 = set_pointer_and_clear_flag(self->lock_obj, arg2);
  ret = 0;
  if (bval2) {
    tx_msg = self->tx_msg;
    cpucom_msg_set_cmd(tx_msg, DAT_105a71e6/*ROM*/);
    cpucom_resp_set_insize(tx_msg, (uint)DAT_105a71e7/*ROM*/);
    set_ptr_if_field_is_null(tx_msg, cpucom_get_tx_buf((CpucomSvcChannel *)(void *)raw_self));
    set_object_field_at_offset_0x14(tx_msg, arg2);
    write_word_at_offset_16(tx_msg, 0x1040008);
    ret = get_registered_reply_code(raw_self, (uint32_t)tx_msg);
    delete_signal_semaphore(self->lock_obj);
  }
  return ret;
}
