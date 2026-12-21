/* @k10d dispatch_mode_transition_10430fa2 @ 0x10430fa2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "event_context_ops.h"
#include "mode_state_ops.h"
#include "event_ctx_mgr_ops.h"

/* WARNING: Instruction at (ram,0x10430fc0) overlaps instruction at (ram,0x10430fbe)
    */

int dispatch_mode_transition_10430fa2(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  bool bVar4;
  struct {   /* stock frame layout: SP-0x3c .. SP-0x8 (0x34 bytes) */
    cls_1059f170 cStack_3c;  /* +0x00 */
    cls_1059f170 cStack_28;  /* +0x14 */
    int iStack_14;  /* +0x28 */
    uint8_t uStack_10;  /* +0x2c */
    uint8_t _pad_2d[3];  /* +0x2d */
    uint32_t uStack_c;  /* +0x30 */
  } _cfg_3c;
  
  iVar1 = mode_ctrl_lock((cls_1059f088 *)param_1,0);
  if (iVar1 == 0) {
    return 0;
  }
  iVar2 = 0;
  iVar1 = ecm_check_two_conditions_on_object((void *)param_1);
  if (iVar1 != 0) goto code_r0x1043110c;
  store_three_values_if_valid((uint32_t *)(param_1 + 0x44),param_2,param_3,0);
  cls_1059f170_new(&_cfg_3c.cStack_3c);
  cls_1059f170_new(&_cfg_3c.cStack_28);
  _cfg_3c.iStack_14 = 0;
  _cfg_3c.uStack_10 = 0;
  _cfg_3c.uStack_c = 0;
  ecm_copy_five_values_between_objects(param_1,&_cfg_3c.cStack_3c);
  _cfg_3c.iStack_14 = param_1 + 0x20;
  ec_store_value_at_offset_eight_104330a6(&_cfg_3c.cStack_3c,1);
  if (param_4 == 4) {
    iVar2 = mso_write_param_to_buffer(*(uint32_t *)(param_1 + 0x30),&_cfg_3c.cStack_3c,1);
code_r0x104310d2:
    bVar4 = iVar2 == 0;
  }
  else {
    if (param_4 == 2) {
      iVar1 = read_byte_at_offset_0x14(*(uint32_t *)(param_1 + 0x30));
      if (iVar1 == 0) {
        uVar3 = *(uint32_t *)(param_1 + 0x30);
        iVar1 = 1;
      }
      else {
        uVar3 = *(uint32_t *)(param_1 + 0x30);
        iVar2 = check_setting_0x97_active(uVar3);
        iVar1 = 2;
        if (iVar2 == 0) {
          iVar1 = 1;
        }
      }
      iVar2 = mso_send_message_with_optional_payload(uVar3,&_cfg_3c.cStack_3c,iVar1);
      goto code_r0x104310d2;
    }
    if (param_4 == 1) {
      iVar2 = mso_init_and_set_value_10434ee8(*(uint32_t *)(param_1 + 0x30),&_cfg_3c.cStack_3c,1);
      goto code_r0x104310d2;
    }
    if (param_4 == 0) {
      iVar2 = init_and_set_value_10434d94(*(uint32_t *)(param_1 + 0x30),&_cfg_3c.cStack_3c,1);
      goto code_r0x104310d2;
    }
    bVar4 = true;
  }
  if (!bVar4) {
    iVar2 = ecm_clone_object_with_sem_guard(param_1,&_cfg_3c.cStack_3c);
  }
  if (iVar2 == 0) {
    release_sem_and_clear_obj((uint32_t *)(param_1 + 0x44));
  }
  cls_1059f170_destructor(&_cfg_3c.cStack_28,2);
  cls_1059f170_destructor(&_cfg_3c.cStack_3c,2);
code_r0x1043110c:
  mode_ctrl_unlock((void *)param_1);
  return iVar2;
}
