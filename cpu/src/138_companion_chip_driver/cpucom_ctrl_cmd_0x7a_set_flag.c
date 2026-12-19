/* @k10d cpucom_ctrl_cmd_0x7a_set_flag @ 0x10461a5e
 * name: verified (ROM-verified: CPUCOM control command 0x7a, sets flag +0x51, RTOS evt 0x104000e)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Sends CPUCOM control command 0x7a to the companion chip and sets flag +0x51.
 *   Invokes virtual method slot 9 with boolean from param_3, configures command register,
 *   sends command byte, retrieves virtual method result, and transmits status word 0x104000e.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint32_t cpucom_ctrl_cmd_0x7a_set_flag(int *param_1,void *param_2,int param_3)

{
  void *pvVar1;
  uint32_t uVar2;
  void *pvVar3;
  
  cpucom_msg_set_byte((int)param_1,0,param_3 != 0,0xff);
  cpucom_msg_set_cmd((void*)(param_1[6]),DAT_105a71f2/*ROM*/);
  cpucom_resp_set_insize((void *)param_1[6],(uint)DAT_105a71f3/*ROM*/);
  pvVar3 = (void *)param_1[6];
  pvVar1 = cpucom_get_tx_buf((int)param_1);
  set_ptr_if_field_is_null(pvVar3,pvVar1);
  set_object_field_at_offset_0x14((void *)param_1[6],param_2);
  write_word_at_offset_16((void *)param_1[6],0x104000e);
  uVar2 = get_registered_reply_code(param_1,param_1[6]);
  return uVar2;
}
