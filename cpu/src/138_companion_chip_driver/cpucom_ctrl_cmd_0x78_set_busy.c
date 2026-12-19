/* @k10d cpucom_ctrl_cmd_0x78_set_busy @ 0x10461864
 * name: verified (ROM-verified: CPUCOM control command 0x78, sets busy flag +0x50, RTOS evt 0x104000b)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Sends CPUCOM control command 0x78 to the companion chip and sets busy flag +0x50.
 *   Configures command register, sends command byte, retrieves virtual method result,
 *   and transmits status word 0x104000b. Stores reply code in flag +0x51.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint8_t cpucom_ctrl_cmd_0x78_set_busy(int *param_1,void *param_2)

{
  bool bVar3;
  void *pvVar1;
  uint32_t uVar2;
  void *pvVar4;
  
  bVar3 = set_pointer_and_clear_flag(param_1 + 7,param_2);
  if (bVar3) {
    cpucom_msg_set_cmd((void*)(param_1[6]),uRam105a71ec);
    cpucom_resp_set_insize((void *)param_1[6],(uint)bRam105a71ed);
    pvVar4 = (void *)param_1[6];
    pvVar1 = cpucom_get_tx_buf((int)param_1);
    set_ptr_if_field_is_null(pvVar4,pvVar1);
    set_object_field_at_offset_0x14((void *)param_1[6],param_2);
    write_word_at_offset_16((void *)param_1[6],0x104000b);
    uVar2 = get_registered_reply_code(param_1,param_1[6]);
    *(char *)((int)param_1 + 0x51) = (char)uVar2;
    if (*(char *)((int)param_1 + 0x51) == '\0') {
      delete_signal_semaphore(param_1 + 7);
    }
  }
  return *(uint8_t *)((int)param_1 + 0x51);
}
