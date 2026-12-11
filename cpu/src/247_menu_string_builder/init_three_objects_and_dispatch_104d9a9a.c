/* @k10d init_three_objects_and_dispatch_104d9a9a @ 0x104d9a9a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 247_menu_string_builder (unit names are model-proposed)
 * purpose:
 *   Instantiates three cls_105bb0b8 objects, initializes them via helper functions, and
 *   dispatches a sequence of operations on the second object.
 * summary:
 *   The function allocates three stack-based instances of cls_105bb0b8. It initializes the
 *   first with check_two_conditions_and_return_flag, the second with
 *   check_flag_and_call_helper_104de66e, and the third with check_and_process_two_params.
 *   Between initializations, it calls adjust_pointer_by_offset and
 *   advance_index_and_call_handler, passing the second object and results from
 *   adjust_pointer_by_offset. Finally, it destroys all three objects via their virtual
 *   destructor (slot 1) and returns 1 on success or 0 on failure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t init_three_objects_and_dispatch_104d9a9a(uint32_t param_1,void *param_2,uint32_t param_3)

{
  int iVar1;
  uint32_t uVar2;
  uintptr_t sp;
  cls_105bb0b8 cStack_48;
  struct {   /* stock frame layout: SP-0x68 .. SP-0x8 (0x60 bytes) */
    cls_105bb0b8 cStack_68;  /* +0x00 */
    cls_105bb0b8 cStack_48;  /* +0x20 */
    cls_105bb0b8 cStack_28;  /* +0x40 */
  } _cfg_68;
  
  cls_105bb0b8_new(&_cfg_68.cStack_68);
  iVar1 = check_two_conditions_and_return_flag(param_2,&_cfg_68.cStack_68,(char *)0x105ba5bc/*ROM*/);
  if (iVar1 != 0) {
    cls_105bb0b8_new(&_cfg_68.cStack_48);
    iVar1 = check_flag_and_call_helper_104de66e(param_2,(uint)&cStack_48);
    if (iVar1 != 0) {
      adjust_pointer_by_offset(param_3,1);
      ((void (*)())FUN_104d7ce8)();
      iVar1 = adjust_pointer_by_offset(param_3,1);
      advance_index_and_call_handler(iVar1,&_cfg_68.cStack_48);
      uVar2 = adjust_pointer_by_offset(param_3,1);
      FUN_104d7cf2((int)(uVar2), (uint8_t)(1));
      cls_105bb0b8_new(&_cfg_68.cStack_28);
      iVar1 = check_and_process_two_params(param_2,&_cfg_68.cStack_28,(char *)0x105ba5c8/*ROM*/);
      if (iVar1 != 0) {
        reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_68.cStack_28,2);
        reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_68.cStack_48,2);
        reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_68.cStack_68,2);
        return 1;
      }
      reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_68.cStack_28,2);
    }
    reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_68.cStack_48,2);
  }
  reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_68.cStack_68,2);
  return 0;
}
