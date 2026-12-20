/* @k10d init_object_with_status_flag @ 0x105368d4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling three setup helpers and storing a boolean status flag
 *   at offset 0x1b.
 * summary:
 *   This function is virtual method slot 3 of class cls_10621d20. It calls
 *   svc_screen_reset_repeat, svc_screen_enable_display, and clear_lens_update_flag to configure
 *   the object, then calls read_lens_firmware_and_show_info to evaluate a condition. The
 *   result is stored as a boolean at offset 0x1b in the object, and the function returns
 *   the object pointer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "svc_screen_base.h"

int init_object_with_status_flag(cls_10621d20 *param_1)

{
  int iVar1;
  
  svc_screen_reset_repeat((SvcScreenBase *)(uintptr_t)((int)param_1));
  svc_screen_enable_display((SvcScreenBase *)(uintptr_t)(param_1));
  clear_lens_update_flag(param_1);
  iVar1 = read_lens_firmware_and_show_info((void *)param_1);
  param_1->field_0x6c = iVar1 == 0;
  return (int)param_1;
}
