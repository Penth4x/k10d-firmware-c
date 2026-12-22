/* Target #160 Phase A: ModeEventMgr (116_mode_event_manager) verbatim consolidation (22 -> 1). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "mode_event_mgr.h"
#include "mode_ctx_mgr_114.h"
#include "event_ctx_mgr_119.h"
#include "mode_event_disp_115.h"
#include "settings_ctx_mgr_104.h"
#include "mode_state_ops.h"
#include "event_context_ops.h"
#include "key_record.h"
#include "event_ctx_mgr_ops.h"
#include "top_lcd_ctrl.h"
#include "rtos_mailbox.h"
#include "rtos_semaphore.h"
#include "rtos_event_flag.h"
#include "mode_event_ops.h"
#include "event_state_router.h"

/* @k10d call_helper_with_offset_0x30 @ 0x10431d9e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from offset 0x30 of param_1 and passes it with param_2 and 1 to
 *   mso_write_param_to_buffer.
 * summary:
 *   This is a thin wrapper that extracts a field at offset 0x30 from the object pointed to
 *   by param_1. It calls mso_write_param_to_buffer with that extracted value, param_2, and the
 *   constant 1, then returns the result. The specific role of the field and the callee is
 *   not determinable from the provided information.
 * @end */

uint32_t call_helper_with_offset_0x30(int param_1,void *param_2)

{
  uint32_t uVar1;
  
  uVar1 = mso_write_param_to_buffer(*(uint32_t *)(param_1 + 0x30),param_2,1);
  return uVar1;
}

/* @k10d call_three_helpers_on_object_10431db2 @ 0x10431db2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * purpose:
 *   Invokes three helper functions on fields of param_1 and param_2, then returns 1.
 * summary:
 *   The function calls ec_read_first_word_10433098 with a pointer to offset 0x14 of param_2.
 *   It then calls mso_write_param_to_buffer and mso_write_struct_field_with_optional_value, both
 *   passing the value at offset 0x30 of param_1, param_2, and the constant 1. It returns 1
 *   unconditionally. The roles of the callees and the objects are unknown.
 * @end */

uint32_t call_three_helpers_on_object_10431db2(int param_1,void *param_2)

{
  ec_read_first_word_10433098((uint32_t *)((int)param_2 + 0x14));
  mso_write_param_to_buffer(*(uint32_t *)(param_1 + 0x30),param_2,1);
  mso_write_struct_field_with_optional_value(*(uint32_t *)(param_1 + 0x30),param_2,1);
  return 1;
}

/* @k10d call_two_helpers_on_struct_fields_10431d46 @ 0x10431d46
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions using values stored at offsets 0x38 and 0x30 of the input
 *   structure.
 * summary:
 *   The function reads a pointer or value from param_1 + 0x38 and passes it to
 *   read_field_at_offset_0x6c. It then reads a value from param_1 + 0x30 and passes it
 *   along with param_2 and the constant 1 to mso_send_message_with_optional_payload. It returns
 *   1 unconditionally. The specific roles of the callees and the structure fields are not
 *   determinable from the provided information.
 * @end */

uint32_t call_two_helpers_on_struct_fields_10431d46(int param_1,void *param_2)

{
  read_field_at_offset_0x6c(*(uint32_t *)(param_1 + 0x38));
  mso_send_message_with_optional_payload(*(uint32_t *)(param_1 + 0x30),param_2,1);
  return 1;
}

/* @k10d call_two_helpers_on_struct_fields_10431d72 @ 0x10431d72
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions using values stored at offsets 0x38 and 0x30 of the first
 *   argument.
 * summary:
 *   Reads a pointer from param_1+0x38 and passes it to read_field_at_offset_0x6c. Then
 *   reads a pointer from param_1+0x30 and passes it along with param_2 and the constant 1
 *   to mso_write_param_to_buffer. Returns 1 unconditionally. The roles of the callees and the
 *   struct fields are unknown.
 * @end */

uint32_t call_two_helpers_on_struct_fields_10431d72(int param_1,void *param_2)

{
  read_field_at_offset_0x6c(*(uint32_t *)(param_1 + 0x38));
  mso_write_param_to_buffer(*(uint32_t *)(param_1 + 0x30),param_2,1);
  return 1;
}

/* @k10d dispatch_event_with_state_check_10431c74 @ 0x10431c74
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * purpose:
 *   Checks a state condition and dispatches an event to a handler with a specific status
 *   code.
 * summary:
 *   The function compares two values derived from object fields at offsets 0x38 and 0x30.
 *   If they match, it initializes a temporary object, calls a setup routine, and then
 *   dispatches the event with a status code of 1 or 2 based on a secondary check. If the
 *   initial check fails, it dispatches the event with status code 1 using a different
 *   handler based on another state check. It always returns 1.
 * @end */

uint32_t dispatch_event_with_state_check_10431c74(int param_1,void *param_2)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  cls_105a8a1c acStack_48 [16];
  
  iVar1 = get_field_at_offset_four_1042ff1c(*(uint32_t *)(param_1 + 0x38),0);
  iVar2 = mso_select_value_by_two_indices(*(uint32_t *)(param_1 + 0x30),2);
  if (iVar1 == iVar2) {
    key_record_new((KeyRecord *)(uintptr_t)(acStack_48));
    ecm_copy_struct_under_semaphore(param_1,acStack_48);
    iVar1 = process_settings_event(*(uint32_t *)(param_1 + 0x30), (int *)acStack_48);
    if (iVar1 == 0) {
      uVar3 = *(uint32_t *)(param_1 + 0x30);
      iVar1 = check_setting_0x97_active(uVar3);
      iVar2 = 2;
      if (iVar1 == 0) {
        iVar2 = 1;
      }
      mso_send_message_with_optional_payload(uVar3,param_2,iVar2);
    }
    else {
      init_and_set_value_10434d94(*(uint32_t *)(param_1 + 0x30),param_2,5);
    }
    key_record_delete((KeyRecord *)(uintptr_t)(acStack_48), 2);
  }
  else {
    iVar1 = read_field_at_offset_0x6c(*(uint32_t *)(param_1 + 0x38));
    if (iVar1 == 1) {
      mso_init_and_set_value_10434ee8(*(uint32_t *)(param_1 + 0x30),param_2,1);
    }
    else {
      mso_send_message_with_optional_payload(*(uint32_t *)(param_1 + 0x30),param_2,1);
    }
  }
  return 1;
}

/* @k10d dispatch_mode_event_locked @ 0x1043111a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * purpose:
 *   Acquires a mode control lock, validates state, forwards three parameters to a handler,
 *   and signals completion.
 * summary:
 *   The function calls mode_ctrl_lock to protect the object state. If the lock succeeds, it
 *   checks a condition via ecm_check_two_conditions_on_object. On success, it invokes
 *   write_three_values_to_target_104aa0a4 with a pointer from offset 0x34 of the object and
 *   the three input parameters, then calls ecm_mode_ctrl_on_status_h_104329b0 with a constant
 *   argument of 5. Finally, it releases the lock via mode_ctrl_unlock.
 * @end */

uint32_t dispatch_mode_event_locked(void *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  
  iVar1 = mode_ctrl_lock((void *)param_1,0);
  if (iVar1 != 0) {
    iVar1 = ecm_check_two_conditions_on_object(param_1);
    if (iVar1 == 0) {
      top_lcd_ctrl_set_header_fields((TopLcdCtrl *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x34)),param_2,param_3,param_4);
      ecm_mode_ctrl_on_status_h_104329b0((int)param_1,(void *)0x5);
    }
    mode_ctrl_unlock(param_1);
  }
  return 0;
}

/* @k10d dispatch_mode_transition_10430fa2 @ 0x10430fa2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * @end */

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

/* @k10d dispatch_power_off_steps @ 0x104312b0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a sequence of power-off subroutines based on a bitmask of flags in param_2.
 * summary:
 *   The function takes a context pointer and a flag word. It first calls
 *   ecm_poll_event_until_clear if any bit in the range 0x2-0x3fe is set. It then uses a nested
 *   if-else chain to select one of eight specific subroutines
 *   (call_helper_on_struct_field_10433fa6 through call_helper_on_struct_field_10434042)
 *   based on which of the bits 0x40, 0x80, 0x100, 0x200, 4, 8, or 0x10 is set. It
 *   additionally calls toggle_flag_and_call_handler_10433f62 if bit 1 is set and
 *   power_off_save_settings if bit 5 is set. It returns 1 if any step was executed,
 *   otherwise 0.
 * @end */

uint32_t dispatch_power_off_steps(void *param_1,uint param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((param_2 & 0x3fe) != 0) {
    ecm_poll_event_until_clear(param_1,0);
  }
  if ((param_2 & 0x40) == 0) {
    if ((param_2 & 0x80) == 0) {
      if ((param_2 & 0x100) == 0) {
        if ((param_2 & 0x200) == 0) {
          if ((param_2 & 4) == 0) {
            if ((param_2 & 8) == 0) {
              if ((param_2 & 0x10) != 0) {
                call_helper_on_struct_field_10434028(*(uint32_t *)((int)param_1 + 0x30));
                uVar1 = 1;
              }
            }
            else {
              call_helper_on_struct_field_10434042(*(uint32_t *)((int)param_1 + 0x30));
              uVar1 = 1;
            }
          }
          else {
            call_helper_on_struct_field_1043400e(*(uint32_t *)((int)param_1 + 0x30));
            uVar1 = 1;
          }
        }
        else {
          call_helper_on_struct_field_10433ff4(*(uint32_t *)((int)param_1 + 0x30));
          uVar1 = 1;
        }
      }
      else {
        call_helper_on_struct_field_10433fc0(*(uint32_t *)((int)param_1 + 0x30));
        uVar1 = 1;
      }
    }
    else {
      call_helper_on_struct_field_10433fda(*(uint32_t *)((int)param_1 + 0x30));
      uVar1 = 1;
    }
  }
  else {
    call_helper_on_struct_field_10433fa6(*(uint32_t *)((int)param_1 + 0x30));
    uVar1 = 1;
  }
  if ((param_2 & 2) != 0) {
    toggle_flag_and_call_handler_10433f62(*(uint32_t *)((int)param_1 + 0x30));
    uVar1 = 1;
  }
  if ((param_2 & 0x20) != 0) {
    power_off_save_settings(*(uint32_t *)((int)param_1 + 0x30));
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d loop_receive_and_dispatch_message @ 0x10431272
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * purpose:
 *   Continuously blocks on a mailbox receive and passes the payload to a handler function.
 * summary:
 *   Initializes a local pointer to zero and calls an unknown setup function on the
 *   parameter. Enters an infinite loop that calls mbx_receive_message to block until a
 *   message is available, then passes the received 32-bit payload to
 *   process_event_and_release along with the original parameter. The loop repeats
 *   indefinitely, suggesting this is a task entry point or main dispatch loop for a
 *   specific subsystem.
 * @end */

void loop_receive_and_dispatch_message(void *param_1)

{
  int iVar1;
  uint32_t *puStack_c;
  
  puStack_c = (uint32_t *)0x0;
  ecm_process_mode_transition_sequence(param_1);
  do {
    do {
      iVar1 = rtos_mailbox_recv_timed((RtosMailbox *)((int)param_1 + 100),(uint32_t *)(&puStack_c),(uint32_t)(uRam105a2b18));
    } while (iVar1 == 0);
    process_event_and_release((int)param_1,puStack_c);
  } while( true );
}

/* @k10d mode0_activate @ 0x104314e0
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_mode_state_change)
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * purpose:
 *   Detects changes in two state fields and dispatches virtual callbacks to handle mode
 *   transitions.
 * summary:
 *   Reads two values from param_2 using ec_read_first_word_10433098. If the second value is 3,
 *   it calls virtual slot 2 on param_3; if non-zero, it calls mso_write_param_to_buffer and
 *   dispatch_mode_change_request_10435152. If the second value is 0, it calls virtual slot
 *   3 on param_3; if non-zero, it calls init_and_set_value_10434d94 and
 *   mso_write_struct_field_with_optional_value. Finally, it re-reads the state values and
 *   returns 1 if either has changed since the initial read.
 * @end */

uint32_t mode0_activate(void *param_1,uint32_t *param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t uVar4;
  
  iVar1 = ec_read_first_word_10433098(param_2);
  iVar2 = ec_read_first_word_10433098(param_2 + 5);
  if (iVar2 == 3) {
    iVar3 = (((vtbl_entry*)(*param_3))[2].fn)((int)((vtbl_entry*)(*param_3))[2].adj + (int)param_3,0x2c);
    if (iVar3 != 0) {
      mso_write_param_to_buffer(*(uint32_t *)((int)param_1 + 0x30),param_2,1);
      dispatch_mode_change_request_10435152(*(uint32_t *)((int)param_1 + 0x30),param_2,4);
    }
  }
  else if ((iVar2 == 0) &&
          (iVar3 = (((vtbl_entry*)(*param_3))[3].fn)
                             ((int)((vtbl_entry*)(*param_3))[3].adj + (int)param_3,0x2c), iVar3 != 0)) {
    init_and_set_value_10434d94(*(uint32_t *)((int)param_1 + 0x30),param_2,1);
    mso_write_struct_field_with_optional_value(*(uint32_t *)((int)param_1 + 0x30),param_2,1);
  }
  iVar3 = ec_read_first_word_10433098(param_2);
  uVar4 = 0;
  if ((iVar3 != iVar1) || (iVar1 = ec_read_first_word_10433098(param_2 + 5), iVar1 != iVar2)) {
    uVar4 = 1;
  }
  return uVar4;
}

/* @k10d mode1_activate_ready @ 0x104315b0
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed detect_state_change_and_dispatch)
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * purpose:
 *   Compares two state values from param_2, dispatches vtable callbacks if specific states
 *   are active, and returns 1 if the state changed.
 * summary:
 *   The function reads two values from param_2 using ec_read_first_word_10433098 (at offsets 0
 *   and 5). It checks if the second value is 3 or 0 and calls corresponding virtual methods
 *   on the object in param_3 (slots 2 and 3) with argument 0x2c. If the virtual call
 *   succeeds, it invokes helper functions (mso_write_param_to_buffer/5152 or
 *   mso_init_and_set_value_10434ee8/5036) passing a pointer from param_1+0x30. Finally, it re-
 *   reads the state values and returns 1 if either value differs from the initial read,
 *   indicating a state change.
 * @end */

uint32_t mode1_activate_ready(void *param_1,uint32_t *param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t uVar4;
  
  iVar1 = ec_read_first_word_10433098(param_2);
  iVar2 = ec_read_first_word_10433098(param_2 + 5);
  if (iVar2 == 3) {
    iVar3 = (((vtbl_entry*)(*param_3))[2].fn)((int)((vtbl_entry*)(*param_3))[2].adj + (int)param_3,0x2c);
    if (iVar3 != 0) {
      mso_write_param_to_buffer(*(uint32_t *)((int)param_1 + 0x30),param_2,1);
      dispatch_mode_change_request_10435152(*(uint32_t *)((int)param_1 + 0x30),param_2,4);
    }
  }
  else if ((iVar2 == 0) &&
          (iVar3 = (((vtbl_entry*)(*param_3))[3].fn)
                             ((int)((vtbl_entry*)(*param_3))[3].adj + (int)param_3,0x2c), iVar3 != 0)) {
    mso_init_and_set_value_10434ee8(*(uint32_t *)((int)param_1 + 0x30),param_2,1);
    mso_write_struct_field_with_optional_value(*(uint32_t *)((int)param_1 + 0x30),param_2,1);
  }
  iVar3 = ec_read_first_word_10433098(param_2);
  uVar4 = 0;
  if ((iVar3 != iVar1) || (iVar1 = ec_read_first_word_10433098(param_2 + 5), iVar1 != iVar2)) {
    uVar4 = 1;
  }
  return uVar4;
}

/* @k10d mode2_activate @ 0x10431680
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_state_change_and_dispatch)
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * purpose:
 *   Detects changes in two state values and conditionally invokes virtual methods based on
 *   the state type.
 * summary:
 *   The function captures initial values from param_2 using ec_read_first_word_10433098. It
 *   branches on the second value (iVar2): if it is 3, it calls virtual slot 2 with argument
 *   0x2c; otherwise, it calls virtual slot 3 with argument 0x2c. In both branches, it
 *   performs a series of virtual calls (slots 2 and 3) with various arguments (0, 1, 0xb,
 *   0xe) to check conditions. Depending on the outcome, it calls helper functions
 *   (mso_write_param_to_buffer, dispatch_mode_change_request_10435152,
 *   mso_send_message_with_optional_payload, mso_write_struct_field_with_optional_value,
 *   mso_init_and_set_value_10434ee8) passing a pointer from param_1+0x30. Finally, it re-reads
 *   the state values and returns 1 if they have changed since the start, otherwise 0.
 * @end */

uint32_t mode2_activate(void *param_1,uint32_t *param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t uVar4;
  
  iVar1 = ec_read_first_word_10433098(param_2);
  iVar2 = ec_read_first_word_10433098(param_2 + 5);
  if (iVar2 == 3) {
    iVar3 = (((vtbl_entry*)(*param_3))[2].fn)((int)((vtbl_entry*)(*param_3))[2].adj + (int)param_3,0x2c);
    if (iVar3 != 0) {
      mso_write_param_to_buffer(*(uint32_t *)((int)param_1 + 0x30),param_2,1);
      dispatch_mode_change_request_10435152(*(uint32_t *)((int)param_1 + 0x30),param_2,4);
      goto LAB_10431832;
    }
    iVar3 = (((vtbl_entry*)(*param_3))[2].fn)((int)((vtbl_entry*)(*param_3))[2].adj + (int)param_3,0);
    if (((iVar3 != 0) ||
        (iVar3 = (((vtbl_entry*)(*param_3))[2].fn)((int)((vtbl_entry*)(*param_3))[2].adj + (int)param_3,1),
        iVar3 != 0)) ||
       (iVar3 = (**(code **)(*param_3 + 0x14))((int)((vtbl_entry*)(*param_3))[2].adj + (int)param_3,0xb),
       iVar3 != 0)) goto LAB_10431832;
    iVar3 = (((vtbl_entry*)(*param_3))[4].fn)((int)((vtbl_entry*)(*param_3))[4].adj + (int)param_3,0xe);
  }
  else {
    if (iVar2 != 0) goto LAB_10431832;
    iVar3 = (((vtbl_entry*)(*param_3))[3].fn)((int)((vtbl_entry*)(*param_3))[3].adj + (int)param_3,0x2c);
    if (iVar3 != 0) {
      uVar4 = *(uint32_t *)((int)param_1 + 0x30);
      iVar3 = check_setting_0x97_active(uVar4);
      if (iVar3 == 0) {
        iVar3 = 1;
      }
      else {
        iVar3 = 2;
      }
      mso_send_message_with_optional_payload(uVar4,param_2,iVar3);
      mso_write_struct_field_with_optional_value(*(uint32_t *)((int)param_1 + 0x30),param_2,1);
      goto LAB_10431832;
    }
    if ((((*(int *)((int)param_1 + 0xa0) == 0) ||
         (iVar3 = (((vtbl_entry*)(*param_3))[2].fn)((int)((vtbl_entry*)(*param_3))[2].adj + (int)param_3,0),
         iVar3 != 0)) ||
        (iVar3 = (**(code **)(*param_3 + 0x14))((int)((vtbl_entry*)(*param_3))[2].adj + (int)param_3,1),
        iVar3 != 0)) ||
       ((iVar3 = (**(code **)(*param_3 + 0x14))((int)((vtbl_entry*)(*param_3))[2].adj + (int)param_3,0xb)
        , iVar3 != 0 || (iVar3 = read_byte_at_offset_0x16(*(uint32_t *)((int)param_1 + 0x30)), iVar3 == 0))))
    goto LAB_10431832;
    iVar3 = (((vtbl_entry*)(*param_3))[4].fn)((int)((vtbl_entry*)(*param_3))[4].adj + (int)param_3,0xe);
  }
  if (iVar3 != 0) {
    mso_init_and_set_value_10434ee8(*(uint32_t *)((int)param_1 + 0x30),param_2,1);
  }
LAB_10431832:
  iVar3 = ec_read_first_word_10433098(param_2);
  uVar4 = 0;
  if ((iVar3 != iVar1) || (iVar1 = ec_read_first_word_10433098(param_2 + 5), iVar1 != iVar2)) {
    uVar4 = 1;
  }
  return uVar4;
}

/* @k10d mode3_activate_menu @ 0x10431862
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_state_change)
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * purpose:
 *   Compares current and previous state values to detect if a change occurred.
 * summary:
 *   The function calls ec_read_first_word_10433098 twice on param_2 and twice on param_2 + 5
 *   to retrieve current and previous state values. It compares the pairs and returns 1 if
 *   any value has changed, otherwise 0. The caller dispatch_mode_transition_1043068c likely
 *   uses this to trigger updates when state transitions occur.
 * @end */

uint32_t mode3_activate_menu(void *param_1,uint32_t *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t uVar4;
  
  iVar1 = ec_read_first_word_10433098(param_2);
  iVar2 = ec_read_first_word_10433098(param_2 + 5);
  iVar3 = ec_read_first_word_10433098(param_2);
  uVar4 = 0;
  if ((iVar3 != iVar1) || (iVar1 = ec_read_first_word_10433098(param_2 + 5), iVar1 != iVar2)) {
    uVar4 = 1;
  }
  return uVar4;
}

/* @k10d mode4_activate @ 0x104318b4
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_mode_state_change)
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * purpose:
 *   Detects changes in two state values and dispatches to virtual handlers based on the
 *   current mode.
 * summary:
 *   The function reads two state values from param_2 using ec_read_first_word_10433098 and
 *   compares them to initial values. It branches on the second state value (0, 1, or 3) to
 *   invoke different virtual methods on the object in param_3 with specific arguments. It
 *   calls various helper functions (init_and_set_value_10434d94,
 *   mso_init_and_set_value_10434ee8, mso_send_message_with_optional_payload, etc.) with a pointer
 *   from param_1+0x30. Finally, it re-reads the state values and returns 1 if either has
 *   changed, indicating a state transition occurred.
 * @end */

/* WARNING: Instruction at (ram,0x104318e6) overlaps instruction at (ram,0x104318e4)
    */

uint32_t mode4_activate(void *param_1,uint32_t *param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t uVar4;
  int iVar5;
  
  iVar1 = ec_read_first_word_10433098(param_2);
  iVar2 = ec_read_first_word_10433098(param_2 + 5);
  if (iVar2 == 3) {
    iVar3 = (((vtbl_entry*)(*param_3))[2].fn)((int)((vtbl_entry*)(*param_3))[2].adj + (int)param_3,0x2c);
    if (iVar3 == 0) {
      iVar3 = (((vtbl_entry*)(*param_3))[2].fn)((int)((vtbl_entry*)(*param_3))[2].adj + (int)param_3,0);
      if (((iVar3 == 0) &&
          (iVar3 = (((vtbl_entry*)(*param_3))[2].fn)((int)((vtbl_entry*)(*param_3))[2].adj + (int)param_3,1)
          , iVar3 == 0)) &&
         (iVar3 = (**(code **)(*param_3 + 0x14))
                            ((int)((vtbl_entry*)(*param_3))[2].adj + (int)param_3,0xb), iVar3 == 0)) {
        iVar3 = (**(code **)(*param_3 + 0x34))((int)*(short *)(*param_3 + 0x30) + (int)param_3,0x2e)
        ;
        if (iVar3 == 0) {
          iVar3 = (((vtbl_entry*)(*param_3))[4].fn)
                            ((int)((vtbl_entry*)(*param_3))[4].adj + (int)param_3,0x17);
          if (iVar3 == 0) {
            iVar3 = (((vtbl_entry*)(*param_3))[4].fn)
                              ((int)((vtbl_entry*)(*param_3))[4].adj + (int)param_3,0xe);
            if (iVar3 != 0) {
              mso_init_and_set_value_10434ee8(*(uint32_t *)((int)param_1 + 0x30),param_2,1);
            }
          }
          else {
            init_and_set_value_10434d94(*(uint32_t *)((int)param_1 + 0x30),param_2,1);
          }
          goto LAB_10431b30;
        }
        uVar4 = *(uint32_t *)((int)param_1 + 0x30);
        iVar3 = check_setting_0x97_active(uVar4);
        if (iVar3 == 0) {
          iVar3 = 1;
        }
        else {
          iVar3 = 2;
        }
      }
      else {
        uVar4 = *(uint32_t *)((int)param_1 + 0x30);
        iVar3 = 1;
      }
      mso_send_message_with_optional_payload(uVar4,param_2,iVar3);
    }
    else {
      mso_write_param_to_buffer(*(uint32_t *)((int)param_1 + 0x30),param_2,1);
      dispatch_mode_change_request_10435152(*(uint32_t *)((int)param_1 + 0x30),param_2,4);
    }
  }
  else {
    if (iVar2 == 0) {
      iVar3 = (((vtbl_entry*)(*param_3))[3].fn)((int)((vtbl_entry*)(*param_3))[3].adj + (int)param_3,0x2c);
      if (iVar3 == 0) goto LAB_10431b30;
      iVar3 = read_field_at_offset_0x6c(*(uint32_t *)((int)param_1 + 0x38));
      if (iVar3 == 1) {
        mso_init_and_set_value_10434ee8(*(uint32_t *)((int)param_1 + 0x30),param_2,1);
      }
      else if (iVar3 == 0) {
        init_and_set_value_10434d94(*(uint32_t *)((int)param_1 + 0x30),param_2,1);
      }
      else {
        uVar4 = *(uint32_t *)((int)param_1 + 0x30);
        iVar3 = check_setting_0x97_active(uVar4);
        iVar5 = 2;
        if (iVar3 == 0) {
          iVar5 = 1;
        }
        mso_send_message_with_optional_payload(uVar4,param_2,iVar5);
      }
    }
    else {
      if ((iVar2 != 1) ||
         (iVar3 = (((vtbl_entry*)(*param_3))[3].fn)
                            ((int)((vtbl_entry*)(*param_3))[3].adj + (int)param_3,0x2c), iVar3 == 0))
      goto LAB_10431b30;
      iVar3 = read_field_at_offset_0x6c(*(uint32_t *)((int)param_1 + 0x38));
      if (iVar3 == 1) {
        mso_init_and_set_value_10434ee8(*(uint32_t *)((int)param_1 + 0x30),param_2,1);
      }
      else if (iVar3 == 0) {
        init_and_set_value_10434d94(*(uint32_t *)((int)param_1 + 0x30),param_2,1);
      }
      else {
        uVar4 = *(uint32_t *)((int)param_1 + 0x30);
        iVar3 = check_setting_0x97_active(uVar4);
        iVar5 = 2;
        if (iVar3 == 0) {
          iVar5 = 1;
        }
        mso_send_message_with_optional_payload(uVar4,param_2,iVar5);
      }
    }
    mso_write_struct_field_with_optional_value(*(uint32_t *)((int)param_1 + 0x30),param_2,1);
  }
LAB_10431b30:
  iVar3 = ec_read_first_word_10433098(param_2);
  uVar4 = 0;
  if ((iVar3 != iVar1) || (iVar1 = ec_read_first_word_10433098(param_2 + 5), iVar1 != iVar2)) {
    uVar4 = 1;
  }
  return uVar4;
}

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

/* @k10d mode_ctrl_lock @ 0x104314a2
 * name: verified (structural evidence: d313: twai_sem_obj(obj+0x74, -1); startup task 0x104320bc holds it for its whole sequence, screen-manager sink update 0x1043068c blocks on it)
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * purpose:
 *   Take the mode controller's lock (semaphore at obj+0x74, wait forever).
 * summary:
 *   VERIFIED: d313: twai_sem_obj(obj+0x74, -1); startup task 0x104320bc holds it for its
 *   whole sequence, screen-manager sink update 0x1043068c blocks on it
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t mode_ctrl_lock(cls_1059f088 *mode_ctrl, int block)
{
  uint32_t timeout;

  timeout = _DAT_105a2bf0/*ROM*/;
  if (block != 0) {
    timeout = _DAT_105a2bf4/*ROM*/;
  }
  return rtos_semaphore_wait_timed((RtosSemaphore *)(void *)&mode_ctrl->field_0x74, timeout);
}

/* @k10d mode_ctrl_process_event @ 0x10431b60
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * @end */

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

/* @k10d mode_ctrl_unlock @ 0x104314cc
 * name: verified (structural evidence: d313: sig_sem_obj(obj+0x74); the startup task's only release is its last step (runs in a 150 s emulated boot))
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * purpose:
 *   Release the mode controller's lock (semaphore at obj+0x74).
 * summary:
 *   VERIFIED: d313: sig_sem_obj(obj+0x74); the startup task's only release is its last step
 *   (runs in a 150 s emulated boot)
 * @end */

void mode_ctrl_unlock(void *param_1)

{
  rtos_semaphore_signal((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)((int)param_1 + 0x74)));
  return;
}

/* @k10d process_event_and_release @ 0x104313b0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void process_event_and_release(int param_1,uint32_t *param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint uVar3;
  uint32_t uVar4;
  
  set_flag_and_conditional_call(*(uint32_t *)(param_1 + 0x30),1,1);
  if (*(char *)(param_2 + 0xb) != '\0') {
    *(uint8_t *)(param_1 + 0x2c) = 1;
    top_lcd_ctrl_set_backlight((TopLcdCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x34)),param_2[0xc],1);
  }
  iVar1 = alloc_and_init_event_node(*(uint32_t *)(param_1 + 0x38),param_2);
  if (iVar1 != 0) {
    rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x7c)), 8, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x7c)), 8);
  }
  if (param_2 != (uint32_t *)0x0) {
    cls_1059f170_destructor(param_2 + 5,2);
    cls_1059f170_destructor(param_2,2);
    heap_free((void *)param_2);
  }
  set_flag_and_conditional_call(*(uint32_t *)(param_1 + 0x30),0,1);
  uVar4 = *(uint32_t *)(param_1 + 0x38);
  uVar2 = read_field_at_offset_0x44(uVar4);
  uVar3 = get_field_at_offset_eight(uVar4,uVar2);
  if ((uVar3 & 1) != 0) {
    release_sem_and_set_flag((uint32_t *)(param_1 + 0x44));
  }
  top_lcd_ctrl_start_timer((TopLcdCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x34)));
  rtos_semaphore_signal((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x6c)));
  return;
}

/* @k10d send_two_byte_mailbox_message @ 0x1043139a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * purpose:
 *   Sends a 2-byte payload to a mailbox identified by the id stored at param_1+100.
 * summary:
 *   Calls the verified rtos_mailbox_send helper with the mailbox id pointer at param_1+100,
 *   the payload pointer param_2, and a length of 2. Returns the helper's status code
 *   directly. No other side effects or camera-specific registers are touched in this
 *   function.
 * @end */

int send_two_byte_mailbox_message(int param_1,void *param_2)

{
  int iVar1;
  
  iVar1 = rtos_mailbox_send((RtosMailbox *)(param_1 + 100),param_2,2);
  return iVar1;
}

/* @k10d set_flag_at_offset_0x84_10430ea0 @ 0x10430ea0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * @end */

void set_flag_at_offset_0x84_10430ea0(int param_1)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x84)), 0x1);
  return;
}

/* @k10d set_mode_flag_and_update_ctrl @ 0x10431166
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 116_mode_event_manager (unit names are model-proposed)
 * purpose:
 *   Locks mode control, validates state, sets a specific bit in a control object based on
 *   param_4, and updates the mode controller.
 * summary:
 *   Acquires a lock via mode_ctrl_lock and checks state via ecm_check_two_conditions_on_object.
 *   If valid, it calls store_three_values_if_valid with parameters, then maps param_4 (0-8)
 *   to a bitmask (1<<param_4). It instantiates two cls_1059f170 objects, configures one
 *   with the bitmask via ec_store_value_at_offset_eight_104330a6, and calls
 *   ecm_clone_object_with_sem_guard to apply the change. Finally, it calls
 *   release_sem_and_clear_obj if the result is zero and unlocks the mode control.
 * @end */

int set_mode_flag_and_update_ctrl(int param_1,int param_2,int param_3,uint32_t param_4)

{
  int iVar1;
  uint uVar2;
  int iStack_48;
  struct {   /* stock frame layout: SP-0x3c .. SP-0x8 (0x34 bytes) */
    cls_1059f170 cStack_3c;  /* +0x00 */
    cls_1059f170 cStack_28;  /* +0x14 */
    uint32_t uStack_14;  /* +0x28 */
    uint8_t uStack_10;  /* +0x2c */
    uint8_t _pad_2d[3];  /* +0x2d */
    uint32_t uStack_c;  /* +0x30 */
  } _cfg_3c;
  
  iStack_48 = 0;
  iVar1 = mode_ctrl_lock((cls_1059f088 *)(param_1),0);
  if (iVar1 == 0) {
    return 0;
  }
  iVar1 = ecm_check_two_conditions_on_object((void *)param_1);
  if (iVar1 != 0) goto LAB_10431264;
  store_three_values_if_valid((uint32_t *)(param_1 + 0x44),param_2,param_3,0);
  switch(param_4) {
  case 0:
    uVar2 = 2;
    break;
  case 1:
    uVar2 = 4;
    break;
  case 2:
    uVar2 = 8;
    break;
  case 3:
    uVar2 = 0x10;
    break;
  case 4:
    uVar2 = 0x20;
    break;
  case 5:
    uVar2 = 0x40;
    break;
  case 6:
    uVar2 = 0x80;
    break;
  case 7:
    uVar2 = 0x100;
    break;
  case 8:
    uVar2 = 0x200;
    break;
  default:
    goto switchD_104311b2_default;
  }
  cls_1059f170_new(&_cfg_3c.cStack_3c);
  cls_1059f170_new(&_cfg_3c.cStack_28);
  _cfg_3c.uStack_14 = 0;
  _cfg_3c.uStack_10 = 0;
  _cfg_3c.uStack_c = 0;
  ecm_copy_five_values_between_objects(param_1,&_cfg_3c.cStack_3c);
  ec_store_value_at_offset_eight_104330a6(&_cfg_3c.cStack_3c,uVar2 | 1);
  iStack_48 = ecm_clone_object_with_sem_guard(param_1,&_cfg_3c.cStack_3c);
  cls_1059f170_destructor(&_cfg_3c.cStack_28,2);
  cls_1059f170_destructor(&_cfg_3c.cStack_3c,2);
switchD_104311b2_default:
  if (iStack_48 == 0) {
    release_sem_and_clear_obj((uint32_t *)(param_1 + 0x44));
  }
LAB_10431264:
  mode_ctrl_unlock((void *)param_1);
  return iStack_48;
}
