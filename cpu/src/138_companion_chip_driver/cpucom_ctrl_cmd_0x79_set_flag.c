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

uint8_t cpucom_ctrl_cmd_0x79_set_flag(int *param_1,void *param_2)

{
  bool bVar3;
  void *tx_msg;
  uint32_t ret;
  
  bVar3 = set_pointer_and_clear_flag(cpucom_get_lock_obj((int)param_1), param_2);
  if (bVar3) {
    tx_msg = cpucom_get_tx_msg((int)param_1);
    cpucom_msg_set_cmd(tx_msg, uRam105a71ea);
    cpucom_resp_set_insize(cpucom_get_reply_ctx((int)param_1), (uint)bRam105a71eb);
    set_ptr_if_field_is_null(tx_msg, cpucom_get_tx_buf((int)param_1));
    set_object_field_at_offset_0x14(tx_msg, param_2);
    write_word_at_offset_16(tx_msg, 0x104000a);
    ret = get_registered_reply_code(param_1, (uint32_t)tx_msg);
    cpucom_set_flag((int)param_1, (uint8_t)ret);
    if (cpucom_get_flag((int)param_1) == '\0') {
      delete_signal_semaphore(cpucom_get_lock_obj((int)param_1));
    }
  }
  return cpucom_get_flag((int)param_1);
}
