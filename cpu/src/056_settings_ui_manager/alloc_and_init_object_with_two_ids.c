/* @k10d alloc_and_init_object_with_two_ids @ 0x103c71ea
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 056_settings_ui_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 32-byte object, constructs it, calls a virtual method with arg 0, and
 *   stores two values from helper functions into the caller's struct.
 * summary:
 *   Allocates 0x20 bytes via heap_alloc. On success, calls ui_screen_new to construct
 *   the object and invokes virtual slot 7 (offset 0x3c) with argument 0. Stores the return
 *   values of gui_factory_get_instance and a field from
 *   camera_settings_mgr_get_instance into param_1[1] and param_1[2]. On allocation
 *   failure, sets *param_1 to 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_settings_mgr.h"
#include "gui_factory.h"
#include "ui_screen_base.h"

void alloc_and_init_object_with_two_ids(cls_1059e078 *param_1)

{
  int *piVar1;
  void *pvVar2;
  int iVar3;
  
  piVar1 = (int *)heap_alloc((void *)0x20);
  param_1->field_0x0 = (uintptr_t)(piVar1);
  if (piVar1 != (int *)0x0) {
    ui_screen_new((UiScreenBase *)(uintptr_t)piVar1);
    (((vtbl_entry*)(*piVar1))[7].fn)((int)((vtbl_entry*)(*piVar1))[7].adj + (int)piVar1,0);
  }
  pvVar2 = (void *)gui_factory_get_instance();
  param_1->field_0x4 = (uintptr_t)(pvVar2);
  iVar3 = camera_settings_mgr_get_instance();
  param_1->field_0x8 = *(uint32_t *)(iVar3 + 0xc);
  return;
}
