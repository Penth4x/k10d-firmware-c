/* @k10d cpucom_disp_notify_listeners @ 0x10464884
 * name: verified (ROM-verified: cls_105a7a9c, 4 slots at +0x48, vtable[2], param_2 < 1)
 * unit: 141_cpucom_transaction_manager (CPUCOM Transaction Manager)
 * purpose:
 *   Notifies active listeners in the 4-slot array at offset +0x48 of cls_105a7a9c.
 *   Invokes vtable slot 2 on each non-null listener. param_2 must be < 1 (single channel).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_disp_notify_listeners(int param_1,int param_2)

{
  int *piVar1;
  
  if (param_2 < 1) {
    param_2 = param_2 * 0x10;
    param_1 = param_1 + 0x48;
    piVar1 = *(int **)(param_1 + param_2);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1);
    }
    piVar1 = *(int **)(param_1 + param_2 + 4);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1);
    }
    piVar1 = *(int **)(param_1 + param_2 + 8);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1);
    }
    piVar1 = *(int **)(param_1 + param_2 + 0xc);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1);
    }
  }
  return;
}
