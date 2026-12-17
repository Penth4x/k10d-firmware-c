/* @k10d initialize_five_objects_and_dispatch @ 0x104dd16c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 247_menu_string_builder (unit names are model-proposed)
 * purpose:
 *   Instantiates five cls_105bb0b8 objects, initializes them via helper functions, and
 *   dispatches a result based on success or failure.
 * summary:
 *   The function allocates five stack-based instances of cls_105bb0b8. It calls a series of
 *   initialization functions (check_two_conditions_and_return_flag,
 *   check_flag_and_call_helper_104de66e, scan_byte_array_for_value) passing these objects
 *   and parameters. Depending on the return values, it either calls a success handler
 *   (0x104d7eb2) or a failure handler (0x104d7b3a/0x104d7b56) which may involve further
 *   initialization (check_and_process_two_params). Finally, it cleans up all instantiated
 *   objects by calling their virtual destructor (slot 1) via
 *   reset_vtable_and_free_if_flagged_104ddfe6.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t initialize_five_objects_and_dispatch(uint32_t param_1,void *param_2,uint32_t param_3)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  uintptr_t sp;
  cls_105bb0b8 cStack_88;
  cls_105bb0b8 cStack_68;
  cls_105bb0b8 cStack_48;
  struct {   /* stock frame layout: SP-0xa8 .. SP-0x8 (0xa0 bytes) */
    cls_105bb0b8 cStack_a8;  /* +0x00 */
    cls_105bb0b8 cStack_88;  /* +0x20 */
    cls_105bb0b8 cStack_68;  /* +0x40 */
    cls_105bb0b8 cStack_48;  /* +0x60 */
    cls_105bb0b8 cStack_28;  /* +0x80 */
  
  uint8_t tail_[28];
} _cfg_a8;
  
  cls_105bb0b8_new(&_cfg_a8.cStack_a8);
  iVar1 = check_two_conditions_and_return_flag(param_2,&_cfg_a8.cStack_a8,(char *)0x105bae54/*ROM*/);
  if (iVar1 != 0) {
    cls_105bb0b8_new(&_cfg_a8.cStack_88);
    iVar1 = check_flag_and_call_helper_104de66e(param_2,(uint)&cStack_88);
    if (iVar1 != 0) {
      cls_105bb0b8_new(&_cfg_a8.cStack_68);
      cls_105bb0b8_new(&_cfg_a8.cStack_48);
      iVar1 = scan_byte_array_for_value(&_cfg_a8.cStack_88,&_cfg_a8.cStack_68,0x2f);
      if ((iVar1 == 0) || (iVar1 = scan_byte_array_for_value(&_cfg_a8.cStack_88,&_cfg_a8.cStack_48,0x2f), iVar1 == 0)) {
        uVar2 = add_offset_by_flag(param_3,0);
        store_value_at_offset_0x20_104d7eb2(uVar2,4);
      }
      else {
        uVar2 = add_offset_to_pointer_104d6862(param_3);
        uVar3 = call_helper_with_ten_arg((uint)&cStack_68);
        uVar4 = call_helper_with_ten_arg((uint)&cStack_48);
        FUN_104d7b3a((int)(uVar2), (uint32_t)(uVar3), (uint32_t)(uVar4));
        uVar2 = add_offset_to_pointer_104d6862(param_3);
        FUN_104d7b56((int)(uVar2), (uint8_t)(1));
        cls_105bb0b8_new(&_cfg_a8.cStack_28);
        iVar1 = check_and_process_two_params(param_2,&_cfg_a8.cStack_28,(char *)0x105bae60/*ROM*/);
        if (iVar1 != 0) {
          reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_a8.cStack_28,2);
          reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_a8.cStack_48,2);
          reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_a8.cStack_68,2);
          reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_a8.cStack_88,2);
          reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_a8.cStack_a8,2);
          return 1;
        }
        reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_a8.cStack_28,2);
      }
      reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_a8.cStack_48,2);
      reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_a8.cStack_68,2);
    }
    reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_a8.cStack_88,2);
  }
  reset_vtable_and_free_if_flagged_104ddfe6(&_cfg_a8.cStack_a8,2);
  return 0;
}
