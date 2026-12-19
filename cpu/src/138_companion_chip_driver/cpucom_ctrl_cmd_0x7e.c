/* @k10d cpucom_ctrl_cmd_0x7e @ 0x10461b02
 * name: verified (ROM-verified: CPUCOM control command 0x7e, 1B arg, RTOS evt 0x104000f)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Sends CPUCOM control command 0x7e to the companion chip with a 1-byte argument.
 *   Invokes virtual method slot 9 with boolean from param_3, configures command register,
 *   sends command byte, retrieves virtual method result, and transmits status word 0x104000f.
 *   Calls get_registered_reply_code twice (first discards, second returns).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

int cpucom_ctrl_cmd_0x7e(int *param_1,void *param_2,int param_3)

{
  bool bVar2;
  void *pvVar1;
  int iVar3;
  void *pvVar4;
  
  bVar2 = set_pointer_and_clear_flag(param_1 + 7,param_2);
  iVar3 = 0;
  if (bVar2) {
    cpucom_msg_set_byte((int)param_1,0,param_3 != 0,0xff);
    cpucom_msg_set_cmd((void*)(param_1[6]),DAT_105a71f4/*ROM*/);
    cpucom_resp_set_insize((void *)param_1[6],(uint)DAT_105a71f5/*ROM*/);
    pvVar4 = (void *)param_1[6];
    pvVar1 = cpucom_get_tx_buf((int)param_1);
    set_ptr_if_field_is_null(pvVar4,pvVar1);
    set_object_field_at_offset_0x14((void *)param_1[6],param_2);
    write_word_at_offset_16((void *)param_1[6],0x104000f);
    get_registered_reply_code(param_1,param_1[6]);
    iVar3 = get_registered_reply_code(param_1,param_1[6]);
    if (iVar3 == 0) {
      delete_signal_semaphore(param_1 + 7);
    }
  }
  return iVar3;
}
