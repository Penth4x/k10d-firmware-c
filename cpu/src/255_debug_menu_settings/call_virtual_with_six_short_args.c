/* @k10d call_virtual_with_six_short_args @ 0x104ed416
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object, passing six 16-bit values gathered from an array
 *   of pointers.
 * summary:
 *   The function takes an object pointer (param_1), an index (param_2), and an array of six
 *   pointers (param_3). It doubles the index and uses it to read six 16-bit values from the
 *   memory locations pointed to by the array elements. It then calls a virtual function
 *   (slot 0) on the object located at param_1 + 8, passing these six values as arguments.
 *   The specific role of the data or the virtual method is not determinable from the
 *   pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_b2y_lut_driver.h"

void call_virtual_with_six_short_args(cls_105c2be4 *param_1,int param_2,int *param_3)

{
  int iVar1;
  
  iVar1 = param_2 * 2;
  prime_b2y_lut_set_reg_0300
            (param_1->field_0x8,*(uint16_t *)(*param_3 + iVar1),
             *(uint16_t *)(param_3[1] + iVar1),*(uint16_t *)(param_3[2] + iVar1),
             *(uint16_t *)(param_3[3] + iVar1),*(uint16_t *)(param_3[4] + iVar1));
  return;
}
