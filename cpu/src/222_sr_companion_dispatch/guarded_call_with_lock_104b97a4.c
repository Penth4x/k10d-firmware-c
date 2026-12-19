/* @k10d guarded_call_with_lock_104b97a4 @ 0x104b97a4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, calls a helper with object fields, and releases the lock, returning
 *   the helper's result.
 * summary:
 *   The function calls set_pointer_and_clear_flag with pointers to offsets 0x2c and 4 of
 *   param_1. If the result is true, it calls eventflag_clr_flg, then invokes
 *   send_two_byte_payload with a pointer from offset 0x18, offset 4, constant 0x38, and
 *   param_2. If send_two_byte_payload returns non-zero, it calls twai_flg_obj. Finally, it
 *   calls delete_signal_semaphore and returns the result of send_two_byte_payload. The
 *   pattern suggests a critical section or guarded operation.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_disp_channel.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int guarded_call_with_lock_104b97a4(int param_1,uint8_t param_2)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = set_pointer_and_clear_flag((int *)(param_1 + 0x2c),(char *)(param_1 + 4));
  iVar2 = 0;
  if (bVar1) {
    eventflag_clr_flg((uint32_t *)(param_1 + 0x24),1);
    iVar2 = cpucom_disp_send_cmd_0x1f(*(CpucomDispChannel **)(param_1 + 0x18),(char *)(param_1 + 4),0x38,param_2);
    if (iVar2 != 0) {
      twai_flg_obj((uint32_t *)(param_1 + 0x24),1,(void *)0x0,_DAT_105a2af0/*ROM*/);
    }
    delete_signal_semaphore((int *)(param_1 + 0x2c));
  }
  return iVar2;
}
