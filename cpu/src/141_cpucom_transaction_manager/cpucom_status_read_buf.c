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
#include "cpucom_channel.h"

void cpucom_status_read_buf(int *param_1,int param_2)

{
  bool bVar3;
  uint8_t *tx_buf;
  uint8_t *dst;
  uint j;
  
  bVar3 = set_pointer_and_clear_flag(cpucom_get_lock_obj((int)param_1), cpucom_get_reply_ctx((int)param_1));
  if (bVar3) {
    tx_buf = (uint8_t *)cpucom_get_tx_buf((int)param_1);
    dst = (uint8_t *)param_2;
    /* Copy 5-byte status buffer from TX buf to destination */
    for (j = 0; j < DAT_105a78c1/*ROM*/; j++) {
      dst[j] = tx_buf[j];
    }
    delete_signal_semaphore(cpucom_get_lock_obj((int)param_1));
  }
}

