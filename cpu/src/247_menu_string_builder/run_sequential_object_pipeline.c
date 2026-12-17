/* @k10d run_sequential_object_pipeline @ 0x104dbe50
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 247_menu_string_builder (unit names are model-proposed)
 * purpose:
 *   Constructs a chain of cls_105bb0b8 objects, runs them through a series of unverified
 *   helper functions, and cleans up on exit.
 * summary:
 *   The function allocates five stack-based objects of class cls_105bb0b8. It calls a
 *   sequence of unverified functions (check_two_conditions_and_return_flag,
 *   check_flag_and_call_helper_104de66e, scan_byte_array_for_value) that appear to
 *   configure or process these objects, using param_2 and param_3 as inputs. Depending on
 *   the success of these steps, it calls either add_offset_by_flag or a set of functions
 *   (add_offset_to_pointer_104d6862, call_helper_with_ten_arg) with indirect calls, and
 *   finally calls check_and_process_two_params. All objects are destroyed via the verified
 *   virtual method reset_vtable_and_free_if_flagged_104ddfe6 (slot 1) in a nested cleanup
 *   pattern. The specific camera subsystem is not identifiable from the available callee
 *   names.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t run_sequential_object_pipeline(uint32_t param_1,void *param_2,uint32_t param_3)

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
  iVar1 = check_two_conditions_and_return_flag(param_2,&_cfg_a8.cStack_a8,(char *)0x105bab84/*ROM*/);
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
        iVar1 = check_and_process_two_params(param_2,&_cfg_a8.cStack_28,(char *)0x105bab90/*ROM*/);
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
