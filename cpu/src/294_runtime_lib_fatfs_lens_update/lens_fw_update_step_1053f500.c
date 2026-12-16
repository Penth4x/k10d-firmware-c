/* @k10d lens_fw_update_step_1053f500 @ 0x1053f500
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 62 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after init_context_and_dispatch_callback 0x1053f480)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int lens_fw_update_step_1053f500(void *param_1)

{
  int iVar1;
  uintptr_t sp;
  int iStack_10;
  
  if (param_1 == 0) {
    iVar1 = -0x16;
  }
  else {
    iVar1 = allocate_lens_update_slot(&iStack_10);
    if (iVar1 == 0) {
      copy_null_terminated_string(param_1,(void *)(*(int *)(iStack_10 + 8) + 1));
      iVar1 = 0;
    }
  }
  return iVar1;
}
