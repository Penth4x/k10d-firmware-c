/* @k10d dispatch_event_by_type_104b4d1c @ 0x104b4d1c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 216_settings_validation (unit names are model-proposed)
 * purpose:
 *   Reads an event type from a struct and dispatches to one of 25 handler functions based
 *   on that type.
 * summary:
 *   Calls parse_and_store_error_code with a field at offset 0x5c of param_1, a stack
 *   buffer, and a pointer to a local int (iStack_c). If parse_and_store_error_code returns
 *   0, switches on the value stored in iStack_c (0-0x18) and calls the corresponding
 *   handler function, passing param_1 and optionally the stack buffer. The handlers are a
 *   contiguous block of functions (0x104b4e22-0x104b50c8) suggesting a unified
 *   event/message dispatch mechanism.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint script_runner_task_dispatch_opcode(int param_1,uint32_t param_2,uint32_t param_3,void *param_4)

{
  int iVar1;
  uint uVar2;
  bool bVar3;
  int *piVar4;
  /* stock frame offsets 0x5c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_5c[80];
    int iStack_c;
  } frame_;
  frame_.iStack_c = 0;
  piVar4 = &frame_.iStack_c;
  iVar1 = parse_and_store_error_code(*(int *)(param_1 + 0x5c),frame_.auStack_5c,piVar4);
  if (iVar1 == 0) {
    switch(frame_.iStack_c) {
    case 0:
      uVar2 = script_runner_task_op_end_0(param_1);
      break;
    case 1:
      uVar2 = script_runner_task_op_end_1(param_1);
      break;
    case 2:
      uVar2 = script_runner_task_op_status_sync(param_1);
      break;
    case 3:
      uVar2 = script_runner_task_op_counter(param_1,frame_.auStack_5c);
      break;
    case 4:
      bVar3 = script_runner_task_op_match_verb(param_1,frame_.auStack_5c);
      uVar2 = (uint)bVar3;
      break;
    case 5:
      uVar2 = script_runner_task_op_cond_call(param_1,frame_.auStack_5c);
      break;
    case 6:
      uVar2 = script_runner_task_op_clear_state(param_1);
      break;
    case 7:
      uVar2 = script_runner_task_op_step_range(param_1,frame_.auStack_5c);
      break;
    case 8:
      uVar2 = script_runner_task_op_parse_path(param_1,frame_.auStack_5c,piVar4,param_4);
      break;
    case 9:
      uVar2 = script_runner_task_op_set_byte_20(param_1,frame_.auStack_5c);
      break;
    case 10:
      uVar2 = script_runner_task_op_set_field_24(param_1,(uint)frame_.auStack_5c);
      break;
    case 0xb:
      uVar2 = script_runner_task_op_repeat_shutter(param_1,frame_.auStack_5c);
      break;
    case 0xc:
      uVar2 = script_runner_task_op_compound_assign(param_1,frame_.auStack_5c);
      break;
    case 0xd:
      uVar2 = script_runner_task_op_push_and_match(param_1,frame_.auStack_5c);
      break;
    case 0xe:
      uVar2 = script_runner_task_op_cond_eval(param_1,(uint)frame_.auStack_5c);
      break;
    case 0xf:
      uVar2 = script_runner_task_op_pop_line(param_1);
      break;
    case 0x10:
      uVar2 = script_runner_task_op_check_store(param_1,frame_.auStack_5c);
      break;
    case 0x11:
      uVar2 = script_runner_task_op_if_cmd(param_1,frame_.auStack_5c);
      break;
    case 0x12:
      uVar2 = script_runner_task_op_two_stage(param_1,frame_.auStack_5c);
      break;
    case 0x13:
      uVar2 = script_runner_task_op_clamp_50(param_1,(uint)frame_.auStack_5c);
      break;
    case 0x14:
      uVar2 = script_runner_task_op_clamp_5000(param_1,(uint)frame_.auStack_5c);
      break;
    case 0x15:
      uVar2 = script_runner_task_op_open_autorun(param_1,frame_.auStack_5c,__frv_reg_unset(6),__frv_reg_unset(7));
      break;
    case 0x16:
      uVar2 = script_runner_task_op_query_trigger(param_1,frame_.auStack_5c);
      break;
    case 0x17:
      uVar2 = script_runner_task_op_wait_timer(param_1,frame_.auStack_5c,__frv_reg_unset(6),(void *)__frv_reg_unset(7));
      break;
    case 0x18:
      uVar2 = script_runner_task_op_stop_timer(param_1);
      break;
    default:
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}
