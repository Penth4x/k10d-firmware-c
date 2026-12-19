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
  void *pvVar1;
  uint32_t uVar3;
  void *pvVar4;
  
  bVar2 = set_pointer_and_clear_flag(param_1 + 7,param_2);
  uVar3 = 0;
  if (bVar2) {
    cpucom_msg_set_cmd((void*)(param_1[6]),DAT_105a71ee/*ROM*/);
    cpucom_resp_set_insize((void *)param_1[6],(uint)DAT_105a71ef/*ROM*/);
    pvVar4 = (void *)param_1[6];
    pvVar1 = cpucom_get_tx_buf((int)param_1);
    set_ptr_if_field_is_null(pvVar4,pvVar1);
    set_object_field_at_offset_0x14((void *)param_1[6],param_2);
    write_word_at_offset_16((void *)param_1[6],0x104000c);
    uVar3 = get_registered_reply_code(param_1,param_1[6]);
    delete_signal_semaphore(param_1 + 7);
  }
  return uVar3;
}
