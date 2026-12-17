/* @k10d run_two_stage_operation_104da254 @ 0x104da254
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 247_menu_string_builder (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t run_two_stage_operation_104da254(uint32_t param_1,int *param_2,uint32_t param_3)

{
  int iVar1;
  uintptr_t sp;
  struct {   /* stock frame layout: SP-0x48 .. SP-0x8 (0x40 bytes) */
    cls_105bb0b8 cStack_48;  /* +0x00 */
    cls_105bb0b8 cStack_28;  /* +0x20 */
  
  uint8_t tail_[28];
} _cfg_48;
  
  cls_105bb0b8_new(&_cfg_48.cStack_48);
  iVar1 = check_two_conditions_and_return_flag(param_2,&_cfg_48.cStack_48,(char *)0x105ba748/*ROM*/);
  if ((iVar1 != 0) && (iVar1 = check_two_conditions_and_return_flag(param_2,&_cfg_48.cStack_48,(char *)0x105ba758/*ROM*/), iVar1 != 0)) {
    do {
      iVar1 = dispatch_on_eight_rodata_ids(param_1,param_2,param_3);
    } while (iVar1 != 0);
    iVar1 = return_1_stub_104daf4c((uint32_t)(param_1), (uint32_t)(param_3));
    if (iVar1 != 0) {
      cls_105bb0b8_new(&_cfg_48.cStack_28);
      iVar1 = check_and_process_two_params(param_2,&_cfg_48.cStack_28,(char *)0x105ba764/*ROM*/);
      if (iVar1 == 0) {
        reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_48.cStack_28,2);
      }
      else {
        iVar1 = check_and_process_two_params(param_2,&_cfg_48.cStack_28,(char *)0x105ba770/*ROM*/);
        if (iVar1 != 0) {
          reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_48.cStack_28,2);
          reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_48.cStack_48,2);
          return 1;
        }
        reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_48.cStack_28,2);
      }
    }
  }
  reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_48.cStack_48,2);
  return 0;
}
