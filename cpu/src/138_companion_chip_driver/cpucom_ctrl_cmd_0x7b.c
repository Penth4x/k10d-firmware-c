/* @k10d cpucom_ctrl_cmd_0x7b @ 0x10461916
 * name: verified (ROM-verified: CPUCOM control command 0x7b, RTOS evt 0x104000c)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Sends CPUCOM control command 0x7b to the companion chip. Configures command register,
 *   sends command byte, retrieves virtual method result, and transmits status word 0x104000c.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint32_t cpucom_ctrl_cmd_0x7b(int *param_1,void *param_2)

{
  bool bVar2;
  void *tx_msg;
  uint32_t ret;
  
  bVar2 = set_pointer_and_clear_flag(cpucom_get_lock_obj((int)param_1), param_2);
  ret = 0;
  if (bVar2) {
    tx_msg = cpucom_get_tx_msg((int)param_1);
    cpucom_msg_set_cmd(tx_msg, DAT_105a71ee/*ROM*/);
    cpucom_resp_set_insize(cpucom_get_reply_ctx((int)param_1), (uint)DAT_105a71ef/*ROM*/);
    set_ptr_if_field_is_null(tx_msg, cpucom_get_tx_buf((int)param_1));
    set_object_field_at_offset_0x14(tx_msg, param_2);
    write_word_at_offset_16(tx_msg, 0x104000c);
    ret = get_registered_reply_code(param_1, (uint32_t)tx_msg);
    delete_signal_semaphore(cpucom_get_lock_obj((int)param_1));
  }
  return ret;
}
