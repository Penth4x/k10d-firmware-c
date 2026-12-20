/* @k10d svc_menu_mgr_diag_stack @ 0x104865e6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a reset or initialization routine on five singleton module objects and one
 *   parameter-derived object.
 * summary:
 *   The function retrieves pointers to five specific module singletons (including the
 *   MODSET parser) and calls kernel_diag_taskstack on each at offset 0x4c. It also calls
 *   the same routine on an object pointer stored at param_1 + 4, but at offset 0x1c. This
 *   pattern suggests a bulk reset or state-clearing operation across several subsystem
 *   managers.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "si_all_on_screen.h"
#include "lens_com_check_screen.h"
#include "modset_parser.h"

void svc_menu_mgr_diag_stack(cls_105b2d48 *param_1)

{
  int iVar1;
  
  iVar1 = (int)(uintptr_t)modset_parser_singleton();
  kernel_diag_taskstack((cls_105a2c1c *)((iVar1 + 0x4c)));
  iVar1 = get_or_init_singleton_10489b4e();
  kernel_diag_taskstack((cls_105a2c1c *)((iVar1 + 0x4c)));
   iVar1 = lens_com_check_screen_get_instance();
  kernel_diag_taskstack((cls_105a2c1c *)((iVar1 + 0x4c)));
  iVar1 = af_pint_disp_screen_get_instance();
  kernel_diag_taskstack((cls_105a2c1c *)((iVar1 + 0x4c)));
  iVar1 = si_all_on_screen_get_instance();
  kernel_diag_taskstack((cls_105a2c1c *)((iVar1 + 0x4c)));
  kernel_diag_taskstack((cls_105a2c1c *)((param_1->field_0x4 + 0x1c)));
  return;
}
