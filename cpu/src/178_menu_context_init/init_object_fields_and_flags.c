/* @k10d init_object_fields_and_flags @ 0x1048608c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 178_menu_context_init (unit names are model-proposed)
 * purpose:
 *   Initializes specific fields of an object structure by calling helper functions and
 *   storing a value from a getter.
 * summary:
 *   The function takes a pointer to an object (param_1) and performs initialization on
 *   several offsets. It calls alloc_pool_and_init_task on offset 0x1c with parameters 0xf,
 *   0x1800, and 4. It calls wait_flg_obj on offset 0x48 with 0. It calls
 *   create_kernel_object on offset 0x40. Finally, it retrieves a value from
 *   fw_ver_screen_get_instance and stores it at offset 0x54. It returns 1. The
 *   specific roles of the callees are unknown, so the operation is described mechanically
 *   as field initialization.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_ver_screen.h"

/* WARNING: Struct "cls_105b2b70": ignoring overlapping field "field_0x8" */

uint32_t init_object_fields_and_flags(cls_105b2b70 *param_1)

{
  uint32_t uVar1;
  
  alloc_pool_and_init_task(&param_1->base_105a2c1c,0xf,0x1800,4);
  wait_flg_obj(&param_1->field_0x48,0);
  create_kernel_object(&param_1->field_0x40);
  uVar1 = fw_ver_screen_get_instance();
  param_1->field_0x54 = uVar1;
  return 1;
}
