/* @k10d mode_ctrl_execute_action @ 0x10430eb6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * purpose:
 *   Locks the mode controller, validates state, and executes a parameterized action
 *   sequence with cleanup.
 * summary:
 *   Acquires a lock via mode_ctrl_lock and checks a state flag via
 *   ecm_check_two_conditions_on_object. If valid, it initializes two cls_1059f170 objects,
 *   configures them with parameters, and calls ecm_clone_object_with_sem_guard to perform the
 *   core operation. It releases the lock and returns the result of the core operation.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "event_context_ops.h"
#include "mode_state_ops.h"
#include "event_ctx_mgr_ops.h"

int mode_ctrl_execute_action(int param_1,int param_2,int param_3,uint8_t param_4)

{
  int iVar1;
  int iStack_48;
  struct {   /* stock frame layout: SP-0x3c .. SP-0x8 (0x34 bytes) */
    cls_1059f170 cStack_3c;  /* +0x00 */
    cls_1059f170 cStack_28;  /* +0x14 */
    int iStack_14;  /* +0x28 */
    uint8_t uStack_10;  /* +0x2c */
    uint8_t _pad_2d[3];  /* +0x2d */
    uint32_t uStack_c;  /* +0x30 */
  } _cfg_3c;
  
  iStack_48 = 0;
  iVar1 = mode_ctrl_lock((cls_1059f088 *)(param_1),0);
  if (iVar1 != 0) {
    iVar1 = ecm_check_two_conditions_on_object((void *)param_1);
    if (iVar1 == 0) {
      store_three_values_if_valid((uint32_t *)(param_1 + 0x44),param_2,param_3,0);
      cls_1059f170_new(&_cfg_3c.cStack_3c);
      cls_1059f170_new(&_cfg_3c.cStack_28);
      _cfg_3c.iStack_14 = 0;
      _cfg_3c.uStack_10 = 0;
      _cfg_3c.uStack_c = 0;
      ecm_copy_five_values_between_objects(param_1,&_cfg_3c.cStack_3c);
      _cfg_3c.iStack_14 = param_1 + 0x20;
      ec_store_value_at_offset_eight_104330a6(&_cfg_3c.cStack_3c,1);
      ec_set_byte_at_offset_0xc(&_cfg_3c.cStack_28,param_4);
      mso_write_param_to_buffer(*(uint32_t *)(param_1 + 0x30),&_cfg_3c.cStack_3c,1);
      iStack_48 = ecm_clone_object_with_sem_guard(param_1,&_cfg_3c.cStack_3c);
      if (iStack_48 == 0) {
        release_sem_and_clear_obj((uint32_t *)(param_1 + 0x44));
      }
      cls_1059f170_destructor(&_cfg_3c.cStack_28,2);
      cls_1059f170_destructor(&_cfg_3c.cStack_3c,2);
    }
    mode_ctrl_unlock((void *)param_1);
  }
  return iStack_48;
}
