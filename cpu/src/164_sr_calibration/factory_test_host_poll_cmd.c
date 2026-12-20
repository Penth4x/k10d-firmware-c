/* @k10d factory_test_host_poll_cmd @ 0x1047152e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 164_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Polls a value from a helper until it stabilizes, then stores it at offset 0x44 of the
 *   object.
 * summary:
 *   The function repeatedly calls build_status_bitmask(param_1) until the returned value
 *   differs from the current value at param_1+0x44. It then calls
 *   check_kernel_call_success_10459fea(10), re-reads the value, and calls
 *   factory_test_host_is_valid_cmd(param_1, value) until the value remains stable and
 *   factory_test_host_is_valid_cmd returns non-zero. Finally, it writes the stable value to
 *   param_1+0x44 and returns it. The specific subsystem is not identifiable from the
 *   provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint factory_test_host_poll_cmd(int param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  do {
    do {
      uVar1 = build_status_bitmask(param_1);
    } while (*(byte *)(param_1 + 0x44) == uVar1);
    check_kernel_call_success_10459fea(0xa);
    uVar2 = build_status_bitmask(param_1);
  } while ((uVar1 != uVar2) || (iVar3 = factory_test_host_is_valid_cmd(param_1,uVar1), iVar3 == 0));
  *(char *)(param_1 + 0x44) = (char)uVar1;
  return uVar1;
}
