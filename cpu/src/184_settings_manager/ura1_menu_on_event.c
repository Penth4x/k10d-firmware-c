/* @k10d ura1_menu_on_event @ 0x10488302
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "svc_screen_base.h"

int ura1_menu_on_event(cls_105b3370 *param_1,int param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  
  if (param_2 == 2) {
    if (param_1->field_0x53 == '\0') {
      iVar2 = param_1->field_0x44;
      iVar1 = svc_screen_key_repeat_14((SvcScreenBase *)(uintptr_t)((int)param_1),param_3);
      if (iVar1 == 0) {
        iVar1 = svc_screen_key_repeat_13((SvcScreenBase *)(uintptr_t)((int)param_1),param_3);
        if (iVar1 == 0) {
          iVar1 = svc_screen_key_repeat_12((SvcScreenBase *)(uintptr_t)((int)param_1),param_3);
          if ((iVar1 == 0) && (iVar1 = svc_screen_key_repeat_11((SvcScreenBase *)(uintptr_t)((int)param_1),param_3), iVar1 == 0)) {
            iVar1 = (((vtbl_entry*)(*param_3))[4].fn)
                              ((int)((vtbl_entry*)(*param_3))[4].adj + (int)param_3,0x15);
            if (iVar1 != 0) {
              ura1_menu_set_ok_flag((int)param_1);
              iVar1 = (uint32_t)(ura1_menu_render((void*)(param_1)));
              return iVar1;
            }
            iVar1 = (((vtbl_entry*)(*param_3))[4].fn)
                              ((int)((vtbl_entry*)(*param_3))[4].adj + (int)param_3,0x17);
            if (iVar1 == 0) {
              return (int)param_1;
            }
            return 0;
          }
          iVar1 = ura1_menu_is_toggle_row(param_1,iVar2);
          if (iVar1 == 0) {
            return (int)param_1;
          }
          ura1_menu_set_lr_flag((int)param_1);
        }
        else {
          if (6 < iVar2) {
            iVar1 = ura2_menu_get_instance();
            *(uint32_t *)(iVar1 + 0x44) = 2;
            return iVar1;
          }
          param_1->field_0x44 = iVar2 + 1;
        }
      }
      else {
        if (iVar2 < 3) {
          iVar1 = get_or_create_singleton_1051f11c();
          *(uint32_t *)(iVar1 + 0x44) = 7;
          return iVar1;
        }
        param_1->field_0x44 = iVar2 + -1;
      }
      ura1_menu_render((void*)(param_1));
    }
  }
  else if (param_2 == 1) {
    param_1 = (cls_105b3370 *)0x0;
  }
  return (int)param_1;
}
