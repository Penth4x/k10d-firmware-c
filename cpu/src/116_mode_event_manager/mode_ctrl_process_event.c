/* @k10d mode_ctrl_process_event @ 0x10431b60
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "event_context_ops.h"
#include "event_ctx_mgr_ops.h"

void mode_ctrl_process_event(int param_1,void *param_2)

{
  int iVar1;
  int iVar2;
  uint8_t buf[0x34];
  cls_1059f170 *pObj1;
  cls_1059f170 *pObj2;

  iVar1 = mode_ctrl_lock((cls_1059f088 *)(param_1),0);
  if (iVar1 != 0) {
    iVar1 = ecm_check_two_conditions_on_object((void *)param_1);
    if (iVar1 == 0) {
      pObj1 = (cls_1059f170 *)buf;
      pObj2 = (cls_1059f170 *)(buf + 0x14);
      cls_1059f170_new(pObj1);
      cls_1059f170_new(pObj2);
      *(uint32_t *)(buf + 0x28) = 0;
      buf[0x2c] = '\0';
      *(uint32_t *)(buf + 0x30) = (uint32_t)0x0;
      ecm_copy_five_values_between_objects(param_1,pObj1);
      iVar1 = dispatch_event_by_type_10434c16(*(uint32_t *)(param_1 + 0x30),pObj1,(uint)param_2);
      if (iVar1 == 0) {
        iVar2 = ec_read_first_word_10433098(&pObj1->field_0x0);
        if (iVar2 == 0) {
          iVar1 = dispatch_event_with_state_check_10431c74(param_1,pObj1);
        }
        else if (iVar2 == 1) {
          iVar1 = call_two_helpers_on_struct_fields_10431d46(param_1,pObj1);
        }
        else if (iVar2 == 2) {
          iVar1 = call_two_helpers_on_struct_fields_10431d72(param_1,pObj1);
        }
        else if (iVar2 == 3) {
          iVar1 = call_helper_with_offset_0x30(param_1,pObj1);
        }
        else if (iVar2 == 4) {
          iVar1 = call_three_helpers_on_object_10431db2(param_1,pObj1);
        }
      }
      if (iVar1 != 0) {
        if (buf[0x2c] == '\0') {
          ecm_clone_object_with_sem_guard(param_1,buf);
        }
        else {
          ecm_mode_ctrl_on_status_h_104329b0(param_1,*(void **)(buf + 0x30));
        }
      }
      cls_1059f170_destructor(pObj2,2);
      cls_1059f170_destructor(pObj1,2);
    }
    mode_ctrl_unlock((void *)param_1);
  }
  return;
}