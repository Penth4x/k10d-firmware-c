/* @k10d cpucom_cam_ctrl_mgr_init_children @ 0x104bb25c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "cpucom_cam_ctrl.h"
void cpucom_cam_ctrl_mgr_init_children(cls_105b931c *param_1)

{
  int *piVar1;
  
  piVar1 = (int *)heap_alloc((void *)0x50);
  param_1->field_0x4 = (uintptr_t)((void *)piVar1);
  if (piVar1 != (int *)0x0) {
    cpucom_cam_ctrl_new((CpucomCamCtrl *)(uintptr_t)(piVar1));
    (((vtbl_entry*)(*piVar1))[2].fn)((void *)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1),0);
  }
  piVar1 = (int *)heap_alloc((void *)0x14);
  param_1->field_0x8 = (uintptr_t)((void *)piVar1);
  if (piVar1 != (int *)0x0) {
    cls_1061e19c_new(piVar1);
    (((vtbl_entry*)(*piVar1))[2].fn)((void *)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1),0);
  }
  return;
}
