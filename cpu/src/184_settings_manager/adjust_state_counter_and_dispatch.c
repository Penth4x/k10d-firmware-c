/* @k10d adjust_state_counter_and_dispatch @ 0x10489046
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Modifies a state counter in the object based on the results of helper calls and
 *   dispatches to virtual methods or other functions.
 * summary:
 *   The function checks param_2 and returns early if it is not 2. It reads a value from
 *   offset 0x11 of param_1 and calls svc_screen_key_repeat_14 and
 *   svc_screen_key_repeat_13. Depending on their return values and the state counter,
 *   it either calls virtual methods on param_3, increments/decrements the state counter, or
 *   calls other helper functions like get_or_init_ram_object_10489d88,
 *   set_flag_at_offset_0x50_104894e8, get_or_create_singleton_1051f11c, or
 *   get_or_create_singleton_10488998. Finally, it calls sibling_item_register with param_1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "svc_screen_base.h"
#include "body_eeprom_editor.h"

int adjust_state_counter_and_dispatch(cls_105b3658 *param_1,int param_2,int *param_3, uint32_t param_4)
{
  int iVar1;
  int iVar2;
  
  if (param_2 != 2) {
    if (param_2 != 1) {
      return (int)param_1;
    }
    return 0;
  }
  iVar2 = param_1->field_0x44;
  iVar1 = svc_screen_key_repeat_14((SvcScreenBase *)(uintptr_t)((int)param_1),param_3);
  if (iVar1 == 0) {
    iVar1 = svc_screen_key_repeat_13((SvcScreenBase *)(uintptr_t)((int)param_1),param_3);
    if (iVar1 == 0) {
      iVar1 = (((vtbl_entry*)(*param_3))[4].fn)((int)((vtbl_entry*)(*param_3))[4].adj + (int)param_3,0x15);
      if (iVar1 == 0) {
        iVar1 = (((vtbl_entry*)(*param_3))[4].fn)((int)((vtbl_entry*)(*param_3))[4].adj + (int)param_3,0x17)
        ;
        if (iVar1 == 0) {
          return (int)param_1;
        }
        return 0;
      }
      if (iVar2 == 4) {
         iVar1 = body_eeprom_editor_get_instance();
        return iVar1;
      }
      set_flag_at_offset_0x50_104894e8((int)param_1);
    }
    else {
      if (5 < iVar2) {
        iVar1 = get_or_create_singleton_1051f11c();
        *(uint32_t *)(iVar1 + 0x44) = 2;
        return iVar1;
      }
      param_1->field_0x44 = iVar2 + 1;
    }
  }
  else {
    if (iVar2 < 3) {
      iVar1 = get_or_create_singleton_10488998();
      *(uint32_t *)(iVar1 + 0x44) = 7;
      return iVar1;
    }
    param_1->field_0x44 = iVar2 + -1;
  }
  iVar1 = (uint32_t)(sibling_item_register((void*)(param_1),(uint32_t)param_2,(uint32_t)param_3,(void *)(uint32_t)param_4));
  return iVar1;
}
