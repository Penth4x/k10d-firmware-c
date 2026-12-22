/* EventContextOps (15 flat C event context read/write/dispatch helpers) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "mode_ctx_mgr_114.h"
#include "event_context_ops.h"
#include "event_ctx_mgr_ops.h"

/* @k10d ec_call_two_helpers_on_struct_10433030 @ 0x10433030
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 118_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions on fields of a struct passed as the first argument.
 * summary:
 *   The function takes a single pointer argument and calls rtos_alarm_stop
 *   with the pointer offset by 0x24, then calls eventflag_clr_flg with the pointer offset
 *   by 0x84 and a constant value of 1. No local computation or state modification occurs
 *   beyond these two calls. The roles of the callees and the struct are unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_alarm.h"
#include "mode_event_ops.h"
#include "event_state_router.h"

void ec_call_two_helpers_on_struct_10433030(int param_1)

{
  rtos_alarm_stop((RtosAlarm *)(param_1 + 0x24));
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x84)), 1);
  return;
}

/* @k10d ec_check_and_release_object @ 0x10432f8c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 118_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Checks a condition via a helper and virtual calls, releasing the object if the check
 *   fails.
 * summary:
 *   The function reads a pointer from offset 0x34 of param_1 and passes it to
 *   get_flag_if_count_positive. It then calls scan_key_table_and_report with a pointer from
 *   offset 0x30 and param_2. If this call returns non-zero, or if specific virtual calls on
 *   param_3 or param_4 (slot 7) return zero, it calls finalize_object_with_count with the
 *   pointer from offset 0x34 and returns 0. Otherwise, it returns the result of
 *   get_flag_if_count_positive.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "top_lcd_ctrl.h"

uint32_t ec_check_and_release_object(int param_1,void *param_2,int *param_3,int *param_4)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = top_lcd_ctrl_is_timer_expired((TopLcdCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x34)));
  iVar2 = scan_key_table_and_report(*(uint32_t *)(param_1 + 0x30),param_2);
  if (((iVar2 != 0) ||
      ((param_3 != (int *)0x0 &&
       (iVar2 = (((vtbl_entry*)(*param_3))[7].fn)((int)((vtbl_entry*)(*param_3))[7].adj + (int)param_3),
       iVar2 == 0)))) ||
     ((param_4 != (int *)0x0 &&
      (iVar2 = (**(code **)(*param_4 + 0x3c))((int)*(short *)(*param_4 + 0x38) + (int)param_4),
      iVar2 == 0)))) {
    top_lcd_ctrl_start_timer((TopLcdCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x34)));
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d ec_clear_struct_field_at_0x3c @ 0x10432df6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 118_event_context_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void ec_clear_struct_field_at_0x3c(void *param_1)

{
  *(uint32_t *)((int)param_1 + 0x3c) = 0;
  return;
}

/* @k10d ec_empty_stub_function_10433096 @ 0x10433096
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 118_event_context_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t ec_empty_stub_function_10433096(uint32_t param_x0, uint32_t param_x1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_x0;
}

/* @k10d ec_evaluate_status_and_dispatch_result @ 0x10432dfe
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 118_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Evaluates a status item and several object fields to compute a result code, then
 *   dispatches that code to a handler.
 * summary:
 *   The function constructs a temporary object on the stack (key_record_new) and
 *   initializes it via ecm_copy_struct_under_semaphore. It checks if status item 5 is asserted
 *   and calls set_two_flags_on_object_10435344 with the result. It then performs a complex
 *   series of checks on fields at offsets 0x30, 0x38, 0x41, and 0xa0 of param_1, calling
 *   helpers like read_field_at_offset_0x90, get_byte_at_offset_c, read_byte_at_offset_0x16,
 *   and call_helper_with_offset_5c_10435244 to determine a final state value (1, 2, or 3).
 *   This value is passed to ecm_store_value_at_offset_0x3c, and the function cleans up the
 *   temporary object before returning.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "key_record.h"

void ec_evaluate_status_and_dispatch_result(void *param_1)

{
  uint32_t uVar1;
  char cVar6;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint32_t uVar7;
  cls_105a8a1c acStack_48 [16];
  
  key_record_new((KeyRecord *)(uintptr_t)(acStack_48));
  ecm_copy_struct_under_semaphore((int)param_1,acStack_48);
  uVar7 = *(uint32_t *)((int)param_1 + 0x30);
  uVar1 = status_item_asserted((KeyRecord *)(uintptr_t)(acStack_48), 5);
  set_two_flags_on_object_10435344(uVar7,uVar1,0);
  cVar6 = ec_read_byte_at_offset_0x40(param_1);
  if (cVar6 != '\0') goto LAB_10432f66;
  iVar2 = read_field_at_offset_0x90(*(uint32_t *)((int)param_1 + 0x38));
  iVar3 = FUN_1042fe12((int)(*(uint32_t *)((int)param_1 + 0x38)));
  iVar4 = clear_pointer_at_offset_0x44(*(uint32_t *)((int)param_1 + 0x30),1);
  if (iVar4 == 1) goto LAB_10432e80;
  if (iVar3 == 0) {
    iVar3 = get_byte_at_offset_c(*(uint32_t *)((int)param_1 + 0x38),0);
    if (iVar3 != 0) {
      if (iVar2 != 0) goto LAB_10432f66;
      if (*(int *)((int)param_1 + 0xa0) == 0) {
        iVar2 = read_byte_at_offset_0x16(*(uint32_t *)((int)param_1 + 0x30));
        if (iVar2 == 0) {
          iVar2 = call_helper_with_offset_5c_10435244(*(int *)((int)param_1 + 0x30));
          goto joined_r0x10432f10;
        }
        iVar2 = call_helper_with_offset_5c_10435244(*(int *)((int)param_1 + 0x30));
      }
      else {
        iVar2 = read_byte_at_offset_0x16(*(uint32_t *)((int)param_1 + 0x30));
        if (iVar2 == 0) goto LAB_10432f66;
        iVar2 = call_helper_with_offset_5c_10435244(*(int *)((int)param_1 + 0x30));
      }
joined_r0x10432f02:
      if (iVar2 != 0) goto LAB_10432f66;
      goto LAB_10432ed6;
    }
    if (iVar2 == 0) {
      if (*(int *)((int)param_1 + 0xa0) != 0) {
        iVar2 = read_byte_at_offset_0x16(*(int *)((int)param_1 + 0x30));
        if (iVar2 == 0) goto LAB_10432f66;
        iVar2 = call_helper_with_offset_5c_10435244(*(int *)((int)param_1 + 0x30));
        goto joined_r0x10432f02;
      }
      iVar2 = call_helper_with_offset_5c_10435244(*(int *)((int)param_1 + 0x30));
joined_r0x10432f10:
      if (iVar2 == 0) goto LAB_10432f66;
    }
LAB_10432e80:
    uVar1 = 2;
  }
  else {
    iVar5 = call_helper_with_offset_5c_10435244(*(int *)((int)param_1 + 0x30));
    if ((iVar5 != 0) && (iVar4 != 2)) {
      if ((*(char *)((int)param_1 + 0x41) == '\0') && (iVar2 == 1)) {
        uVar1 = 3;
        goto LAB_10432f62;
      }
      if ((iVar2 != 0) || (iVar3 == 0)) goto LAB_10432f66;
    }
LAB_10432ed6:
    uVar1 = 1;
  }
LAB_10432f62:
  ecm_store_value_at_offset_0x3c(param_1,uVar1);
LAB_10432f66:
  ec_store_byte_at_offset_0x40(param_1,0);
  key_record_delete((KeyRecord *)(uintptr_t)(acStack_48), 2);
  return;
}

/* @k10d ec_read_byte_at_offset_0x40 @ 0x10432f80
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 118_event_context_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint8_t ec_read_byte_at_offset_0x40(void *param_1)

{
  return *(uint8_t *)((int)param_1 + 0x40);
}

/* @k10d ec_read_first_word_10433098 @ 0x10433098
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 118_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Returns the first 32-bit word from the memory location pointed to by param_1.
 * summary:
 *   The function dereferences the pointer passed in param_1 and returns the value stored at
 *   that address. It has no callees and performs no side effects. It is called by multiple
 *   functions in the 0x1043xxxx range, likely as a simple accessor for a data structure or
 *   queue head.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t ec_read_first_word_10433098(uint32_t *param_1)

{
  return *param_1;
}

/* @k10d ec_set_byte_at_offset_0xc @ 0x104330ac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 118_event_context_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void ec_set_byte_at_offset_0xc(void *param_1,uint8_t param_2)

{
  *(uint8_t *)((int)param_1 + 0xc) = param_2;
  return;
}

/* @k10d ec_set_flag_at_offset_0x84_10433056 @ 0x10433056
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 118_event_context_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
void ec_set_flag_at_offset_0x84_10433056(int param_1)

{
  rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x84)), 1, (uint32_t *)(void *)((void *)0x0), iRam105a2af4);
  return;
}

/* @k10d ec_set_flag_at_offset_0x84_10433076 @ 0x10433076
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 118_event_context_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ec_set_flag_at_offset_0x84_10433076(int param_1)

{
  rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x84)), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
  return;
}

/* @k10d ec_set_object_field_and_flag @ 0x10433006
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 118_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Writes a value to an object field at offset 0x24 and sets a flag at offset 0x84.
 * summary:
 *   The function takes an object pointer (param_1) and a value (param_2). It calls
 *   eventflag_clr_flg with the address of the field at offset 0x84 and the constant 1,
 *   likely setting a boolean flag or state bit. It then calls rtos_alarm_start with
 *   the address of the field at offset 0x24 and param_2, likely storing the value into that
 *   field. The specific subsystem is unknown as the callees are not named.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_alarm.h"

void ec_set_object_field_and_flag(int param_1,int param_2)

{
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x84)), 1);
  rtos_alarm_start((RtosAlarm *)(param_1 + 0x24),param_2);
  return;
}

/* @k10d ec_store_byte_at_offset_0x40 @ 0x10432f86
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 118_event_context_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void ec_store_byte_at_offset_0x40(void *param_1,uint8_t param_2)

{
  *(uint8_t *)((int)param_1 + 0x40) = param_2;
  return;
}

/* @k10d ec_store_value_at_offset_eight_104330a6 @ 0x104330a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 118_event_context_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void ec_store_value_at_offset_eight_104330a6(void *param_1,uint32_t param_2)

{
  *(uint32_t *)((int)param_1 + 8) = param_2;
  return;
}

/* @k10d ec_store_value_to_pointer_1043309c @ 0x1043309c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 118_event_context_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void ec_store_value_to_pointer_1043309c(uint32_t *param_1,uint32_t param_2)

{
  *param_1 = param_2;
  return;
}

/* @k10d ec_write_field_at_offset_four_104330a0 @ 0x104330a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 118_event_context_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void ec_write_field_at_offset_four_104330a0(void *param_1,uint32_t param_2)

{
  *(uint32_t *)((int)param_1 + 4) = param_2;
  return;
}
