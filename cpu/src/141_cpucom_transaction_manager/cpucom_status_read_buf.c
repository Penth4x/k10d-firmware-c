/* @k10d cpucom_status_read_buf @ 0x10464472
 * name: verified (ROM-verified: CPUCOM Cmd 0x01 5B Status Poll, copies TX/RX buf from vtable[13] under lock)
 * unit: 141_cpucom_transaction_manager (CPUCOM Transaction Manager)
 * purpose:
 *   Copies the 5-byte CPUCOM Cmd 0x01 status buffer from vtable slot 13 (get_tx_buf)
 *   into the context under lock. ROM table 0x105a78c0 = {0x01, 0x05}, RTOS evt 0x01090001.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_status_read_buf(int *param_1,int param_2)

{
  uint uVar1;
  bool bVar3;
  int iVar2;
  
  bVar3 = set_pointer_and_clear_flag(param_1 + 7,param_1 + 1);
  if (bVar3) {
    iVar2 = (((vtbl_entry*)(*param_1))[13].fn)((int)((vtbl_entry*)(*param_1))[13].adj + (int)param_1);
    uVar1 = (uint)DAT_105a78c1/*ROM*/;
    while (uVar1 != 0) {
      uVar1 = uVar1 - 1;
      *(uint8_t *)(uVar1 + param_2) = *(uint8_t *)(uVar1 + iVar2);
    }
    delete_signal_semaphore(param_1 + 7);
  }
  return;
}
