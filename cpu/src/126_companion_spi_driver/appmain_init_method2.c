/* @k10d appmain_init_method2 @ 0x10438ad8
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed initialize_object_with_virtual_call)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling three setup routines and invoking a virtual method on
 *   a singleton.
 * summary:
 *   The function calls invoke_virtual_slot_3_on_eight_objects,
 *   reset_sixteen_module_objects, and invoke_virtual_slot_two_on_two_objects_1043930a with
 *   param_1 and 0. It retrieves a singleton via fw_update_mgr_get_instance and invokes virtual slot
 *   3 (offset 0x1c) with argument 0. It also calls firmware_update_handler with a pointer
 *   from the singleton. The code performs mechanical initialization steps without revealing
 *   the specific subsystem.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_update_mgr.h"
#include "fw_updater.h"

uint32_t appmain_init_method2(cls_105a020c *param_1)

{
  int *piVar1;
  int iVar2;
  
  invoke_virtual_slot_3_on_eight_objects((uint32_t)(param_1),(uint32_t)(0));
  reset_sixteen_module_objects((uint32_t)(param_1),(uint32_t)(0));
  piVar1 = (int *)fw_update_mgr_get_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  iVar2 = (int)(uintptr_t)fw_update_mgr_get_instance();
  firmware_update_handler(*(FwUpdater **)(iVar2 + 4),__frv_reg_unset(5),__frv_reg_unset(6),(void *)__frv_reg_unset(7));
  invoke_virtual_slot_two_on_two_objects_1043930a((uint32_t)(param_1),(uint32_t)(0));
  return 1;
}
