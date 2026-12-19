/* @k10d process_event_with_lock_104b840a @ 0x104b840a
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, calls a handler with a 31-byte payload, and releases the lock.
 * summary:
 *   The function calls set_pointer_and_clear_flag to acquire a resource (likely a mutex or
 *   semaphore) associated with param_1+0x2c. If successful, it calls eventflag_clr_flg,
 *   then invokes send_two_byte_payload with a pointer from param_1+0x18, a 31-byte length,
 *   and param_2. If the handler returns non-zero, it calls twai_flg_obj. Finally, it calls
 *   delete_signal_semaphore to release the resource. The pattern suggests a protected
 *   operation on a data buffer or event.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_disp_channel.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int process_event_with_lock_104b840a(int param_1,uint8_t param_2)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = set_pointer_and_clear_flag((int *)(param_1 + 0x2c),(char *)(param_1 + 4));
  iVar2 = 0;
  if (bVar1) {
    eventflag_clr_flg((uint32_t *)(param_1 + 0x24),1);
    iVar2 = cpucom_disp_send_cmd_0x1f(*(CpucomDispChannel **)(param_1 + 0x18),(char *)(param_1 + 4),0x1f,param_2);
    if (iVar2 != 0) {
      twai_flg_obj((uint32_t *)(param_1 + 0x24),1,(void *)0x0,_DAT_105a2af0/*ROM*/);
    }
    delete_signal_semaphore((int *)(param_1 + 0x2c));
  }
  return iVar2;
}
