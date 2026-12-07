/* @k10d query_two_config_strings @ 0x104dc7f6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 247_menu_string_builder (unit names are model-proposed)
 * purpose:
 *   Reads two named configuration entries from a source object and dispatches a result
 *   code.
 * summary:
 *   Instantiates two cls_105bb0b8 objects on the stack and calls
 *   check_two_conditions_and_return_flag and check_and_process_two_params with string
 *   pointers at 0x105bad2c and 0x105bad38 to fetch values from param_2. Depending on the
 *   success of query_status_and_return_code and call_helper_and_store_result_104d74d6, it
 *   calls either add_offset_by_flag or compute_struct_offset_104d6852 with param_3 and a
 *   status flag, then invokes a virtual method (0x104d7eb2) with a code of 3 or 4. Cleans
 *   up both objects via reset_vtable_and_free_if_flagged_104ddfe6 and returns 0 on success
 *   or 1 on failure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t query_two_config_strings(uint32_t param_1,void *param_2,uint32_t param_3)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uintptr_t sp;
  struct {   /* stock frame layout: SP-0x4c .. SP-0xc (0x40 bytes) */
    cls_105bb0b8 cStack_4c;  /* +0x00 */
    cls_105bb0b8 cStack_2c;  /* +0x20 */
  } _cfg_4c;
  uint32_t uStack_c;
  
  cls_105bb0b8_new(&_cfg_4c.cStack_4c);
  iVar1 = check_two_conditions_and_return_flag(param_2,&_cfg_4c.cStack_4c,(char *)0x105bad2c/*ROM*/);
  if (iVar1 != 0) {
    uStack_c = 0;
    iVar1 = query_status_and_return_code(param_2,&uStack_c);
    if (iVar1 == 0) {
      uVar2 = add_offset_by_flag(param_3,0);
      uVar3 = 3;
    }
    else {
      uVar2 = compute_struct_offset_104d6852(param_3,1);
      uVar3 = (*(code *)0x104d7952/*ROM*/)(__frv_reg_unset(4));
      iVar1 = call_helper_and_store_result_104d74d6((int *)(uVar3),(int)(uStack_c));
      if (iVar1 != 0) {
        uVar2 = (*(code *)0x104d7952/*ROM*/)(uVar2);
        (*(code *)0x104d752e/*ROM*/)(uVar2,1);
        cls_105bb0b8_new(&_cfg_4c.cStack_2c);
        iVar1 = check_and_process_two_params(param_2,&_cfg_4c.cStack_2c,(char *)0x105bad38/*ROM*/);
        if (iVar1 != 0) {
          reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_4c.cStack_2c,2);
          reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_4c.cStack_4c,2);
          return 1;
        }
        reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_4c.cStack_2c,2);
        goto LAB_104dc8d0;
      }
      uVar2 = add_offset_by_flag(param_3,0);
      uVar3 = 4;
    }
    (*(code *)&store_value_at_offset_0x20_104d7eb2)(uVar2,uVar3);
  }
LAB_104dc8d0:
  reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_4c.cStack_4c,2);
  return 0;
}
