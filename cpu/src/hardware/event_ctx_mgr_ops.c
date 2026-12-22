/* EventCtxMgrOps (28 flat C event context manager helpers) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "mode_event_mgr.h"
#include "mode_ctx_mgr_114.h"
#include "event_ctx_mgr_119.h"
#include "mode_event_disp_115.h"
#include "shooting_mode_ctrl.h"
#include "mode_state_ops.h"
#include "ae_register_writer_ops.h"
#include "event_ctx_mgr_ops.h"
#include "mode_event_ops.h"
#include "event_state_router.h"

/* @k10d FUN_10432dce @ 0x10432dce
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 117_event_context_manager (address-natural: after store_value_at_offset_0x3c 0x10432dc8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool ecm_FUN_10432dce(int param_1)

{
  return *(int *)(param_1 + 0x3c) != 0;
}

/* @k10d FUN_10432df0 @ 0x10432df0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 117_event_context_manager (address-natural: after FUN_10432dce 0x10432dce)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t ecm_FUN_10432df0(int param_1)

{
  return *(uint32_t *)(param_1 + 0x3c);
}

/* @k10d check_bit2_of_field_at_offset_0x7c @ 0x10431dee
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 117_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Reads a 6-byte field at param_1+0x7c and returns true if bit 2 of the first byte is
 *   clear.
 * summary:
 *   Calls eventflag_wai_flg to read 6 bytes from the object offset 0x7c into a local
 *   buffer, then calls eventflag_clr_flg on the same location. Returns a boolean based on
 *   whether bit 2 (value 4) of the first byte read is zero. The specific meaning of the
 *   field at offset 0x7c is not determinable from the provided context.
 * @end */

#include "rtos_event_flag.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool ecm_check_bit2_of_field_at_offset_0x7c(void *param_1)

{
  uint uStack_c;
  
  uStack_c = 0;
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x7c)), 6, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x7c)), 6);
  return (uStack_c & 4) == 0;
}

/* @k10d check_buffer_flag_bit6 @ 0x10431f58
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 117_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Queries a 0x60-byte buffer at offset 0x7c of param_1 and returns false if bit 6 of the
 *   result is set.
 * summary:
 *   The function sets a local variable to 0 or 1000 based on param_2. It calls
 *   eventflag_wai_flg with the buffer address, size 0x60, the local variable pointer, and
 *   the timeout value. It then calls eventflag_clr_flg with the same buffer address and
 *   size. Finally, it checks if bit 6 (0x40) of the local variable is set; if so, it
 *   returns false, otherwise it returns the result of the first call.
 * @end */

#include "rtos_event_flag.h"
bool ecm_check_buffer_flag_bit6(void *param_1,int param_2)

{
  bool bVar1;
  int iVar2;
  uint uStack_c;
  
  uStack_c = 0;
  if (param_2 == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = 1000;
  }
  bVar1 = rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x7c)), 0x60, (uint32_t *)(void *)(&uStack_c), iVar2);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x7c)), 0x60);
  if ((uStack_c & 0x40) != 0) {
    bVar1 = false;
  }
  return bVar1;
}

/* @k10d check_two_byte_flags_clear @ 0x10432c86
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 117_event_context_manager (unit names are model-proposed)
 * @end */

uint32_t ecm_check_two_byte_flags_clear(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((*(char *)(param_1 + 0x9c) == '\0') && (*(char *)(param_1 + 0x2d) == '\0')) {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d check_two_conditions_on_object @ 0x1043297e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 117_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Returns 0 if a first check on field 0x38 is zero and a second check on field 0x6c
 *   equals 2, otherwise returns 1.
 * summary:
 *   The function takes an object pointer and reads the 32-bit field at offset 0x38, passing
 *   it to check_field_not_equal_four. If that call returns 0, it then reads the field at
 *   offset 0x6c and passes it to wait_sem_obj. If the second call returns 2, the function
 *   returns 0; in all other cases it returns 1. The specific roles of the two callee
 *   functions and the object fields are not determinable from the provided information.
 * @end */
#include "rtos_semaphore.h"

uint32_t ecm_check_two_conditions_on_object(void *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = check_field_not_equal_four(*(uint32_t *)((int)param_1 + 0x38));
  if ((iVar1 == 0) && (iVar1 = rtos_semaphore_query_count((RtosSemaphore *)(void *)(uintptr_t)((void *)((int)param_1 + 0x6c))), iVar1 == 2)) {
    uVar2 = 0;
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d clone_object_with_sem_guard @ 0x104328be
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 117_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Allocates and initializes a copy of a 0x34-byte object under a semaphore guard,
 *   registering it with the parent.
 * summary:
 *   Acquires a semaphore associated with param_1. Allocates 0x34 bytes and constructs two
 *   sub-objects at offsets 0x0 and 0x14 using cls_1059f170_new. Copies fields from param_2
 *   to the new object. Calls send_two_byte_mailbox_message to register the new object with
 *   param_1; if this fails, destroys the sub-objects and frees the memory. Returns the
 *   semaphore acquisition status.
 * @end */
#include "rtos_semaphore.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int ecm_clone_object_with_sem_guard(int param_1,void *param_2)

{
  int iVar1;
  cls_1059f170 *pcVar2;
  int iVar4;
  
  iVar1 = rtos_semaphore_wait_timed((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x6c)), (int)(_DAT_105a2bf4/*ROM*/));
  if (iVar1 != 0) {
    pcVar2 = (cls_1059f170 *)heap_alloc((void *)0x34);
    if (pcVar2 != (cls_1059f170 *)0x0) {
      cls_1059f170_new(pcVar2);
      cls_1059f170_new(pcVar2 + 1);
      pcVar2[2].field_0x0 = 0;
      *(uint8_t *)&pcVar2[2].field_0x4 = 0;
      pcVar2[2].field_0x8 = 0;
      copy_four_words_and_byte((uint32_t *)pcVar2, (uint32_t *)param_2);
      copy_four_words_and_byte((uint32_t *)(pcVar2 + 1),(uint32_t *)((int)param_2 + 0x14));
      pcVar2[2].field_0x0 = *(uint32_t *)((int)param_2 + 0x28);
      *(uint8_t *)&pcVar2[2].field_0x4 = *(uint8_t *)((int)param_2 + 0x2c);
      pcVar2[2].field_0x8 = *(uint32_t *)((int)param_2 + 0x30);
    }
    iVar4 = send_two_byte_mailbox_message(param_1,pcVar2);
    if ((iVar4 == 0) && (pcVar2 != (cls_1059f170 *)0x0)) {
      cls_1059f170_destructor(pcVar2 + 1,2);
      cls_1059f170_destructor(pcVar2,2);
      heap_free((void *)pcVar2);
    }
  }
  return iVar1;
}

/* @k10d copy_five_values_between_objects @ 0x104327b0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 117_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Reads five values from a source object and writes them into a destination structure at
 *   fixed offsets.
 * summary:
 *   The function extracts data from param_1+0x38 via five helper calls
 *   (read_field_at_offset_0x44, get_field_at_offset_four_1042ff1c,
 *   read_field_at_offset_0x90, get_field_at_offset_four_1042ff30, get_byte_at_offset_c). It
 *   then writes these values into param_2 and param_2+0x14 using three setter-like
 *   functions (ec_store_value_to_pointer_1043309c, ec_write_field_at_offset_four_104330a0,
 *   ec_set_byte_at_offset_0xc). Finally, it stores a pointer to param_1+0x20 at param_2+0x28.
 *   The specific camera subsystem is not identifiable from the available callee names.
 * @end */
#include "event_context_ops.h"

void ecm_copy_five_values_between_objects(int param_1,void *param_2)

{
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  uint8_t uVar5;
  void *pvVar6;
  
  uVar1 = read_field_at_offset_0x44(*(uint32_t *)(param_1 + 0x38));
  uVar2 = get_field_at_offset_four_1042ff1c(*(uint32_t *)(param_1 + 0x38),uVar1);
  uVar3 = read_field_at_offset_0x90(*(uint32_t *)(param_1 + 0x38));
  uVar4 = get_field_at_offset_four_1042ff30(*(uint32_t *)(param_1 + 0x38),uVar3);
  uVar5 = get_byte_at_offset_c(*(uint32_t *)(param_1 + 0x38),uVar3);
  ec_store_value_to_pointer_1043309c(param_2,uVar1);
  ec_write_field_at_offset_four_104330a0(param_2,uVar2);
  pvVar6 = (void *)((int)param_2 + 0x14);
  ec_store_value_to_pointer_1043309c(pvVar6,uVar3);
  ec_write_field_at_offset_four_104330a0(pvVar6,uVar4);
  ec_set_byte_at_offset_0xc(pvVar6,uVar5);
  *(int *)((int)param_2 + 0x28) = param_1 + 0x20;
  return;
}

/* @k10d copy_struct_under_semaphore @ 0x10431ed4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 117_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Copies four 16-byte blocks from a source struct to a destination while holding a binary
 *   semaphore.
 * summary:
 *   The function waits on the semaphore at param_1+0x90, reads a source pointer from
 *   param_1+0x98, calls ec_empty_stub_function_10433096, then manually copies four 16-byte
 *   chunks from the source to param_2 at offsets 0x3, 0x12, 0x21, and 0x30. It signals the
 *   semaphore upon completion. The specific data being copied is not identifiable from the
 *   pseudocode alone.
 * @end */
#include "rtos_semaphore.h"
#include "event_context_ops.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ecm_copy_struct_under_semaphore(int param_1,void *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  rtos_semaphore_wait_timed((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x90)), (int)(_DAT_105a2bf0/*ROM*/));
  iVar1 = *(int *)(param_1 + 0x98);
  ec_empty_stub_function_10433096((uint32_t)(param_2),(uint32_t)(iVar1));
  iVar3 = 0xf;
  do {
    iVar2 = iVar3 + -1;
    *(uint8_t *)((int)param_2 + iVar3 + 3) = *(uint8_t *)(iVar2 + iVar1 + 4);
    iVar3 = iVar2;
  } while (iVar2 != 0);
  iVar3 = 0xf;
  do {
    iVar2 = iVar3 + -1;
    *(uint8_t *)((int)param_2 + iVar3 + 0x12) = *(uint8_t *)(iVar2 + iVar1 + 0x13);
    iVar3 = iVar2;
  } while (iVar2 != 0);
  iVar3 = 0xf;
  do {
    iVar2 = iVar3 + -1;
    *(uint8_t *)((int)param_2 + iVar3 + 0x21) = *(uint8_t *)(iVar2 + iVar1 + 0x22);
    iVar3 = iVar2;
  } while (iVar2 != 0);
  iVar3 = 0xf;
  do {
    iVar2 = iVar3 + -1;
    *(uint8_t *)((int)param_2 + iVar3 + 0x30) = *(uint8_t *)(iVar2 + iVar1 + 0x31);
    iVar3 = iVar2;
  } while (iVar2 != 0);
  rtos_semaphore_signal((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x90)));
  return;
}

/* @k10d dispatch_param_three_action @ 0x10432856
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 117_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches an action based on param_3, calling different helpers with a derived mode
 *   value.
 * summary:
 *   The function branches on param_3. If it is 3, it calls mso_init_and_set_value_10434ee8. If
 *   it is 5, it sets a local mode variable to 3. Otherwise, it calls
 *   check_setting_0x97_active to determine a mode (1 or 2). It then calls
 *   mso_send_message_with_optional_payload with the derived mode and finally calls
 *   mso_write_struct_field_with_optional_value. It always returns 1.
 * @end */

uint32_t ecm_dispatch_param_three_action(int param_1,void *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  
  if (param_3 == 3) {
    mso_init_and_set_value_10434ee8(*(uint32_t *)(param_1 + 0x30),param_2,1);
  }
  else {
    if (param_3 == 5) {
      uVar3 = *(uint32_t *)(param_1 + 0x30);
      iVar2 = 3;
    }
    else {
      uVar3 = *(uint32_t *)(param_1 + 0x30);
      iVar1 = check_setting_0x97_active(uVar3);
      iVar2 = 2;
      if (iVar1 == 0) {
        iVar2 = 1;
      }
    }
    mso_send_message_with_optional_payload(uVar3,param_2,iVar2);
  }
  mso_write_struct_field_with_optional_value(*(uint32_t *)(param_1 + 0x30),param_2,1);
  return 1;
}

/* @k10d ec_event_enqueue @ 0x10431e34
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed copy_event_blocks_and_signal)
 * unit: 117_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Copies four 15-byte blocks from param_2 to a buffer at param_1+0x98, sets a flag, and
 *   signals a semaphore.
 * summary:
 *   The function acquires a semaphore at param_1+0x90, calls ec_empty_stub_function_10433096
 *   with the buffer pointer and param_2, then manually copies four 15-byte chunks (offsets
 *   4, 0x13, 0x22, 0x31) from param_2 to the buffer. If the byte at param_1+0x8c is zero,
 *   it sets it to 1 and calls set_flg_obj on param_1+0x7c. Finally, it signals the
 *   semaphore. The structure suggests an event or data queue update with synchronization.
 * @end */
#include "rtos_event_flag.h"
#include "rtos_semaphore.h"
#include "event_context_ops.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ecm_ec_event_enqueue(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  rtos_semaphore_wait_timed((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x90)), (int)(_DAT_105a2bf0/*ROM*/));
  iVar1 = *(int *)(param_1 + 0x98);
  ec_empty_stub_function_10433096(iVar1,param_2);
  iVar2 = 0xf;
  do {
    iVar2 = iVar2 + -1;
    *(uint8_t *)(iVar2 + iVar1 + 4) = *(uint8_t *)(iVar2 + param_2 + 4);
  } while (iVar2 != 0);
  iVar2 = 0xf;
  do {
    iVar2 = iVar2 + -1;
    *(uint8_t *)(iVar2 + iVar1 + 0x13) = *(uint8_t *)(iVar2 + param_2 + 0x13);
  } while (iVar2 != 0);
  iVar2 = 0xf;
  do {
    iVar2 = iVar2 + -1;
    *(uint8_t *)(iVar2 + iVar1 + 0x22) = *(uint8_t *)(iVar2 + param_2 + 0x22);
  } while (iVar2 != 0);
  iVar2 = 0xf;
  do {
    iVar2 = iVar2 + -1;
    *(uint8_t *)(iVar2 + iVar1 + 0x31) = *(uint8_t *)(iVar2 + param_2 + 0x31);
  } while (iVar2 != 0);
  if (*(char *)(param_1 + 0x8c) == '\0') {
    *(uint8_t *)(param_1 + 0x8c) = 1;
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x7c)), 0x20);
  }
  rtos_semaphore_signal((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x90)));
  return;
}

/* @k10d ec_post_evt_0x10 @ 0x10431fe0
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed set_flag_at_offset_0x7c)
 * unit: 117_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Sets a flag at offset 0x7c of the object pointed to by param_1.
 * summary:
 *   The function takes a single pointer argument and calls set_flg_obj on the memory
 *   location at offset 0x7c. It is called by mode_ctrl_on_event, suggesting it sets a state
 *   flag within a mode control object. The specific meaning of the flag is not determinable
 *   from the pseudocode alone.
 * @end */

#include "rtos_event_flag.h"
void ecm_ec_post_evt_0x10(int param_1)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x7c)), 0x10);
  return;
}

/* @k10d execute_power_off_sequence_1043274e @ 0x1043274e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 117_event_context_manager (unit names are model-proposed)
 * @end */
#include "top_lcd_ctrl.h"

void ecm_execute_power_off_sequence_1043274e(void *param_1)

{
  write_field_at_offset_0x5c(*(uint32_t *)((int)param_1 + 0x30),1);
  update_settings_status_flags(*(uint32_t *)((int)param_1 + 0x30),0);
  power_off_save_settings(*(uint32_t *)((int)param_1 + 0x30));
  compute_exposure_value_from_settings(*(uint32_t *)((int)param_1 + 0x30),8);
  top_lcd_ctrl_flush((TopLcdCtrl *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x34)));
  do {
    check_kernel_call_success_10459fea(0x1f4);
    top_lcd_ctrl_flush((TopLcdCtrl *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x34)));
  } while( true );
}

/* @k10d execute_power_off_sequence_10432a9c @ 0x10432a9c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 117_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Performs the camera power-off shutdown sequence, saving settings and entering an
 *   infinite sleep loop.
 * summary:
 *   The function checks a state flag (param_2 or a value from call_subroutine_with_arg3) to
 *   determine the shutdown path. It calls power_off_save_settings to persist configuration
 *   to flash, executes a series of cleanup calls on the object at param_1+0x30, and then
 *   enters an infinite loop calling check_kernel_call_success_10459fea(500) and
 *   forward_three_struct_fields, likely to put the system into a low-power state.
 * @end */
#include "top_lcd_ctrl.h"

uint32_t ecm_execute_power_off_sequence_10432a9c(void *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  struct {   /* stock frame layout: SP-0x3c .. SP-0x8 (0x34 bytes) */
    cls_1059f170 cStack_3c;  /* +0x00 */
    cls_1059f170 cStack_28;  /* +0x14 */
    uint32_t uStack_14;  /* +0x28 */
    uint8_t uStack_10;  /* +0x2c */
    uint8_t _pad_2d[3];  /* +0x2d */
    uint32_t uStack_c;  /* +0x30 */
  } _cfg_3c;
  
  iVar1 = top_lcd_ctrl_get_mode_flag((TopLcdCtrl *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x34)));
  if ((param_2 == 3) || (iVar1 == 3)) {
    ecm_invoke_virtual_method_with_id((uint32_t)(param_1));
  }
  iVar2 = ecm_poll_event_until_clear(param_1,(uint)(*(char *)((int)param_1 + 0x9c) == '\0'));
  if (iVar2 != 0) {
    invoke_virtual_method_with_zero(*(uint32_t *)((int)param_1 + 0x30));
    if ((param_2 == 2) || (iVar1 == 2)) {
      reset_settings_subblocks(*(uint32_t *)((int)param_1 + 0x30));
      update_settings_status_flags(*(uint32_t *)((int)param_1 + 0x30),1);
      dispatch_event_with_timeout_10435380(*(uint32_t *)((int)param_1 + 0x30),1,2000);
    }
    else {
      if ((((param_2 == 3) || (iVar1 == 3)) || (param_2 == 4)) || (iVar1 == 4)) {
        reset_settings_subblocks(*(uint32_t *)((int)param_1 + 0x30));
        update_settings_status_flags(*(uint32_t *)((int)param_1 + 0x30),1);
      }
      else {
        cls_1059f170_new(&_cfg_3c.cStack_3c);
        cls_1059f170_new(&_cfg_3c.cStack_28);
        _cfg_3c.uStack_14 = 0;
        _cfg_3c.uStack_10 = 0;
        _cfg_3c.uStack_c = 0;
        mso_write_param_to_buffer(*(uint32_t *)((int)param_1 + 0x30),&_cfg_3c.cStack_3c,1);
        mso_write_struct_field_with_optional_value(*(uint32_t *)((int)param_1 + 0x30),&_cfg_3c.cStack_3c,1);
        update_status_flags_from_params(*(int *)((int)param_1 + 0x30),&_cfg_3c.cStack_3c,0);
        iVar1 = read_field_at_offset_0x90(*(uint32_t *)((int)param_1 + 0x38));
        if (iVar1 == 1) {
          set_flag_and_call_helper_10435224(*(uint32_t *)((int)param_1 + 0x30),0);
        }
        set_flag_and_call_helper_10435224(*(uint32_t *)((int)param_1 + 0x30),1);
        update_settings_status_flags(*(uint32_t *)((int)param_1 + 0x30),0);
        compute_exposure_value_from_settings(*(uint32_t *)((int)param_1 + 0x30),8);
        cls_1059f170_destructor(&_cfg_3c.cStack_28,2);
        cls_1059f170_destructor(&_cfg_3c.cStack_3c,2);
      }
      process_mode_setting_updates(*(uint32_t *)((int)param_1 + 0x30),1);
      forward_two_fields_to_helper_104341e4(*(uint32_t *)((int)param_1 + 0x30));
      power_off_save_settings(*(uint32_t *)((int)param_1 + 0x30));
    }
    dispatch_event_with_timeout_10435380(*(uint32_t *)((int)param_1 + 0x30),0,0);
    top_lcd_ctrl_flush((TopLcdCtrl *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x34)));
    do {
      check_kernel_call_success_10459fea(0x1f4);
      top_lcd_ctrl_flush((TopLcdCtrl *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x34)));
    } while( true );
  }
  return 0;
}

/* @k10d invoke_virtual_method_with_id @ 0x10432d9e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 117_event_context_manager (unit names are model-proposed)
 * @end */
#include "img_pipeline_subsys_mgr.h"

void ecm_invoke_virtual_method_with_id(uint32_t param_x0)

{
  int iVar1;
  int iVar2;
  
  iVar1 = (int)(uintptr_t)img_pipeline_subsys_mgr_get_instance();
  iVar2 = **(int **)(iVar1 + 4);
  (((vtbl_entry*)(iVar2))[8].fn)((int)*(int **)(iVar1 + 4) + (int)((vtbl_entry*)(iVar2))[8].adj,0x150001,0);
  return;
}

/* @k10d mode_ctrl_on_status_b @ 0x10432082
 * name: verified (structural evidence: d313: flag_setters.py (r5=0x200 on obj+0x7c); runs when 'B' is injected)
 * unit: 117_event_context_manager (unit names are model-proposed)
 * purpose:
 *   On companion-CPU status 'B' (event 0xa000b): set mode flag 0x37 bit 0x200 (and a
 *   follow-up when obj+0xa4).
 * summary:
 *   VERIFIED: d313: flag_setters.py (r5=0x200 on obj+0x7c); runs when 'B' is injected
 * @end */

#include "rtos_event_flag.h"
void ecm_mode_ctrl_on_status_b(int param_1)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x7c)), 0x200);
  return;
}

/* @k10d mode_ctrl_on_status_h_10432030 @ 0x10432030
 * name: verified (structural evidence: d313: flag_setters.py (r5=0x80 on obj+0x7c); FRN_LOG_FLG set_flg 0x37/0x80 after the model sends 'H')
 * unit: 117_event_context_manager (unit names are model-proposed)
 * purpose:
 *   On companion-CPU status 'H' (event 0xa0009): set mode flag 0x37 bit 0x80.
 * summary:
 *   VERIFIED: d313: flag_setters.py (r5=0x80 on obj+0x7c); FRN_LOG_FLG set_flg 0x37/0x80
 *   after the model sends 'H'
 * @end */

#include "rtos_event_flag.h"
void ecm_mode_ctrl_on_status_h_10432030(int param_1)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x7c)), 0x80);
  return;
}

/* @k10d mode_ctrl_on_status_h_104329b0 @ 0x104329b0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 117_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Handles the 'H' status event by setting a flag and initializing two cls_1059f170
 *   objects with specific parameters.
 * summary:
 *   The function first calls set_flag_if_param_in_range_or_fields_nonzero and sets a byte
 *   at offset 0x2c of the object to 1. It then calls call_two_helpers_with_flag and
 *   resubmit_cpucom_context. If a flag at offset 0x9e is clear, it sets it based on offset
 *   0x9c, creates two instances of cls_1059f170 on the stack, and configures them using
 *   ec_store_value_to_pointer_1043309c (with values 2 and 3) and other setters. It finally
 *   calls set_flg_obj and clone_object_with_sem_guard. The caller mode_ctrl_on_event
 *   identifies this as the handler for event 0xa0009 ('H' status).
 * @end */
#include "rtos_event_flag.h"
#include "top_lcd_ctrl.h"
#include "event_context_ops.h"

void ecm_mode_ctrl_on_status_h_104329b0(int param_1,void *param_2)

{
  uint8_t buf[0x34];
  cls_1059f170 *pObj1;
  cls_1059f170 *pObj2;

  ecm_set_flag_if_param_in_range_or_fields_nonzero(param_1,(int)param_2);
  *(uint8_t *)(param_1 + 0x2c) = 1;
  top_lcd_ctrl_set_backlight((TopLcdCtrl *)(uintptr_t)((uint32_t)(*(uint32_t *)(param_1 + 0x34))),(uint8_t)(uintptr_t)(param_2),(int)(1));
  resubmit_cpucom_context(*(uint32_t *)(param_1 + 0x30));
  if (*(char *)(param_1 + 0x9e) == '\0') {
    *(bool *)(param_1 + 0x9e) = *(char *)(param_1 + 0x9c) != '\0';
    pObj1 = (cls_1059f170 *)buf;
    pObj2 = (cls_1059f170 *)(buf + 0x14);
    cls_1059f170_new(pObj1);
    cls_1059f170_new(pObj2);
    *(uint32_t *)(buf + 0x28) = param_1 + 0x20;
    buf[0x2c] = 0;
    *(uint32_t *)(buf + 0x30) = (uint32_t)0x0;
    ec_store_value_to_pointer_1043309c((uint32_t *)pObj1, 2);
    ec_write_field_at_offset_four_104330a0(pObj1,0);
    ec_store_value_at_offset_eight_104330a6(pObj1,0);
    ec_set_byte_at_offset_0xc(pObj1,0);
    ec_store_value_to_pointer_1043309c((uint32_t *)pObj2, 3);
    ec_write_field_at_offset_four_104330a0(pObj2,0);
    ec_store_value_at_offset_eight_104330a6(pObj2,0);
    ec_set_byte_at_offset_0xc(pObj2,0);
    buf[0x2c] = 1;
    *(uint32_t *)(buf + 0x30) = (uint32_t)param_2;
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x7c)), 0x500);
    ecm_mode_ctrl_on_status_h_10432030(param_1);
    ecm_clone_object_with_sem_guard(param_1,buf);
    cls_1059f170_destructor(pObj2,2);
    cls_1059f170_destructor(pObj1,2);
  }
  return;
}

/* @k10d poll_event_until_clear @ 0x10432ce2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 117_event_context_manager (unit names are model-proposed)
 * @end */
#include "img_pipeline_subsys_mgr.h"
#include "key_record.h"

uint32_t ecm_poll_event_until_clear(void *param_1,int param_2)

{
  bool bVar1;
  int iVar2;
  uint32_t uVar3;
  uint32_t uStack_4c;
  cls_105a8a1c acStack_48 [16];
  
  uStack_4c = 1;
  iVar2 = (int)(uintptr_t)img_pipeline_subsys_mgr_get_instance();
  uVar3 = *(uint32_t *)(iVar2 + 4);
  iVar2 = arw_check_mode_flag_or_byte(uVar3);
  if (iVar2 != 0) {
    bVar1 = false;
    do {
      if (!bVar1) {
        key_record_new((KeyRecord *)(uintptr_t)(acStack_48));
        ecm_copy_struct_under_semaphore((int)param_1,acStack_48);
        iVar2 = check_object_state_and_invoke_slot(*(uint32_t *)((int)param_1 + 0x30), (int *)acStack_48);
        if (iVar2 != 0) {
          bVar1 = true;
          ecm_invoke_virtual_method_with_id((uint32_t)(param_1));
          ecm_mode_ctrl_on_status_h_104329b0((int)param_1,(void *)0x3);
        }
        key_record_delete((KeyRecord *)(uintptr_t)(acStack_48), 2);
        if (((!bVar1) && (param_2 != 0)) && (*(char *)((int)param_1 + 0x9d) != '\0')) {
          uStack_4c = 0;
          break;
        }
      }
      check_kernel_call_success_10459fea(0x14);
      iVar2 = arw_check_mode_flag_or_byte(uVar3);
    } while (iVar2 != 0);
  }
  *(uint8_t *)((int)param_1 + 0x9d) = 0;
  return uStack_4c;
}

/* @k10d process_mode_transition_sequence @ 0x104320bc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 117_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Executes a complex state machine to handle camera mode changes, including UI updates
 *   and object lifecycle management.
 * summary:
 *   The function locks a mode control object, initializes two instances of class
 *   cls_1059f170, and performs a series of checks and state transitions based on the
 *   current camera mode and object states. It interacts with a virtual object (piVar7) to
 *   query and modify states, potentially triggering UI updates via modset_dumper_menu_gate
 *   and other display functions. Finally, it cleans up the temporary objects and unlocks
 *   the mode control.
 * @end */
#include "rtos_event_flag.h"
#include "top_lcd_ctrl.h"
#include "key_record.h"
#include "event_context_ops.h"

/* WARNING: Instruction at (ram,0x1043225c) overlaps instruction at (ram,0x1043225a)
    */

uint32_t ecm_process_mode_transition_sequence(void *param_1)

{
  int iVar1;
  bool bVar5;
  int iVar2;
  bool bVar6;
  int iVar3;
  uint32_t uVar4;
  cls_105a8a1c *pcVar7;
  struct {   /* stock frame layout r14-0x84..-0x50: one 0x34-byte event record that callees
                (clone_object_with_sem_guard) copy whole */
    cls_1059f170 cStack_84;
    cls_1059f170 cStack_70;
    int iStack_5c;
    uint8_t uStack_58;
    uint8_t pad_57[3];
    uint32_t uStack_54;
    cls_105a8a1c acStack_50[16];  /* +0x34 */
    uint32_t auStack_10[2];  /* +0x74 */
  } _cfg_84;
  
  mode_ctrl_lock((void *)param_1,0);
  copy_sr_debug_flags_to_struct(*(void **)((int)param_1 + 0x30));
  ec_clear_struct_field_at_0x3c(param_1);
  iVar1 = get_byte_from_struct_field();
  if (iVar1 == 0) {
    set_flag_and_call_helper_104351f0(*(void **)((int)param_1 + 0x30),1);
    bVar5 = ecm_check_bit2_of_field_at_offset_0x7c(param_1);
  }
  else {
    bVar5 = ecm_check_bit2_of_field_at_offset_0x7c(param_1);
    call_helper_on_struct_field_10434076(*(uint32_t *)((int)param_1 + 0x30));
  }
  init_object_and_check_field(*(void **)((int)param_1 + 0x30));
  ecm_wait_for_flag_then_clear_10431fa6(param_1,1);
  cls_1059f170_new(&_cfg_84.cStack_84);
  cls_1059f170_new(&_cfg_84.cStack_70);
  _cfg_84.uStack_58 = 0;
  _cfg_84.uStack_54 = 0;
  _cfg_84.iStack_5c = (int)param_1 + 0x20;
  ec_store_value_to_pointer_1043309c((void*)(&_cfg_84.cStack_84),2);
  ec_write_field_at_offset_four_104330a0(&_cfg_84.cStack_84,0);
  ec_store_value_at_offset_eight_104330a6(&_cfg_84.cStack_84,0);
  ec_set_byte_at_offset_0xc(&_cfg_84.cStack_84,0);
  ec_store_value_to_pointer_1043309c((void*)(&_cfg_84.cStack_70),3);
  ec_write_field_at_offset_four_104330a0(&_cfg_84.cStack_70,0);
  ec_store_value_at_offset_eight_104330a6(&_cfg_84.cStack_70,0);
  ec_set_byte_at_offset_0xc(&_cfg_84.cStack_70,0);
  iVar1 = top_lcd_ctrl_get_pkt_x_field3((TopLcdCtrl *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x34)));
  ecm_dispatch_param_three_action((int)param_1,&_cfg_84.cStack_84,iVar1);
  if (iVar1 == 1) {
    ecm_execute_power_off_sequence_1043274e(param_1);
  }
  iVar1 = top_lcd_ctrl_get_pkt_x_field0((TopLcdCtrl *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x34)));
  if ((iVar1 != 3) && (iVar1 != 1)) {
    refresh_settings_if_dirty_10434368(*(uint32_t *)((int)param_1 + 0x30));
  }
  iVar2 = check_first_run_flags(*(uint32_t *)((int)param_1 + 0x30));
  ecm_wait_for_flag_and_clear(param_1,1);
  key_record_new((KeyRecord *)(uintptr_t)(_cfg_84.acStack_50));
  bVar6 = ecm_check_buffer_flag_bit6(param_1,1);
  pcVar7 = (cls_105a8a1c *)0x0;
  if (bVar6) {
    ecm_copy_struct_under_semaphore((int)param_1,_cfg_84.acStack_50);
    pcVar7 = _cfg_84.acStack_50;
  }
  if (pcVar7 == (cls_105a8a1c *)0x0) {
    refresh_settings_and_propagate_mode(*(uint32_t *)((int)param_1 + 0x30),0,1);
    if (bVar5 == false) {
      write_field_at_offset_0x5c(*(uint32_t *)((int)param_1 + 0x30),1);
      _cfg_84.auStack_10[1] = 0;
      iVar2 = modset_dumper_menu_gate(*(uint32_t *)((int)param_1 + 0x38),&_cfg_84.auStack_10[1]);
      if (iVar2 == 0) {
        init_and_set_value_10434d94(*(uint32_t *)((int)param_1 + 0x30),&_cfg_84.cStack_84,2);
      }
      else {
        ec_write_field_at_offset_four_104330a0(&_cfg_84.cStack_84,_cfg_84.auStack_10[1]);
        mso_send_message_with_payload(*(uint32_t *)((int)param_1 + 0x30),&_cfg_84.cStack_84,0);
      }
      mso_write_struct_field_with_optional_value(*(uint32_t *)((int)param_1 + 0x30),&_cfg_84.cStack_84,1);
    }
    else {
      mso_write_param_to_buffer(*(uint32_t *)((int)param_1 + 0x30),&_cfg_84.cStack_84,1);
      mso_write_struct_field_with_optional_value(*(uint32_t *)((int)param_1 + 0x30),&_cfg_84.cStack_84,1);
      release_five_mode_objects(*(uint32_t *)((int)param_1 + 0x38));
      reset_settings_subblocks(*(uint32_t *)((int)param_1 + 0x30));
      write_field_at_offset_0x5c(*(uint32_t *)((int)param_1 + 0x30),1);
    }
    ecm_clone_object_with_sem_guard((int)param_1,&_cfg_84.cStack_84);
    goto code_r0x104326a8;
  }
  refresh_settings_and_propagate_mode(*(uint32_t *)((int)param_1 + 0x30),(void*)(pcVar7),1);
  iVar3 = (((vtbl_entry*)(pcVar7->field_0x0))[2].fn)
                    ((int)&pcVar7->field_0x0 + (int)((vtbl_entry*)(pcVar7->field_0x0))[2].adj,0x17);
  if (iVar3 != 0) {
    dispatch_event_with_timeout_10435380(*(uint32_t *)((int)param_1 + 0x30),2,0);
    rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x7c)), 0x100, (uint32_t *)(void *)((void *)0x0), 5000);
    dispatch_event_with_timeout_10435380(*(uint32_t *)((int)param_1 + 0x30),0,0);
  }
  iVar3 = (((vtbl_entry*)(pcVar7->field_0x0))[2].fn)
                    ((int)&pcVar7->field_0x0 + (int)((vtbl_entry*)(pcVar7->field_0x0))[2].adj,0x2c);
  if (iVar3 == 0) {
    iVar3 = ec_read_first_word_10433098(&_cfg_84.cStack_84.field_0x0);
    if (((iVar3 == 2) &&
        (((iVar3 = (((vtbl_entry*)(pcVar7->field_0x0))[2].fn)
                             ((int)&pcVar7->field_0x0 + (int)((vtbl_entry*)(pcVar7->field_0x0))[2].adj,0)
          , iVar3 != 0 ||
          (iVar3 = (**(code **)(pcVar7->field_0x0 + 0x14))
                             ((int)&pcVar7->field_0x0 + (int)((vtbl_entry*)(pcVar7->field_0x0))[2].adj,1)
          , iVar3 != 0)) &&
         (iVar3 = (**(code **)(pcVar7->field_0x0 + 0x14))
                            ((int)&pcVar7->field_0x0 + (int)((vtbl_entry*)(pcVar7->field_0x0))[2].adj,0xc
                            ), iVar3 == 0)))) &&
       (iVar3 = read_byte_at_offset_0x14(*(uint32_t *)((int)param_1 + 0x30)), iVar3 == 0)) {
      mso_send_message_with_optional_payload(*(uint32_t *)((int)param_1 + 0x30),&_cfg_84.cStack_84,1);
    }
    else {
      iVar3 = FUN_10433d00((int)(*(uint32_t *)((int)param_1 + 0x30)));
      if ((iVar3 == 0) ||
         (iVar3 = call_helper_if_gate_passes(*(uint32_t *)((int)param_1 + 0x38),pcVar7), iVar3 == 0)) {
        iVar3 = FUN_10433cfa((int)(*(uint32_t *)((int)param_1 + 0x30)));   /* stock 0x104323c8: r4 = *(param_1+0x30) */
        if ((iVar3 != 0) ||
           ((iVar3 = (((vtbl_entry*)(pcVar7->field_0x0))[2].fn)
                               ((int)&pcVar7->field_0x0 + (int)((vtbl_entry*)(pcVar7->field_0x0))[2].adj,
                                0xc), iVar3 != 0 ||
            (iVar3 = read_byte_at_offset_0x14(*(uint32_t *)((int)param_1 + 0x30)), iVar3 != 0)))) {
          _cfg_84.auStack_10[0] = 0;
          write_field_at_offset_0x5c(*(uint32_t *)((int)param_1 + 0x30),1);
          iVar3 = FUN_10433cfa((int)(*(uint32_t *)((int)param_1 + 0x30)));
          if ((iVar3 == 0) ||
             (iVar3 = get_value_if_flag_set_1042fdbe(*(uint32_t *)((int)param_1 + 0x38)), iVar3 == 0)) {
            iVar3 = modset_dumper_menu_gate(*(uint32_t *)((int)param_1 + 0x38),&_cfg_84.auStack_10[0]);
            if (iVar3 != 0) {
              ec_write_field_at_offset_four_104330a0(&_cfg_84.cStack_84,_cfg_84.auStack_10[0]);
              mso_send_message_with_payload(*(uint32_t *)((int)param_1 + 0x30),&_cfg_84.cStack_84,0);
            }
          }
          else {
            mso_write_param_to_buffer(*(uint32_t *)((int)param_1 + 0x30),&_cfg_84.cStack_84,1);
            write_value_to_struct_offset_104351c2(*(uint32_t *)((int)param_1 + 0x30),&_cfg_84.cStack_84,1);
          }
        }
      }
      else {
        mso_send_message_with_payload(*(uint32_t *)((int)param_1 + 0x30),&_cfg_84.cStack_84,1);
        mso_write_struct_field_with_optional_value(*(uint32_t *)((int)param_1 + 0x30),&_cfg_84.cStack_84,1);
      }
      iVar3 = ec_read_first_word_10433098(&_cfg_84.cStack_84.field_0x0);
      if ((iVar3 == 3) || (iVar3 = ec_read_first_word_10433098(&_cfg_84.cStack_70.field_0x0), iVar3 != 3))
      goto code_r0x104324fa;
      if (iVar2 == 0) {
        if (((iVar1 == 3) || (iVar1 == 1)) ||
           (iVar2 = process_settings_event(*(uint32_t *)((int)param_1 + 0x30),(void*)(pcVar7)), iVar2 == 0))
        goto code_r0x104324fa;
        iVar2 = 5;
      }
      else {
        iVar2 = 2;
      }
      init_and_set_value_10434d94(*(uint32_t *)((int)param_1 + 0x30),&_cfg_84.cStack_84,iVar2);
    }
    mso_write_struct_field_with_optional_value(*(uint32_t *)((int)param_1 + 0x30),&_cfg_84.cStack_84,1);
  }
  else {
    mso_write_param_to_buffer(*(uint32_t *)((int)param_1 + 0x30),&_cfg_84.cStack_84,1);
    dispatch_mode_change_request_10435152(*(uint32_t *)((int)param_1 + 0x30),&_cfg_84.cStack_84,4);
  }
code_r0x104324fa:
  iVar2 = ec_read_first_word_10433098(&_cfg_84.cStack_84.field_0x0);
  if ((iVar2 != 2) ||
     ((iVar2 = (((vtbl_entry*)(pcVar7->field_0x0))[3].fn)
                         ((int)&pcVar7->field_0x0 + (int)((vtbl_entry*)(pcVar7->field_0x0))[3].adj,0),
      iVar2 != 0 &&
      (iVar2 = (**(code **)(pcVar7->field_0x0 + 0x1c))
                         ((int)&pcVar7->field_0x0 + (int)((vtbl_entry*)(pcVar7->field_0x0))[3].adj,1),
      iVar2 != 0)))) {
    release_five_mode_objects(*(uint32_t *)((int)param_1 + 0x38));
  }
  iVar2 = top_lcd_ctrl_get_pkt_x_flags((TopLcdCtrl *)(uintptr_t)((int)(*(uint32_t *)((int)param_1 + 0x34))));
  if ((iVar2 == 0) || (iVar2 = ec_read_first_word_10433098(&_cfg_84.cStack_84.field_0x0), iVar2 != 2)) {
    reset_settings_subblocks(*(uint32_t *)((int)param_1 + 0x30));
    write_field_at_offset_0x5c(*(uint32_t *)((int)param_1 + 0x30),1);
  }
  else {
    ec_store_byte_at_offset_0x40(param_1,1);
  }
  iVar2 = check_object_state_and_invoke_slot(*(uint32_t *)((int)param_1 + 0x30),(void*)(pcVar7));
  if ((iVar2 == 0) || (iVar2 = ec_read_first_word_10433098(&_cfg_84.cStack_84.field_0x0), iVar2 == 3)) {
    ecm_clone_object_with_sem_guard((int)param_1,&_cfg_84.cStack_84);
  }
  else {
    ec_store_byte_at_offset_0x40(param_1,0);
    write_field_at_offset_0x5c(*(uint32_t *)((int)param_1 + 0x30),1);
    ecm_mode_ctrl_on_status_h_104329b0((int)param_1,(void *)0x3);
  }
code_r0x104326a8:
  iVar2 = ec_read_first_word_10433098(&_cfg_84.cStack_84.field_0x0);
  if (iVar2 != 2) {
    write_field_at_offset_0x5c(*(uint32_t *)((int)param_1 + 0x30),1);
    uVar4 = app_mode_activate(*(uint32_t *)((int)param_1 + 0x38),2);
    smc_init_system_if_flagged(uVar4,0);
  }
  if ((((*(char *)((int)param_1 + 0x2c) == '\0') &&
       (iVar2 = check_setting_0x9e_enabled(*(uint32_t *)((int)param_1 + 0x30)), iVar2 != 0)) && (iVar1 != 1)) &&
     (iVar1 != 3)) {
    call_subroutine_with_offset_0x34(*(uint32_t *)((int)param_1 + 0x30));
  }
  mode_ctrl_unlock(param_1);
  key_record_delete((KeyRecord *)(uintptr_t)(_cfg_84.acStack_50), 2);
  cls_1059f170_destructor(&_cfg_84.cStack_70,2);
  cls_1059f170_destructor(&_cfg_84.cStack_84,2);
  return 1;
}

/* @k10d query_status_flag_0x400 @ 0x10432046
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 117_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Queries a status word at offset 0x7c of param_1 and returns false if bit 10 (0x400) is
 *   set.
 * summary:
 *   The function calls eventflag_wai_flg with a pointer to param_1 + 0x7c, a constant
 *   0x600, a local stack variable, and a timeout of 0 or 500 based on param_2. It then
 *   checks if bit 10 (0x400) of the returned value in the stack variable is set. If the bit
 *   is set, it returns false; otherwise, it returns the result of the callee. The role of
 *   eventflag_wai_flg and the specific status register at offset 0x7c are unknown.
 * @end */

#include "rtos_event_flag.h"
bool ecm_query_status_flag_0x400(void *param_1,int param_2)

{
  bool bVar1;
  int iVar2;
  uint uStack_c;
  
  uStack_c = 0;
  if (param_2 == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = 500;
  }
  bVar1 = rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x7c)), 0x600, (uint32_t *)(void *)(&uStack_c), iVar2);
  if ((uStack_c & 0x400) != 0) {
    bVar1 = false;
  }
  return bVar1;
}

/* @k10d set_flag_and_call_two_helpers_10432c64 @ 0x10432c64
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 117_event_context_manager (unit names are model-proposed)
 * @end */

void ecm_set_flag_and_call_two_helpers_10432c64(int param_1)

{
  *(uint8_t *)(param_1 + 0x2d) = 1;
  wait_and_call_two_helpers(*(uint32_t *)(param_1 + 0x38));
  ecm_set_flag_at_offset_0x9d(param_1);
  return;
}

/* @k10d set_flag_at_offset_0x7c_1043209a @ 0x1043209a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 117_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Writes a 0x400 or 0x200 flag to memory at param_1 + 0x7c based on param_2.
 * summary:
 *   Selects a 16-bit value (0x400 if param_2 is 0, else 0x200) and passes it to
 *   eventflag_clr_flg along with the address param_1 + 0x7c. The callee's role is unknown,
 *   so the specific subsystem or register being modified cannot be determined. The function
 *   acts as a simple conditional setter for a field within a structure or memory block.
 * @end */

#include "rtos_event_flag.h"
void ecm_set_flag_at_offset_0x7c_1043209a(void *param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0x400;
  }
  else {
    uVar1 = 0x200;
  }
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x7c)), uVar1);
  return;
}

/* @k10d set_flag_at_offset_0x9d @ 0x10432d96
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 117_event_context_manager (unit names are model-proposed)
 * @end */

void ecm_set_flag_at_offset_0x9d(int param_1)

{
  *(uint8_t *)(param_1 + 0x9d) = 1;
  return;
}

/* @k10d set_flag_if_param_in_range_or_fields_nonzero @ 0x10432ca0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 117_event_context_manager (unit names are model-proposed)
 * @end */

void ecm_set_flag_if_param_in_range_or_fields_nonzero(int param_1,int param_2)

{
  int iVar1;
  
  if ((((param_2 == 2) || (param_2 == 1)) || (param_2 == 3)) ||
     (((param_2 == 4 || (*(char *)(param_1 + 0x2d) != '\0')) ||
      ((*(char *)(param_1 + 0x2c) != '\0' ||
       (iVar1 = read_field_at_offset_0x90(*(uint32_t *)(param_1 + 0x38)), iVar1 == 0)))))) {
    *(uint8_t *)(param_1 + 0x9c) = 1;
  }
  return;
}

/* @k10d store_value_at_offset_0x3c @ 0x10432dc8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 117_event_context_manager (unit names are model-proposed)
 * @end */

void ecm_store_value_at_offset_0x3c(void *param_1,uint32_t param_2)

{
  *(uint32_t *)((int)param_1 + 0x3c) = param_2;
  return;
}

/* @k10d wait_for_flag_and_clear @ 0x10431ff6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 117_event_context_manager (unit names are model-proposed)
 * @end */

#include "rtos_event_flag.h"
bool ecm_wait_for_flag_and_clear(void *param_1,int param_2)

{
  bool bVar1;
  int iVar2;
  
  if (param_2 == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = 1000;
  }
  bVar1 = rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x7c)), 0x80, (uint32_t *)(void *)((void *)0x0), iVar2);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x7c)), 0x80);
  return bVar1;
}

/* @k10d wait_for_flag_then_clear_10431fa6 @ 0x10431fa6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 117_event_context_manager (unit names are model-proposed)
 * @end */

#include "rtos_event_flag.h"
bool ecm_wait_for_flag_then_clear_10431fa6(void *param_1,int param_2)

{
  bool bVar1;
  int iVar2;
  
  if (param_2 == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = 1000;
  }
  bVar1 = rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x7c)), 0x10, (uint32_t *)(void *)((void *)0x0), iVar2);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x7c)), 0x10);
  return bVar1;
}
