/* @k10d cpucom_ctrl_cmd_0x78_set_busy @ 0x10461706
 * name: verified (ROM-verified: CPUCOM control command 0x78, sets busy flag +0x50, RTOS evt 0x1040009)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Sends CPUCOM control command 0x78 to the companion chip. Sets busy flag +0x50,
 *   configures command register, sends command byte, retrieves virtual method result,
 *   and transmits status word 0x1040009. Stores reply code in field +0x14.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint8_t cpucom_ctrl_cmd_0x78_set_busy(int *param_1,void *param_2)

{
  bool bVar3;
  void *tx_msg;
  uint32_t ret;
  
  bVar3 = set_pointer_and_clear_flag(cpucom_get_lock_obj((int)param_1), param_2);
  if (bVar3) {
    tx_msg = cpucom_get_tx_msg((int)param_1);
    cpucom_msg_set_cmd(tx_msg, uRam105a71e8);
    cpucom_resp_set_insize(cpucom_get_reply_ctx((int)param_1), (uint)bRam105a71e9);
    set_ptr_if_field_is_null(tx_msg, cpucom_get_tx_buf((int)param_1));
    set_object_field_at_offset_0x14(tx_msg, param_2);
    write_word_at_offset_16(tx_msg, 0x1040009);
    ret = get_registered_reply_code(param_1, (uint32_t)tx_msg);
    *(char *)(param_1 + 0x14) = (char)ret;
    if (*(char *)(param_1 + 0x14) == '\0') {
      delete_signal_semaphore(cpucom_get_lock_obj((int)param_1));
    }
  }
  return *(uint8_t *)(param_1 + 0x14);
}
