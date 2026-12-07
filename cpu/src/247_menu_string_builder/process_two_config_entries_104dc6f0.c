/* @k10d process_two_config_entries_104dc6f0 @ 0x104dc6f0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 247_menu_string_builder (unit names are model-proposed)
 * purpose:
 *   Reads two configuration entries from a source object and conditionally updates a target
 *   state.
 * summary:
 *   The function constructs two temporary objects of class cls_105bb0b8. It calls
 *   check_two_conditions_and_return_flag and check_and_process_two_params with specific
 *   string pointers (0x105bad14 and 0x105bad20) to retrieve data into these objects. If the
 *   first retrieval succeeds, it checks a boolean flag via get_upper_half_of_result.
 *   Depending on this flag and the result of call_subroutine_and_store_result, it calls
 *   either compute_struct_offset_104d6852 or add_offset_by_flag on param_3, followed by a
 *   call to a function at 0x104d7eb2 with a status code (1, 3, or 4). Finally, it cleans up
 *   the temporary objects using the virtual method
 *   reset_vtable_and_free_if_flagged_104ddfe6 and returns a success status.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t process_two_config_entries_104dc6f0(uint32_t param_1,void *param_2,uint32_t param_3)

{
  int iVar1;
  bool bVar3;
  uint32_t uVar2;
  uint32_t uVar4;
  uintptr_t sp;
  struct {   /* stock frame layout: SP-0x4c .. SP-0xc (0x40 bytes) */
    cls_105bb0b8 cStack_4c;  /* +0x00 */
    cls_105bb0b8 cStack_2c;  /* +0x20 */
  } _cfg_4c;
  uint uStack_c;
  
  cls_105bb0b8_new(&_cfg_4c.cStack_4c);
  iVar1 = check_two_conditions_and_return_flag(param_2,&_cfg_4c.cStack_4c,(char *)0x105bad14/*ROM*/);
  if (iVar1 != 0) {
    uStack_c = 0;
    bVar3 = get_upper_half_of_result(param_2,&uStack_c);
    if (bVar3) {
      uVar2 = compute_struct_offset_104d6852(param_3,1);
      uVar4 = (*(code *)0x104d794a/*ROM*/)(__frv_reg_unset(4));
      iVar1 = call_subroutine_and_store_result((int *)(uVar4),(int)(uStack_c));
      if (iVar1 != 0) {
        uVar2 = (*(code *)0x104d794a/*ROM*/)(uVar2);
        (*(code *)0x104d7338/*ROM*/)(uVar2,1);
        cls_105bb0b8_new(&_cfg_4c.cStack_2c);
        iVar1 = check_and_process_two_params(param_2,&_cfg_4c.cStack_2c,(char *)0x105bad20/*ROM*/);
        if (iVar1 != 0) {
          reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_4c.cStack_2c,2);
          reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_4c.cStack_4c,2);
          return 1;
        }
        reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_4c.cStack_2c,2);
        goto LAB_104dc7ca;
      }
      uVar2 = add_offset_by_flag(param_3,0);
      uVar4 = 4;
    }
    else {
      uVar2 = add_offset_by_flag(param_3,0);
      uVar4 = 3;
    }
    (*(code *)&store_value_at_offset_0x20_104d7eb2)(uVar2,uVar4);
  }
LAB_104dc7ca:
  reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_4c.cStack_4c,2);
  return 0;
}
