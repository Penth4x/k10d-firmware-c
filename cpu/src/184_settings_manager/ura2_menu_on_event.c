/* @k10d ura2_menu_on_event @ 0x104889ca
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed handle_menu_key_event)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Handles key input for page navigation by checking a sequence of conditions and updating
 *   the page index at offset 0x44.
 * summary:
 *   The function acts as a key handler for a UI page or menu. It first checks param_2,
 *   returning early if it is not 2. It then attempts a series of checks via callees
 *   svc_screen_key_repeat_14 through svc_screen_key_repeat_11. If these fail, it
 *   invokes a virtual method (slot 3) on the object pointed to by param_3 with arguments
 *   0x15 and 0x17, likely representing specific key codes. Based on the result and the
 *   current value at param_1+0x44, it either increments, decrements, or resets this value,
 *   or calls helper functions like ura2_menu_set_ok_flag and ura2_menu_is_toggle_row to manage
 *   state transitions.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "svc_screen_base.h"

cls_105b34ec * ura2_menu_on_event(cls_105b34ec *param_1,int param_2,int *param_3, uint32_t param_4)
{
  int iVar1;
  cls_105b34ec *pcVar2;
  int iVar3;
  
  if (param_2 != 2) {
    if (param_2 != 1) {
      return param_1;
    }
    return (cls_105b34ec *)0x0;
  }
  iVar3 = param_1->field_0x44;
  iVar1 = svc_screen_key_repeat_14((SvcScreenBase *)(uintptr_t)((int)param_1),param_3);
  if (iVar1 == 0) {
    iVar1 = svc_screen_key_repeat_13((SvcScreenBase *)(uintptr_t)((int)param_1),param_3);
    if (iVar1 == 0) {
      iVar1 = svc_screen_key_repeat_12((SvcScreenBase *)(uintptr_t)((int)param_1),param_3);
      if ((iVar1 == 0) && (iVar1 = svc_screen_key_repeat_11((SvcScreenBase *)(uintptr_t)((int)param_1),param_3), iVar1 == 0)) {
        iVar1 = (((vtbl_entry*)(*param_3))[4].fn)((int)((vtbl_entry*)(*param_3))[4].adj + (int)param_3,0x15)
        ;
        if (iVar1 == 0) {
          iVar1 = (((vtbl_entry*)(*param_3))[4].fn)
                            ((int)((vtbl_entry*)(*param_3))[4].adj + (int)param_3,0x17);
          if (iVar1 == 0) {
            return param_1;
          }
          return (cls_105b34ec *)0x0;
        }
        if (iVar3 == 2) {
          pcVar2 = (cls_105b34ec *)get_singleton_object_ptr();
          return pcVar2;
        }
        ura2_menu_set_ok_flag((uint32_t)(param_1));
      }
      else {
        iVar1 = ura2_menu_is_toggle_row((uint32_t)(param_1),iVar3);
        if (iVar1 == 0) {
          return param_1;
        }
        ura2_menu_set_lr_flag((uint32_t)(param_1));
      }
    }
    else {
      if (6 < iVar3) {
        pcVar2 = (cls_105b34ec *)ura3_menu_get_instance();
        pcVar2->field_0x44 = 2;
        return pcVar2;
      }
      param_1->field_0x44 = iVar3 + 1;
    }
  }
  else {
    if (iVar3 < 3) {
      pcVar2 = (cls_105b34ec *)ura1_menu_get_instance();
      pcVar2->field_0x44 = 7;
      return pcVar2;
    }
    param_1->field_0x44 = iVar3 + -1;
  }
  pcVar2 = (cls_105b34ec *)ura2_menu_render((void*)(param_1),(uint32_t)param_2,(uint32_t)param_3,(void *)(uint32_t)param_4);
  return pcVar2;
}
